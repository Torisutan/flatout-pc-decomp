// File name: inferred, see ObjectParts.h.
#include <math.h>
#include "File.h"
#include "FloatToInt.h"
#include "ObjectParts.h"

Array<Contact> g_contacts(64);

// FUNCTION: FLATOUT 0x0042f3c0
// name: inferred - deletes all parts
ObjectParts::~ObjectParts()
{
	int count = m_parts.GetCount();
	for (int i = 0; i < count; i++)
		delete m_parts[i];
}

// FUNCTION: FLATOUT 0x0042f410
// name: inferred - reads the points of the first parts of the model
void ObjectParts::Read(Model *model, ObjectNode *node, int count, File &file)
{
	m_model = model;
	m_node = node;
	m_numVertices = 0;
	for (int i = 0; i < count; i++)
	{
		ObjectPart *part = new ObjectPart;
		part->m_minRadius = m_minRadius;
		part->m_maxRadius = m_maxRadius;
		float minStrength = m_minStrength;
		part->m_minStrength = minStrength;
		part->m_radiusScale = (m_maxRadius - m_minRadius) / (m_maxStrength - minStrength);
		part->m_strengthScale = 1.0f / m_unk20;
		part->Read(file, model->m_parts[i]);
		m_parts.Add(part);
		m_numVertices += (unsigned short)model->m_parts[i]->m_numVertices;
	}
}

// FUNCTION: FLATOUT 0x0042f560
// name: inferred - the car is repaired (0x416b60)
void ObjectParts::Reset()
{
	for (ObjectPart **part = m_parts.Begin(); part != m_parts.End(); part++)
		(*part)->Reset();
}

// FUNCTION: FLATOUT 0x0042f590
// name: inferred - the contacts that are strong enough dent the parts, the offset is added to their positions
int ObjectParts::Damage(const Array<Contact> &contacts, const Vector3 &offset)
{
	int damaged = 0;
	for (const Contact *p = contacts.m_begin; p != contacts.m_end; p++)
	{
		Contact contact = *p;
		if (contact.m_strength > m_minStrength)
		{
			contact.m_position += offset;
			g_contacts.Add(contact);
		}
	}
	if (g_contacts.m_end != g_contacts.m_begin)
	{
		for (ObjectPart **part = m_parts.Begin(); part != m_parts.End(); part++)
		{
			if ((*part)->Damage(g_contacts))
				damaged = 1;
		}
		g_contacts.Clear();
	}
	return damaged;
}

// FUNCTION: FLATOUT 0x0042f740
// name: inferred - dents the parts, on demand only with the contacts that are strong enough
int ObjectParts::Damage(const Array<Contact> &contacts, int onlyStrong)
{
	int damaged = 0;
	if (onlyStrong)
	{
		for (const Contact *contact = contacts.m_begin; contact != contacts.m_end; contact++)
		{
			if (IsPositiveGreater(contact->m_strength, m_minStrength))
				g_contacts.Add(*contact);
		}
		if (g_contacts.m_end != g_contacts.m_begin)
		{
			for (ObjectPart **part = m_parts.Begin(); part != m_parts.End(); part++)
			{
				if ((*part)->Damage(g_contacts))
					damaged = 1;
			}
			g_contacts.Clear();
		}
	}
	else
	{
		for (ObjectPart **part = m_parts.Begin(); part != m_parts.End(); part++)
		{
			if ((*part)->Damage(contacts))
				damaged = 1;
		}
	}
	return damaged;
}

// FUNCTION: FLATOUT 0x0042f830
// name: inferred - box around the parts as they are now
void ObjectParts::GetBox(Vector3 &min, Vector3 &max) const
{
	Vector3 low(1e9f, 1e9f, 1e9f);
	Vector3 high(-1e9f, -1e9f, -1e9f);
	for (ObjectPart **part = m_parts.Begin(); part != m_parts.End(); part++)
		(*part)->ExtendBox(low, high);
	min = low;
	max = high;
}

// FUNCTION: FLATOUT 0x0042f8c0
// name: inferred - point of the parts next to a place, 0x422e50 looks for the one behind a light
const PartPoint *ObjectParts::FindNearestPoint(const Vector3 &point) const
{
	float distance = 1e9f;
	const PartPoint *result = NULL;
	for (ObjectPart **part = m_parts.Begin(); part != m_parts.End(); part++)
		(*part)->FindNearestPoint(point, &result, &distance);
	return result;
}

// FUNCTION: FLATOUT 0x0042f910
// name: inferred - replaces the result when a point is nearer, the distance is the square of it
void ObjectPart::FindNearestPoint(const Vector3 &point, const PartPoint **result, float *distance) const
{
	const PartPoint *p = m_points;
	for (int i = 0; i < m_numPoints; i++, p++)
	{
		Vector3 position = p->GetPosition();
		float x = point.x - position.x;
		float y = point.y - position.y;
		float z = point.z - position.z;
		float square = x * x + y * y + z * z;
		if (square < *distance)
		{
			*distance = square;
			*result = p;
		}
	}
}

