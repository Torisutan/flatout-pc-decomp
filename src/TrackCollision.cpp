// File name: inferred, see TrackCollision.h.
#include "FloatToInt.h"
#include "File.h"
#include "TrackCollision.h"
#include "VectorTools.h"

// FUNCTION: FLATOUT 0x004b26b0
// name: inferred - constructor, its callers have the ray on the stack
Ray::Ray()
{
	m_unk74 = true;
	m_unk75 = false;
	m_length = 100.0f;
	m_unk40 = 0.01f;
	m_unk70 = NULL;
}

// FUNCTION: FLATOUT 0x004b26d0
// name: inferred - computes everything that follows from start, direction and length
void Ray::Update()
{
	m_end = m_direction;
	m_end *= m_length;
	m_end += m_start;
	m_distance = m_length;
	m_difference.SetDifference(m_end, m_start);
	if (fabsf(m_direction.x) > 1e-9f)
		m_inverse.x = fabsf(1.0f / m_direction.x);
	else
		m_inverse.x = 1e9f;
	if (fabsf(m_direction.y) > 1e-9f)
		m_inverse.y = fabsf(1.0f / m_direction.y);
	else
		m_inverse.y = 1e9f;
	if (fabsf(m_direction.z) > 1e-9f)
		m_inverse.z = fabsf(1.0f / m_direction.z);
	else
		m_inverse.z = 1e9f;
	const TrackCollision *collision = m_collision;
	Vector3 halfSize(fabsf(m_end.x - m_start.x) * 0.5f, fabsf(m_end.y - m_start.y) * 0.5f, fabsf(m_end.z - m_start.z) * 0.5f);
	Vector3 center((m_end.x + m_start.x) * 0.5f, (m_end.y + m_start.y) * 0.5f, (m_end.z + m_start.z) * 0.5f);
	int x = (int)(center.x * collision->m_scale.x);
	m_box.m_x.m_center = x;
	int y = (int)(center.y * collision->m_scale.y);
	m_box.m_y.m_center = y;
	int z = (int)(center.z * collision->m_scale.z);
	m_box.m_z.m_center = z;
	Vector3 size(halfSize.x + fabsf(x * collision->m_inverseScale.x - center.x), halfSize.y + fabsf(y * collision->m_inverseScale.y - center.y), halfSize.z + fabsf(z * collision->m_inverseScale.z - center.z));
	collision->GetFixedHalfSize(size, &m_box);
	m_box.m_x.m_halfSize++;
	m_box.m_y.m_halfSize++;
	m_box.m_z.m_halfSize++;
}

// FUNCTION: FLATOUT 0x004b28e0
// name: inferred - one triangle alone, the last one that was found. The original has inline assembly for the cross products, written in C++, stays OPEN
bool Ray::Test(const TrackTriangle **triangle, RayHit *hit)
{
	const TrackTriangle *candidate = *triangle;
	if (!candidate || !(candidate->m_flags & (unsigned char)m_flags))
		return false;
	float u;
	float v;
	float distance;
	if (!Intersect(candidate, &u, &v, &distance))
		return false;
	if (!(distance > 0.0f && distance <= m_length))
		return false;
	*triangle = candidate;
	if (!IsSolid(candidate, u, v))
		return false;
	if (hit)
	{
		hit->m_distance = distance;
		hit->m_triangle = candidate;
		hit->m_u = u;
		hit->m_v = v;
	}
	m_distance = distance;
	return true;
}

// FUNCTION: FLATOUT 0x004b2e50
// name: inferred - tells whether the ray meets the box of a node before its end. The unpacking of the box is hand scheduled as in 0x4a8400, that is inline
// assembly in the original, so this stays OPEN
int Ray::Overlaps(const TrackCollisionNode *node) const
{
	Vector3 center;
	Vector3 halfSize;
	center.x = node->m_x.m_center * m_collision->m_inverseScale.x;
	center.y = node->m_y.m_center * m_collision->m_inverseScale.y;
	center.z = node->m_z.m_center * m_collision->m_inverseScale.z;
	halfSize.x = node->m_x.m_halfSize * m_collision->m_inverseHalfSizeScale.x;
	halfSize.y = node->m_y.m_halfSize * m_collision->m_inverseHalfSizeScale.y;
	halfSize.z = node->m_z.m_halfSize * m_collision->m_inverseHalfSizeScale.z;
	Vector3 offset = m_start - center;

	// the farthest side of the box that the ray has to cross
	float distance = 0.0f;
	int axis = 0;
	bool isInside = true;
	if (IsBeyond(halfSize.x, offset.x))
	{
		isInside = false;
		if (!HaveDifferentSigns(offset.x, m_direction.x))
			return 0;
		distance = (fabsf(offset.x) - halfSize.x) * m_inverse.x;
		if (distance > m_length)
			return 0;
	}
	if (IsBeyond(halfSize.y, offset.y))
	{
		isInside = false;
		if (!HaveDifferentSigns(offset.y, m_direction.y))
			return 0;
		float next = (fabsf(offset.y) - halfSize.y) * m_inverse.y;
		if (next > distance)
		{
			if (next > m_length)
				return 0;
			distance = next;
			axis = 1;
		}
	}
	if (IsBeyond(halfSize.z, offset.z))
	{
		if (!HaveDifferentSigns(offset.z, m_direction.z))
			return 0;
		float next = (fabsf(offset.z) - halfSize.z) * m_inverse.z;
		if (next > distance)
		{
			if (next > m_length)
				return 0;
			if (fabsf(next * m_direction.x + offset.x) > halfSize.x || fabsf(next * m_direction.y + offset.y) > halfSize.y)
				return 0;
			return 1;
		}
	}
	else if (isInside)
		return 1;
	if (axis == 0)
	{
		if (fabsf(distance * m_direction.y + offset.y) > halfSize.y || fabsf(distance * m_direction.z + offset.z) > halfSize.z)
			return 0;
	}
	else if (fabsf(distance * m_direction.x + offset.x) > halfSize.x || fabsf(distance * m_direction.z + offset.z) > halfSize.z)
		return 0;
	return 1;
}

