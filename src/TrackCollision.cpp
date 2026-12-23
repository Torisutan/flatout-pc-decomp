// File name: inferred, see TrackCollision.h.
#include "File.h"
#include "TrackCollision.h"

// FUNCTION: FLATOUT 0x004b26b0
// name: inferred - constructor, its callers have the ray on the stack
Ray::Ray()
{
	m_unk74 = true;
	m_unk75 = false;
	m_length = 100.0f;
	m_unk40 = 0.01f;
	m_unk70 = 0;
}

// FUNCTION: FLATOUT 0x004b26d0
// name: inferred - computes everything that follows from start, direction and length
void Ray::Update()
{
	m_end = m_direction;
	m_end *= m_length;
	m_end += m_start;
	m_distance = m_length;
	m_difference.x = m_end.x - m_start.x;
	m_difference.y = m_end.y - m_start.y;
	m_difference.z = m_end.z - m_start.z;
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
	m_x.m_center = (int)(center.x * collision->m_scale.x);
	m_y.m_center = (int)(center.y * collision->m_scale.y);
	m_z.m_center = (int)(center.z * collision->m_scale.z);
	halfSize.x += fabsf(m_x.m_center * collision->m_inverseScale.x - center.x);
	halfSize.y += fabsf(m_y.m_center * collision->m_inverseScale.y - center.y);
	halfSize.z += fabsf(m_z.m_center * collision->m_inverseScale.z - center.z);
	m_x.m_halfSize = (int)(halfSize.x * collision->m_halfSizeScale.x + 0.5f);
	m_y.m_halfSize = (int)(halfSize.y * collision->m_halfSizeScale.y + 0.5f);
	m_z.m_halfSize = (int)(halfSize.z * collision->m_halfSizeScale.z + 0.5f);
	m_x.m_halfSize++;
	m_y.m_halfSize++;
	m_z.m_halfSize++;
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
			m_triangles = (TrackTriangle *)malloc(value * sizeof(TrackTriangle));
			file.Read(m_triangles, value * sizeof(TrackTriangle));
			file.Read(m_unk30, sizeof(m_unk30));
			file.Read(&m_scale, sizeof(m_scale));
			file.Read(&m_halfSizeScale, sizeof(m_halfSizeScale));
			file.Read(&m_inverseScale, sizeof(m_inverseScale));
			file.Read(&m_inverseHalfSizeScale, sizeof(m_inverseHalfSizeScale));
			int count;
			file.Read(&count, sizeof(count));
			m_nodes = (TrackCollisionNode *)malloc(count * sizeof(TrackCollisionNode));
			file.Read(m_nodes, count * sizeof(TrackCollisionNode));
		}
	}
	file.Close();
	return true;
}
