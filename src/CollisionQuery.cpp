// Search for the triangles of the track in a box.
// File name: inferred, see CollisionQuery.h.
#include <algorithm>
#include "CollisionQuery.h"

const unsigned char *CollisionQuery::s_vertices;
const TrackTriangle *CollisionQuery::s_triangles;
int CollisionQuery::s_categories;
int CollisionQuery::s_unk6BD944;
Vector3 CollisionQuery::s_low;
Vector3 CollisionQuery::s_high;

// 0x0068bdf4, name: inferred - for each of the 27 combinations three times two bits, from the lowest on the vertex for x, y and z
const unsigned char g_extremeVertices[32] =
{
	0, 1, 2, 4, 5, 6, 8, 9, 10, 16, 17, 18, 20, 21, 22, 24, 25, 26, 32, 33, 34, 36, 37, 38, 40, 41, 42
};

// FUNCTION: FLATOUT 0x004a78e0
// name: inferred - triangles near a box along the axes, returns their number. With nodes the search starts at these four, see 0x4adcd0
int CollisionQuery::FindTriangles(const TrackCollision *track, const TrackCollisionNode *const *nodes, const CenterBox &box, const TrackTriangle **results, int unknown, int categories, int maxResults)
{
	m_results = results;
	m_numFree = maxResults;
	m_track = track;
	s_unk6BD944 = unknown;
	s_categories = categories;
	s_triangles = track->m_triangles;
	s_vertices = track->m_vertices;
	m_box.m_center = box.m_center;
	m_box.m_halfSize = box.m_halfSize;
	SetLimits(m_box);
	int x = (int)(box.m_center.x * track->m_scale.x);
	m_fixedBox.m_x.m_center = x;
	int y = (int)(box.m_center.y * track->m_scale.y);
	m_fixedBox.m_y.m_center = y;
	int z = (int)(box.m_center.z * track->m_scale.z);
	m_fixedBox.m_z.m_center = z;
	Vector3 halfSize(box.m_halfSize.x, box.m_halfSize.y, box.m_halfSize.z);
	halfSize.x += fabsf(x * track->m_inverseScale.x - box.m_center.x);
	halfSize.y += fabsf(y * track->m_inverseScale.y - box.m_center.y);
	halfSize.z += fabsf(z * track->m_inverseScale.z - box.m_center.z);
	track->GetFixedHalfSize(halfSize, &m_fixedBox);
	if (nodes)
	{
		for (int i = 0; i < 4; i++)
		{
			if (nodes[i])
				FindInTree(nodes[i]);
		}
	}
	else
		FindInTree(track->m_nodes);
	return maxResults - m_numFree;
}

// FUNCTION: FLATOUT 0x004a7af0
// name: inferred - goes down from one node, for a box along the axes
void CollisionQuery::FindInTree(const TrackCollisionNode *root)
{
	int numFree = m_numFree;
	const TrackTriangle **results = m_results;
	if (numFree == 0)
		return;
	const TrackCollisionNode *stack[256];
	unsigned int leaves[512];
	stack[0] = root;
	unsigned int numLeaves = 0;
	unsigned int count = 1;
	do
	{
		const TrackCollisionNode *node = stack[--count];
		if ((node->m_flags & s_categories) && (node->Test(m_fixedBox) & 0x80000000))
		{
			if (node->m_flags & TrackCollisionNode::LEAF)
				leaves[numLeaves++] = node->m_flags;
			else
			{
				const TrackCollisionNode *children = node->GetChildren();
				stack[count + 1] = children;
				stack[count] = children + 1;
				count += 2;
			}
		}
	} while (count > 0);
	for (unsigned int i = 0; i < numLeaves; i++)
	{
		int numTriangles = ((leaves[i] >> 5) & 0x7F) + 1;
		const TrackTriangle *triangle = s_triangles + (leaves[i] >> 12);
		do
		{
			if (triangle->m_flags & s_categories)
			{
				const TrackVertex *points[3];
				triangle->GetPoints(s_vertices, points);
				unsigned int lowest = g_extremeVertices[(triangle->m_extremes >> 6) & 31];
				unsigned int highest = g_extremeVertices[triangle->m_extremes >> 11];
				float aboveX = points[highest & 3]->m_position.x - s_low.x;
				float belowX = s_high.x - points[lowest & 3]->m_position.x;
				if (!IsOneNegative(aboveX, belowX))
				{
					highest >>= 2;
					lowest >>= 2;
					float aboveY = points[highest & 3]->m_position.y - s_low.y;
					float belowY = s_high.y - points[lowest & 3]->m_position.y;
					if (!IsOneNegative(aboveY, belowY))
					{
						highest >>= 2;
						lowest >>= 2;
						float aboveZ = points[highest]->m_position.z - s_low.z;
						float belowZ = s_high.z - points[lowest]->m_position.z;
						if (!IsOneNegative(aboveZ, belowZ))
						{
							*results++ = triangle;
							if (--numFree == 0)
								goto full;	// evidence: 0x4a7af0 leaves both loops to the one exit that stores the two members
						}
					}
				}
			}
			triangle++;
		} while (--numTriangles);
	}
full:
	m_numFree = numFree;
	m_results = results;
}