// FUNCTION: FLATOUT 0x004b30c0
// name: inferred - finds the nearest triangle on the line. The original has inline assembly for the cross products, written in C++, stays OPEN
int TrackCollision::CastRay(Ray &ray, const Vector3 &start, const TrackCollisionNode *const *nodes, const Vector3 &direction, RayHit *hit, int flags, const TrackTriangle **cached) const
{
	const TrackTriangle *triangles = m_triangles;
	ray.m_vertices = m_vertices;
	ray.m_flags = flags;
	ray.m_start = start;
	ray.m_collision = this;
	ray.m_direction = direction;
	ray.m_cached = cached;
	ray.Update();
	if (cached && *cached)
	{
		if (!ray.m_unk75 && ray.Test(cached, hit))
			return 1;
		*cached = NULL;
	}

	const TrackCollisionNode *stack[1024];
	unsigned int depth = 0;
	bool isFound = false;
	if (nodes)
	{
		if (nodes[0])
			stack[depth++] = nodes[0];
		if (nodes[1])
			stack[depth++] = nodes[1];
		if (nodes[2])
			stack[depth++] = nodes[2];
		if (nodes[3])
			stack[depth++] = nodes[3];
		if (!depth)
			return 0;
	}
	else
		stack[depth++] = m_nodes;

	float nearest = ray.m_length;
	do
	{
		const TrackCollisionNode *node = stack[--depth];
		if (!(node->m_flags & flags) || !(node->Test(ray.m_box) & 0x80000000))
			continue;
		if (node->m_flags & TrackCollisionNode::LEAF)
		{
			int count = (node->m_flags >> 5 & 0x7F) + 1;
			const TrackTriangle *triangle = &triangles[node->m_flags >> 12];
			for (int i = 0; i < count; i++, triangle++)
			{
				if (!(triangle->m_flags & (unsigned char)flags))
					continue;
				const TrackVertex *points[3];
				triangle->GetPoints(ray.m_vertices, points);
				const Vector3 &corner = points[0]->m_position;
				Vector3 first;
				first.SetDifference(points[1]->m_position, corner);
				Vector3 second;
				second.SetDifference(points[2]->m_position, corner);
				Vector3 side;
				SetCross(side, ray.m_direction, second);
				float determinant = first.Dot(side);
				float u;
				float v;
				float distance;
				if (ray.m_unk74)
				{
					if (determinant < 0.000001f)
						continue;
					Vector3 way = ray.m_start - corner;
					float s = side.Dot(way);
					if (s < 0.0f || s > determinant)
						continue;
					Vector3 other;
					SetCross(other, way, first);
					float r = other.Dot(ray.m_direction);
					if (r < 0.0f || r + s > determinant)
						continue;
					float factor = 1.0f / determinant;
					distance = other.Dot(second) * factor;
					u = s * factor;
					v = r * factor;
				}
				else
				{
					if (fabsf(determinant) < 0.000001f)
						continue;
					float factor = 1.0f / determinant;
					Vector3 way = ray.m_start - corner;
					float s = way.Dot(side) * factor;
					if (s < 0.0f || s > 1.0f)
						continue;
					Vector3 other;
					SetCross(other, way, first);
					float r = other.Dot(ray.m_direction) * factor;
					if (r < 0.0f || r + s > 1.0f)
						continue;
					u = s;
					v = r;
					distance = other.Dot(second) * factor;
				}
				if (distance > 0.0f && distance <= nearest)
				{
					if (ray.m_cached)
						*ray.m_cached = triangle;
					if (hit)
					{
						hit->m_distance = distance;
						hit->m_triangle = triangle;
						hit->m_u = u;
						hit->m_v = v;
					}
					nearest = distance;
					isFound = true;
					if (!ray.m_unk75)
					{
						depth = 0;
						break;
					}
				}
			}
		}
		else
		{
			const TrackCollisionNode *children = node->GetChildren();
			stack[depth + 1] = children;
			stack[depth] = children + 1;
			depth += 2;
		}
	} while (depth > 0);
	return isFound;
}