// FUNCTION: FLATOUT 0x0042fc10
// name: inferred - reads the points and the vertices of the part
void ObjectPart::Read(File &file, DrawCall *shape)
{
	file.Read(&m_numPoints, sizeof(m_numPoints));
	PartPoint *points = (PartPoint *)malloc(m_numPoints * sizeof(PartPoint) + 64);
	m_points = points;
	m_shape = shape;
	int size;
	file.Read(&size, sizeof(size));
	shape->m_memory = (char *)malloc((size >> 2) * 4);
	file.Read(shape->m_memory, size);
	PartPoint *point = points;
	for (int i = 0; i < m_numPoints; i++, point++)
	{
		PartPointData data;
		file.Read(&data, sizeof(data));
		Vector3 way = data.m_crushedPosition - data.m_position;
		point->m_damage = 0;
		point->m_x = (short)(data.m_position.x * 1024.0f);
		point->m_y = (short)(data.m_position.y * 1024.0f);
		point->m_z = (short)(data.m_position.z * 1024.0f);
		point->m_wayX = (int)(way.x * 1024.0f);
		point->m_wayY = (int)(way.y * 1024.0f);
		point->m_wayZ = (int)(way.z * 1024.0f);
		point->m_normal.Pack(data.m_normal);
		point->m_crushedNormal.Pack(data.m_crushedNormal);
		float length = way.Length();
		float scale = length > 0.001f ? 1.0f / length : 1000.0f;
		int packedScale = (int)(scale * 64.0f);
		if (packedScale > 0xFFFF)
			packedScale = 0xFFFF;
		point->m_scale = (unsigned short)packedScale;
	}
	shape->m_unk8 = (shape->m_unk8 & ~0x200) | 0xD00;
}

// FUNCTION: FLATOUT 0x0042fe90
// name: inferred - makes the box larger; 0x415c20 needs the height above and both ends
void ObjectPart::ExtendBox(Vector3 &min, Vector3 &max) const
{
	Vector3 low = min;
	Vector3 high = max;
	int maxY = (int)(high.y * 1024.0f);
	const PartPoint *point = m_points;
	int minZ = (int)(low.z * 1024.0f);
	int maxZ = (int)(high.z * 1024.0f);
	for (int i = 0; i < m_numPoints; i++, point++)
	{
		int damage = point->m_damage;
		int y = ((point->m_wayY * damage) >> 8) + point->m_y;
		int z = ((point->m_wayZ * damage) >> 8) + point->m_z;
		maxY = maxY > y ? maxY : y;
		minZ = minZ < z ? minZ : z;
		maxZ = maxZ > z ? maxZ : z;
	}
	high.y = maxY * (1.0f / 1024.0f);
	low.z = minZ * (1.0f / 1024.0f);
	high.z = maxZ * (1.0f / 1024.0f);
	min = low;
	max = high;
}

// FUNCTION: FLATOUT 0x0042ffa0
// name: inferred - all points go back to where they were
void ObjectPart::Reset()
{
	m_damaged = 0;
	PartPoint *point = m_points;
	m_shape->m_unk8 |= 0x4000;
	PartVertex *vertex = (PartVertex *)m_shape->m_memory;
	unsigned int stride = m_shape->m_vertexSize / sizeof(float);
	if (m_shape->m_format & 0x40)
	{
		for (int i = 0; i < m_numPoints; i++, point++)
		{
			point->m_damage = 0;
			vertex->m_position.x = point->m_x * (1.0f / 1024.0f);
			vertex->m_position.y = point->m_y * (1.0f / 1024.0f);
			vertex->m_position.z = point->m_z * (1.0f / 1024.0f);
			vertex->m_normal.x = point->m_normal.m_x * (1.0f / 1023.0f);
			vertex->m_normal.y = point->m_normal.m_y * (1.0f / 1023.0f);
			vertex->m_normal.z = point->m_normal.m_z * (1.0f / 511.0f);
			vertex->m_color = 0xFFFFFF;
			vertex = (PartVertex *)((float *)vertex + stride);
		}
	}
	else
	{
		for (int i = 0; i < m_numPoints; i++, point++)
		{
			point->m_damage = 0;
			vertex->m_position.x = point->m_x * (1.0f / 1024.0f);
			vertex->m_position.y = point->m_y * (1.0f / 1024.0f);
			vertex->m_position.z = point->m_z * (1.0f / 1024.0f);
			vertex->m_normal.x = point->m_normal.m_x * (1.0f / 1023.0f);
			vertex->m_normal.y = point->m_normal.m_y * (1.0f / 1023.0f);
			vertex->m_normal.z = point->m_normal.m_z * (1.0f / 511.0f);
			vertex = (PartVertex *)((float *)vertex + stride);
		}
	}
}