// FUNCTION: FLATOUT 0x004a7da0
// name: inferred - the same for a turned box
int CollisionQuery::FindTriangles(const TrackCollision *track, const TrackCollisionNode *const *nodes, const CenterBox &box, const Matrix &matrix, const TrackTriangle **results, int unknown, int categories, int maxResults)
{
	m_results = results;
	m_numFree = maxResults;
	m_track = track;
	s_unk6BD944 = unknown;
	s_categories = categories;
	s_triangles = track->m_triangles;
	s_vertices = track->m_vertices;
	SetBox(box, matrix);
	int x = (int)(m_bounds.m_center.x * track->m_scale.x);
	m_fixedBox.m_x.m_center = x;
	int y = (int)(m_bounds.m_center.y * track->m_scale.y);
	m_fixedBox.m_y.m_center = y;
	int z = (int)(m_bounds.m_center.z * track->m_scale.z);
	m_fixedBox.m_z.m_center = z;
	Vector3 halfSize(m_bounds.m_halfSize.x, m_bounds.m_halfSize.y, m_bounds.m_halfSize.z);
	halfSize.x += fabsf(x * track->m_inverseScale.x - m_bounds.m_center.x);
	halfSize.y += fabsf(y * track->m_inverseScale.y - m_bounds.m_center.y);
	halfSize.z += fabsf(z * track->m_inverseScale.z - m_bounds.m_center.z);
	track->GetFixedHalfSize(halfSize, &m_fixedBox);
	if (nodes)
	{
		for (int i = 0; i < 4; i++)
		{
			if (nodes[i])
				FindInTreeTurned(nodes[i]);
		}
	}
	else
		FindInTreeTurned(track->m_nodes);
	return maxResults - m_numFree;
}

// FUNCTION: FLATOUT 0x004a7f40
// name: inferred - goes down from one node, for a turned box
void CollisionQuery::FindInTreeTurned(const TrackCollisionNode *root)
{
	int numFree = m_numFree;
	const TrackTriangle **results = m_results;
	if (numFree == 0)
		return;
	const TrackCollisionNode *stack[512];
	unsigned int leaves[512];
	stack[0] = root;
	unsigned int numLeaves = 0;
	unsigned int count = 1;
	do
	{
		const TrackCollisionNode *node = stack[--count];
		if ((node->m_flags & s_categories) && (node->Test(m_fixedBox) & 0x80000000))
		{
			if (node->m_flags & TrackCollisionNode::LEAF)
			{
				if (OverlapsNode(node))
					leaves[numLeaves++] = node->m_flags;
			}
			else
			{
				const TrackCollisionNode *children = node->GetChildren();
				stack[count + 1] = children;
				stack[count] = children + 1;
				count += 2;
			}
		}
	} while (count > 0);
	for (unsigned int i = 0; i < numLeaves; i++)
	{
		int numTriangles = ((leaves[i] >> 5) & 0x7F) + 1;
		const TrackTriangle *triangle = s_triangles + (leaves[i] >> 12);
		do
		{
			if ((triangle->m_flags & s_categories) && OverlapsTriangle(triangle))
			{
				*results++ = triangle;
				if (--numFree == 0)
				{
					goto full;	// evidence: 0x4a7f40 leaves both loops to the one exit that stores the two members
				}
			}
			triangle++;
		} while (--numTriangles);
	}
full:
	m_numFree = numFree;
	m_results = results;
}