// FUNCTION: FLATOUT 0x004b3700
// name: inferred - as the other CastRay, always from the first node on. It also tests the box of a node against the line itself and lets the ray through the
// holes of a picture. The original has inline assembly for the cross products, written in C++, stays OPEN
bool TrackCollision::CastRay(Ray &ray, const Vector3 &start, const Vector3 &direction, RayHit *hit, int flags, const TrackTriangle **cached) const
{
	const TrackTriangle *triangles = m_triangles;
	ray.m_vertices = m_vertices;
	ray.m_flags = flags;
	ray.m_start = start;
	ray.m_collision = this;
	ray.m_direction = direction;
	ray.m_cached = cached;
	ray.Update();
	if (cached && *cached)
	{
		if (ray.Test(cached, hit) && !ray.m_unk75)
			return true;
		*cached = NULL;
	}

	const TrackCollisionNode *stack[1024];
	unsigned int depth = 0;
	bool isFound = false;
	stack[depth++] = m_nodes;
	do
	{
		const TrackCollisionNode *node = stack[--depth];
		if (!(ray.m_flags & node->m_flags) || !(node->Test(ray.m_box) & 0x80000000) || !ray.Overlaps(node))
			continue;
		if (!(node->m_flags & TrackCollisionNode::LEAF))
		{
			const TrackCollisionNode *children = node->GetChildren();
			stack[depth + 1] = children;
			stack[depth] = children + 1;
			depth += 2;
			continue;
		}
		int count = (node->m_flags >> 5 & 0x7F) + 1;
		const TrackTriangle *triangle = &triangles[node->m_flags >> 12];
		for (int i = 0; i < count; i++, triangle++)
		{
			if (!(triangle->m_flags & (unsigned char)ray.m_flags))
				continue;
			float u;
			float v;
			float distance;
			if (!ray.Intersect(triangle, &u, &v, &distance))
				continue;
			if (!(distance > 0.0f && distance <= ray.m_distance))
				continue;
			if (ray.m_cached)
				*ray.m_cached = triangle;
			if (!ray.IsSolid(triangle, u, v))
				continue;
			if (hit)
			{
				hit->m_distance = distance;
				hit->m_triangle = triangle;
				hit->m_u = u;
				hit->m_v = v;
			}
			ray.m_distance = distance;
			isFound = true;
			if (!ray.m_unk75)
				return isFound;
		}
	} while (depth > 0);
	return isFound;
}

// FUNCTION: FLATOUT 0x004b4410
// name: inferred - constructor
TrackCollision::TrackCollision()
{
	m_nodes = NULL;
	m_triangles = NULL;
	m_vertices = NULL;
	m_unk54 = 0;
}

// FUNCTION: FLATOUT 0x004b4420
// name: inferred - destructor
TrackCollision::~TrackCollision()
{
	free(m_nodes);
	free(m_triangles);
	free(m_vertices);
}

// FUNCTION: FLATOUT 0x004b4440
// name: inferred - false if there is no such file
bool TrackCollision::Load(const char *name)
{
	if (!FileExists(name, 0))
		return false;
	File file;
	file.Open(name, STREAM_READ | FILE_UNK8);
	int value;
	file.Read(&value, sizeof(value));
	if (value == 0x62626161)	// "aabb"
	{
		file.Read(&value, sizeof(value));
		if (value == 0x20020722)
		{
			file.Read(&value, sizeof(value));
			m_unk54 = value;
			int unused;
			file.Read(&unused, sizeof(unused));
			int size;
			file.Read(&size, sizeof(size));
			unsigned char *vertices = (unsigned char *)malloc(size);
			file.Read(vertices, size);
			m_vertices = vertices;
			file.Read(&value, sizeof(value));
			int trianglesSize = value * sizeof(TrackTriangle);
			m_triangles = (TrackTriangle *)malloc(trianglesSize);
			file.Read(m_triangles, trianglesSize);
			file.Read(m_unk30, sizeof(m_unk30));
			file.Read(&m_scale, sizeof(m_scale));
			file.Read(&m_halfSizeScale, sizeof(m_halfSizeScale));
			file.Read(&m_inverseScale, sizeof(m_inverseScale));
			file.Read(&m_inverseHalfSizeScale, sizeof(m_inverseHalfSizeScale));
			int count;
			file.Read(&count, sizeof(count));
			m_nodes = new TrackCollisionNode[count];
			file.Read(m_nodes, count * sizeof(TrackCollisionNode));
		}
	}
	file.Close();
	return true;
}