// name: inferred - how far a contact reaches, 0x430140 computes it once for each one
struct ContactRange
{
	float m_innerSquare;	// +0x0, up to here with full strength
	float m_outerSquare;	// +0x4
	float m_scale;			// +0x8
	int m_unkC;				// +0xC
};

// FUNCTION: FLATOUT 0x00430140
// name: inferred - moves the points next to the contacts along their ways and writes the vertices. Returns if one has moved.
int ObjectPart::Damage(const Array<Contact> &contacts)
{
	ContactRange ranges[1024];
	unsigned int allDamage = 0;
	ContactRange *range = ranges;
	for (const Contact *contact = contacts.m_begin; contact != contacts.m_end; contact++, range++)
	{
		float radius = (contact->m_strength - m_minStrength) * m_radiusScale + m_minRadius;
		if (radius < m_minRadius)
			radius = m_minRadius;
		else if (radius > m_maxRadius)
			radius = m_maxRadius;
		float outer = radius * radius;
		radius *= 0.25f;
		float inner = radius * radius;
		range->m_outerSquare = outer;
		range->m_innerSquare = inner;
		range->m_scale = 1.0f / (outer - inner);
	}
	PartPoint *point = m_points;
	unsigned int stride = m_shape->m_vertexSize / sizeof(float);
	PartVertex *vertex = (PartVertex *)m_shape->m_memory;
	int hasColor = m_shape->m_format & 0x40;
	int changed = 0;
	for (int i = m_numPoints; i > 0; i--, point++)
	{
		Vector3 position = point->GetPosition();
		Vector3 way = point->GetWay();
		float damage = point->m_damage * (1.0f / 256.0f);
		Vector3 current;
		current.x = position.x + way.x * damage;
		current.y = position.y + way.y * damage;
		current.z = position.z + way.z * damage;
		float scale = point->m_scale * (1.0f / 64.0f);
		int hit = 0;
		range = ranges;
		for (const Contact *contact = contacts.m_begin; contact != contacts.m_end; contact++, range++)
		{
			float strength = contact->m_strength;
			float x = current.x - contact->m_position.x;
			float y = current.y - contact->m_position.y;
			float z = current.z - contact->m_position.z;
			float square = x * x + y * y + z * z;
			float outer = range->m_outerSquare;
			if (square >= outer)
				continue;
			float falloff = 1.0f;
			if (square > range->m_innerSquare)
			{
				falloff = (outer - square) * range->m_scale;
				falloff = (3.0f - (falloff + falloff)) * falloff * falloff;
				if (falloff <= 0.0f)
					continue;
			}
			Vector3 direction(way.x * scale, way.y * scale, way.z * scale);
			float angle = direction.Dot(contact->m_normal);
			if (angle <= 0.0f)
				angle = 0.01f;
			else
				angle += 0.01f;
			float amount = angle * m_strengthScale * strength;
			amount = amount * falloff * scale;
			if (amount > 1.0f)
				amount = 1.0f;
			hit = 1;
			float rest = 1.0f - (amount + damage) * 0.5f;
			damage += (1.0f - (1.0f - rest * rest) * m_unk24) * amount;
			if (damage >= 1.0f)
			{
				damage = 1.0f;
				break;
			}
		}
		if (hit)
		{
			short packedDamage = (short)(damage * 256.0f);
			allDamage |= packedDamage;
			point->m_damage = packedDamage;
			float rest = 1.0f - damage;
			vertex->m_position = Vector3(position.x + way.x * damage, position.y + way.y * damage, position.z + way.z * damage);
			float x = (point->m_normal.m_x * rest + point->m_crushedNormal.m_x * damage) * (1.0f / 1023.0f);
			float y = (point->m_normal.m_y * rest + point->m_crushedNormal.m_y * damage) * (1.0f / 1023.0f);
			float z = (point->m_normal.m_z * rest + point->m_crushedNormal.m_z * damage) * (1.0f / 511.0f);
			float length = FastInverseSqrt(x * x + y * y + z * z);
			vertex->m_normal.x = x * length;
			vertex->m_normal.y = y * length;
			vertex->m_normal.z = z * length;
			if (hasColor)
				vertex->m_color = packedDamage > 8 ? 0xFFFFFFFF : 0xFFFFFF;
			changed = 1;
		}
		vertex = (PartVertex *)((float *)vertex + stride);
	}
	if (changed)
		m_shape->m_unk8 |= 0x4000;
	if (allDamage > 8)
		m_damaged = 1;
	return changed;
}