// FUNCTION: FLATOUT 0x004a80c0
// name: inferred - a triangle against the turned box, along its axes. The original has fcomi and fcmov here, that is inline assembly, so this stays open
bool CollisionQuery::OverlapsTriangle(const TrackTriangle *triangle) const
{
	const TrackVertex *points[3];
	triangle->GetPoints(s_vertices, points);
	unsigned int lowest = g_extremeVertices[(triangle->m_extremes >> 6) & 31];
	unsigned int highest = g_extremeVertices[triangle->m_extremes >> 11];
	float aboveX = points[highest & 3]->m_position.x - s_low.x;
	float belowX = s_high.x - points[lowest & 3]->m_position.x;
	if (IsOneNegative(aboveX, belowX))
		return false;
	highest >>= 2;
	lowest >>= 2;
	float aboveY = points[highest & 3]->m_position.y - s_low.y;
	float belowY = s_high.y - points[lowest & 3]->m_position.y;
	if (IsOneNegative(aboveY, belowY))
		return false;
	highest >>= 2;
	lowest >>= 2;
	float aboveZ = points[highest]->m_position.z - s_low.z;
	float belowZ = s_high.z - points[lowest]->m_position.z;
	if (IsOneNegative(aboveZ, belowZ))
		return false;
	float a, b, c;
	a = points[0]->m_position.x * m_inverse.m[0][0] + points[0]->m_position.y * m_inverse.m[1][0] + points[0]->m_position.z * m_inverse.m[2][0] + m_inverse.m[3][0];
	b = points[1]->m_position.x * m_inverse.m[0][0] + points[1]->m_position.y * m_inverse.m[1][0] + points[1]->m_position.z * m_inverse.m[2][0] + m_inverse.m[3][0];
	c = points[2]->m_position.x * m_inverse.m[0][0] + points[2]->m_position.y * m_inverse.m[1][0] + points[2]->m_position.z * m_inverse.m[2][0] + m_inverse.m[3][0];
	if (std::min(std::min(a, b), c) > m_box.m_halfSize.x || std::max(std::max(a, b), c) < -m_box.m_halfSize.x)
		return false;
	a = points[0]->m_position.x * m_inverse.m[0][1] + points[0]->m_position.y * m_inverse.m[1][1] + points[0]->m_position.z * m_inverse.m[2][1] + m_inverse.m[3][1];
	b = points[1]->m_position.x * m_inverse.m[0][1] + points[1]->m_position.y * m_inverse.m[1][1] + points[1]->m_position.z * m_inverse.m[2][1] + m_inverse.m[3][1];
	c = points[2]->m_position.x * m_inverse.m[0][1] + points[2]->m_position.y * m_inverse.m[1][1] + points[2]->m_position.z * m_inverse.m[2][1] + m_inverse.m[3][1];
	if (std::min(std::min(a, b), c) > m_box.m_halfSize.y || std::max(std::max(a, b), c) < -m_box.m_halfSize.y)
		return false;
	a = points[0]->m_position.x * m_inverse.m[0][2] + points[0]->m_position.y * m_inverse.m[1][2] + points[0]->m_position.z * m_inverse.m[2][2] + m_inverse.m[3][2];
	b = points[1]->m_position.x * m_inverse.m[0][2] + points[1]->m_position.y * m_inverse.m[1][2] + points[1]->m_position.z * m_inverse.m[2][2] + m_inverse.m[3][2];
	c = points[2]->m_position.x * m_inverse.m[0][2] + points[2]->m_position.y * m_inverse.m[1][2] + points[2]->m_position.z * m_inverse.m[2][2] + m_inverse.m[3][2];
	if (std::min(std::min(a, b), c) > m_box.m_halfSize.z || std::max(std::max(a, b), c) < -m_box.m_halfSize.z)
		return false;
	return true;
}

// FUNCTION: FLATOUT 0x004a8400
// name: inferred - a box of the track against the turned box, with the 15 axes that can separate them. The original unpacks the box with
// inline assembly, so this stays open
bool CollisionQuery::OverlapsNode(const TrackCollisionNode *node) const
{
	Vector3 center;
	Vector3 halfSize;
	center.x = node->m_x.m_center * m_track->m_inverseScale.x;
	center.y = node->m_y.m_center * m_track->m_inverseScale.y;
	center.z = node->m_z.m_center * m_track->m_inverseScale.z;
	halfSize.x = node->m_x.m_halfSize * m_track->m_inverseHalfSizeScale.x;
	halfSize.y = node->m_y.m_halfSize * m_track->m_inverseHalfSizeScale.y;
	halfSize.z = node->m_z.m_halfSize * m_track->m_inverseHalfSizeScale.z;
	Vector3 delta;
	delta.x = m_bounds.m_center.x - center.x;
	delta.y = m_bounds.m_center.y - center.y;
	delta.z = m_bounds.m_center.z - center.z;
	if (fabsf(delta.x * m_matrix.m[0][0] + delta.y * m_matrix.m[0][1] + delta.z * m_matrix.m[0][2]) > halfSize.x * m_absolute.m[0][0] + halfSize.y * m_absolute.m[0][1] + halfSize.z * m_absolute.m[0][2] + m_box.m_halfSize.x)
		return false;
	if (fabsf(delta.x * m_matrix.m[1][0] + delta.y * m_matrix.m[1][1] + delta.z * m_matrix.m[1][2]) > halfSize.x * m_absolute.m[1][0] + halfSize.y * m_absolute.m[1][1] + halfSize.z * m_absolute.m[1][2] + m_box.m_halfSize.y)
		return false;
	if (fabsf(delta.x * m_matrix.m[2][0] + delta.y * m_matrix.m[2][1] + delta.z * m_matrix.m[2][2]) > halfSize.x * m_absolute.m[2][0] + halfSize.y * m_absolute.m[2][1] + halfSize.z * m_absolute.m[2][2] + m_box.m_halfSize.z)
		return false;
	if (fabsf(delta.z * m_matrix.m[0][1] - delta.y * m_matrix.m[0][2]) > halfSize.z * m_absolute.m[0][1] + halfSize.y * m_absolute.m[0][2] + m_edgeSizes[0].x)
		return false;
	if (fabsf(delta.z * m_matrix.m[1][1] - delta.y * m_matrix.m[1][2]) > halfSize.z * m_absolute.m[1][1] + halfSize.y * m_absolute.m[1][2] + m_edgeSizes[0].y)
		return false;
	if (fabsf(delta.z * m_matrix.m[2][1] - delta.y * m_matrix.m[2][2]) > halfSize.z * m_absolute.m[2][1] + halfSize.y * m_absolute.m[2][2] + m_edgeSizes[0].z)
		return false;
	if (fabsf(delta.x * m_matrix.m[0][2] - delta.z * m_matrix.m[0][0]) > halfSize.x * m_absolute.m[0][2] + halfSize.z * m_absolute.m[0][0] + m_edgeSizes[1].x)
		return false;
	if (fabsf(delta.x * m_matrix.m[1][2] - delta.z * m_matrix.m[1][0]) > halfSize.x * m_absolute.m[1][2] + halfSize.z * m_absolute.m[1][0] + m_edgeSizes[1].y)
		return false;
	if (fabsf(delta.x * m_matrix.m[2][2] - delta.z * m_matrix.m[2][0]) > halfSize.x * m_absolute.m[2][2] + halfSize.z * m_absolute.m[2][0] + m_edgeSizes[1].z)
		return false;
	if (fabsf(delta.y * m_matrix.m[0][0] - delta.x * m_matrix.m[0][1]) > halfSize.y * m_absolute.m[0][0] + halfSize.x * m_absolute.m[0][1] + m_edgeSizes[2].x)
		return false;
	if (fabsf(delta.y * m_matrix.m[1][0] - delta.x * m_matrix.m[1][1]) > halfSize.y * m_absolute.m[1][0] + halfSize.x * m_absolute.m[1][1] + m_edgeSizes[2].y)
		return false;
	if (fabsf(delta.y * m_matrix.m[2][0] - delta.x * m_matrix.m[2][1]) > halfSize.y * m_absolute.m[2][0] + halfSize.x * m_absolute.m[2][1] + m_edgeSizes[2].z)
		return false;
	return true;
}

// FUNCTION: FLATOUT 0x004a9d60
// name: inferred - prepares everything for a turned box
void CollisionQuery::SetBox(const CenterBox &box, const Matrix &matrix)
{
	m_box.m_center = box.m_center;
	m_box.m_halfSize = box.m_halfSize;
	m_bounds.SetTransformed(matrix, box.m_center, box.m_halfSize);
	SetLimits(m_bounds);
	m_matrix = matrix;
	m_matrix.m[3][0] = m_bounds.m_center.x;
	m_matrix.m[3][1] = m_bounds.m_center.y;
	m_matrix.m[3][2] = m_bounds.m_center.z;
	m_inverse.SetInverseColumn(0, m_matrix);
	m_inverse.SetInverseColumn(1, m_matrix);
	m_inverse.SetInverseColumn(2, m_matrix);
	m_inverse.SetLastColumn();
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
			m_absolute.m[i][j] = fabsf(m_matrix.m[i][j]);
	}
	m_edgeSizes[0].x = box.m_halfSize.y * m_absolute.m[2][0] + box.m_halfSize.z * m_absolute.m[1][0];
	m_edgeSizes[0].y = box.m_halfSize.x * m_absolute.m[2][0] + box.m_halfSize.z * m_absolute.m[0][0];
	m_edgeSizes[0].z = box.m_halfSize.x * m_absolute.m[1][0] + box.m_halfSize.y * m_absolute.m[0][0];
	m_edgeSizes[1].x = box.m_halfSize.y * m_absolute.m[2][1] + box.m_halfSize.z * m_absolute.m[1][1];
	m_edgeSizes[1].y = box.m_halfSize.x * m_absolute.m[2][1] + box.m_halfSize.z * m_absolute.m[0][1];
	m_edgeSizes[1].z = box.m_halfSize.x * m_absolute.m[1][1] + box.m_halfSize.y * m_absolute.m[0][1];
	m_edgeSizes[2].x = box.m_halfSize.y * m_absolute.m[2][2] + box.m_halfSize.z * m_absolute.m[1][2];
	m_edgeSizes[2].y = box.m_halfSize.x * m_absolute.m[2][2] + box.m_halfSize.z * m_absolute.m[0][2];
	m_edgeSizes[2].z = box.m_halfSize.x * m_absolute.m[1][2] + box.m_halfSize.y * m_absolute.m[0][2];
}
