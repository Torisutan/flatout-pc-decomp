// Search for the triangles of the track in a box.
// File name: inferred, see CollisionQuery.h.
#define NOMINMAX	// std::min and std::max below
#include <algorithm>
#include "Car.h"
#include "CollisionQuery.h"
#include "DynamicObject.h"
#include "FloatToInt.h"
#include "VectorTools.h"

const unsigned char *CollisionQuery::s_vertices;
const TrackTriangle *CollisionQuery::s_triangles;
const RigidBody *CollisionQuery::s_body;
int CollisionQuery::s_categories;
const SurfaceProperties *CollisionQuery::s_surfaces;
Vector3 CollisionQuery::s_low;
Vector3 CollisionQuery::s_high;
const unsigned char *TrackCollision::s_vertices;

// 0x0068bdf4, name: inferred - for each of the 27 combinations three times two bits, from the lowest on the vertex for x, y and z
const unsigned char g_extremeVertices[32] =
{
	0, 1, 2, 4, 5, 6, 8, 9, 10, 16, 17, 18, 20, 21, 22, 24, 25, 26, 32, 33, 34, 36, 37, 38, 40, 41, 42
};

// FUNCTION: FLATOUT 0x004a78e0
// name: inferred - triangles near a box along the axes, returns their number. With nodes the search starts at these four, see 0x4adcd0
int CollisionQuery::FindTriangles(const TrackCollision *track, const TrackCollisionNode *const *nodes, const CenterBox &box, const TrackTriangle **results, const SurfaceProperties *surfaces, int categories, int maxResults)
{
	m_results = results;
	m_numFree = maxResults;
	m_track = track;
	s_surfaces = surfaces;
	s_categories = categories;
	s_triangles = track->m_triangles;
	s_vertices = track->m_vertices;
	m_box.m_center = box.m_center;
	m_box.m_halfSize = box.m_halfSize;
	SetLimits(m_box.m_center, m_box.m_halfSize);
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
int CollisionQuery::FindTriangles(const TrackCollision *track, const TrackCollisionNode *const *nodes, const CenterBox &box, const Matrix &matrix, const TrackTriangle **results, const SurfaceProperties *surfaces, int categories, int maxResults)
{
	m_results = results;
	m_numFree = maxResults;
	m_track = track;
	s_surfaces = surfaces;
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
// name: inferred - a triangle against the turned box, along its axes
// evidence: inline assembly - fcomi, fcmovnb and fcmovb, which the compiler does not make, three times the same block for the smallest and the largest of three numbers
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
	Vector3 a, b, c;
	float smallest, largest;
	a.x = points[0]->m_position.x * m_inverse.m[0][0] + points[0]->m_position.y * m_inverse.m[1][0] + points[0]->m_position.z * m_inverse.m[2][0] + m_inverse.m[3][0];
	b.x = points[1]->m_position.x * m_inverse.m[0][0] + points[1]->m_position.y * m_inverse.m[1][0] + points[1]->m_position.z * m_inverse.m[2][0] + m_inverse.m[3][0];
	c.x = points[2]->m_position.x * m_inverse.m[0][0] + points[2]->m_position.y * m_inverse.m[1][0] + points[2]->m_position.z * m_inverse.m[2][0] + m_inverse.m[3][0];
	__asm
	{
		fld a.x
		fld b.x
		fld c.x
		fld c.x
		fcomi st, st(3)
		fcmovnb st, st(3)
		fcomi st, st(2)
		fcmovnb st, st(2)
		fxch st(3)
		fcomi st, st(1)
		fcmovb st, st(1)
		fcomi st, st(2)
		fcmovb st, st(2)
		fstp largest
		fcompp
		fstp smallest
	}
	if (smallest > m_box.m_halfSize.x || -m_box.m_halfSize.x > largest)
		return false;
	a.y = points[0]->m_position.x * m_inverse.m[0][1] + points[0]->m_position.y * m_inverse.m[1][1] + points[0]->m_position.z * m_inverse.m[2][1] + m_inverse.m[3][1];
	b.y = points[1]->m_position.x * m_inverse.m[0][1] + points[1]->m_position.y * m_inverse.m[1][1] + points[1]->m_position.z * m_inverse.m[2][1] + m_inverse.m[3][1];
	c.y = points[2]->m_position.x * m_inverse.m[0][1] + points[2]->m_position.y * m_inverse.m[1][1] + points[2]->m_position.z * m_inverse.m[2][1] + m_inverse.m[3][1];
	__asm
	{
		fld a.y
		fld b.y
		fld c.y
		fld c.y
		fcomi st, st(3)
		fcmovnb st, st(3)
		fcomi st, st(2)
		fcmovnb st, st(2)
		fxch st(3)
		fcomi st, st(1)
		fcmovb st, st(1)
		fcomi st, st(2)
		fcmovb st, st(2)
		fstp largest
		fcompp
		fstp smallest
	}
	if (smallest > m_box.m_halfSize.y || -m_box.m_halfSize.y > largest)
		return false;
	a.z = points[0]->m_position.x * m_inverse.m[0][2] + points[0]->m_position.y * m_inverse.m[1][2] + points[0]->m_position.z * m_inverse.m[2][2] + m_inverse.m[3][2];
	b.z = points[1]->m_position.x * m_inverse.m[0][2] + points[1]->m_position.y * m_inverse.m[1][2] + points[1]->m_position.z * m_inverse.m[2][2] + m_inverse.m[3][2];
	c.z = points[2]->m_position.x * m_inverse.m[0][2] + points[2]->m_position.y * m_inverse.m[1][2] + points[2]->m_position.z * m_inverse.m[2][2] + m_inverse.m[3][2];
	__asm
	{
		fld a.z
		fld b.z
		fld c.z
		fld c.z
		fcomi st, st(3)
		fcmovnb st, st(3)
		fcomi st, st(2)
		fcmovnb st, st(2)
		fxch st(3)
		fcomi st, st(1)
		fcmovb st, st(1)
		fcomi st, st(2)
		fcmovb st, st(2)
		fstp largest
		fcompp
		fstp smallest
	}
	if (smallest > m_box.m_halfSize.z || -m_box.m_halfSize.z > largest)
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

// FUNCTION: FLATOUT 0x004a87d0
// name: inferred - contacts of the turned box with one triangle: cuts the triangle off at the six sides of the box, each corner that is left makes a contact
// evidence: inline assembly - fcomi and fcmovnb, which the compiler does not make, for the smallest of three depths
int CollisionQuery::CollideTriangle(const TrackTriangle *triangle)
{
	Vector4 firstPoints[8];
	Vector4 secondPoints[8];
	const TrackVertex *points[3];
	triangle->GetPoints(s_vertices, points);
	unsigned int lowest = g_extremeVertices[(triangle->m_extremes >> 6) & 31];
	unsigned int highest = g_extremeVertices[triangle->m_extremes >> 11];
	float aboveX = points[highest & 3]->m_position.x - s_low.x;
	float belowX = s_high.x - points[lowest & 3]->m_position.x;
	if (IsOneNegative(aboveX, belowX))
		return 0;
	highest >>= 2;
	lowest >>= 2;
	float aboveY = points[highest & 3]->m_position.y - s_low.y;
	float belowY = s_high.y - points[lowest & 3]->m_position.y;
	if (IsOneNegative(aboveY, belowY))
		return 0;
	highest >>= 2;
	lowest >>= 2;
	float aboveZ = points[highest]->m_position.z - s_low.z;
	float belowZ = s_high.z - points[lowest]->m_position.z;
	if (IsOneNegative(aboveZ, belowZ))
		return 0;

	Vector4 high;
	high = m_box.m_halfSize;
	Vector3 low(-high.x, -high.y, -high.z);
	Vector4 a, b, c;
	a = points[0]->m_position;
	b = points[1]->m_position;
	c = points[2]->m_position;
	unsigned int firstSides[8];
	unsigned int secondSides[8];
	Vector4 *polygon = firstPoints;
	Vector4 *newPolygon = secondPoints;
	unsigned int *polygonSides = firstSides;
	unsigned int *newSides = secondSides;
	int count = 3;
	unsigned int side = 1;
	TransformPoint(firstPoints[0], a, m_inverse);
	TransformPoint(firstPoints[1], b, m_inverse);
	TransformPoint(firstPoints[2], c, m_inverse);

	// the plane of the triangle has to cross the box
	Vector3 normal;
	{
		Vector3 first(firstPoints[1].x - firstPoints[0].x, firstPoints[1].y - firstPoints[0].y, firstPoints[1].z - firstPoints[0].z);
		Vector3 second(firstPoints[2].x - firstPoints[0].x, firstPoints[2].y - firstPoints[0].y, firstPoints[2].z - firstPoints[0].z);
		normal.x = first.y * second.z - first.z * second.y;
		normal.y = first.z * second.x - first.x * second.z;
		normal.z = first.x * second.y - first.y * second.x;
	}
	Vector3 nearest(GetFarSide(high.x, normal.x), GetFarSide(high.y, normal.y), GetFarSide(high.z, normal.z));
	float extent = normal.Dot(nearest);
	float distance = firstPoints[0].x * normal.x + firstPoints[0].y * normal.y + firstPoints[0].z * normal.z;
	if (extent > distance || -extent < distance)
		return 0;

	{
		unsigned int pointSides = 0;
		if (firstPoints[0].x > high.x)
			pointSides |= 1;
		else if (firstPoints[0].x < low.x)
			pointSides |= 8;
		if (firstPoints[0].y > high.y)
			pointSides |= 2;
		else if (firstPoints[0].y < low.y)
			pointSides |= 0x10;
		if (firstPoints[0].z > high.z)
			pointSides |= 4;
		else if (firstPoints[0].z < low.z)
			pointSides |= 0x20;
		firstSides[0] = pointSides;
	}
	{
		unsigned int pointSides = 0;
		if (firstPoints[1].x > high.x)
			pointSides |= 1;
		else if (firstPoints[1].x < low.x)
			pointSides |= 8;
		if (firstPoints[1].y > high.y)
			pointSides |= 2;
		else if (firstPoints[1].y < low.y)
			pointSides |= 0x10;
		if (firstPoints[1].z > high.z)
			pointSides |= 4;
		else if (firstPoints[1].z < low.z)
			pointSides |= 0x20;
		firstSides[1] = pointSides;
	}
	{
		unsigned int pointSides = 0;
		if (firstPoints[2].x > high.x)
			pointSides |= 1;
		else if (firstPoints[2].x < low.x)
			pointSides |= 8;
		if (firstPoints[2].y > high.y)
			pointSides |= 2;
		else if (firstPoints[2].y < low.y)
			pointSides |= 0x10;
		if (firstPoints[2].z > high.z)
			pointSides |= 4;
		else if (firstPoints[2].z < low.z)
			pointSides |= 0x20;
		firstSides[2] = pointSides;
	}
	unsigned int sides = firstSides[0] | firstSides[1] | firstSides[2];
	if (firstSides[0] & firstSides[1] & firstSides[2])
		return 0;

	int i;
	for (i = 0; i < 3; i++, side <<= 1)
	{
		if (sides & side)
		{
			int newCount = 0;
			sides = 0;
			for (int j = 0; j < count; j++)
			{
				int next = j + 1;
				if (next == count)
					next = 0;
				if ((polygonSides[j] & side) != (polygonSides[next] & side))
				{
					const Vector4 &start = polygon[j];
					const Vector4 &end = polygon[next];
					float share = ((&high.x)[i] - (&start.x)[i]) / ((&end.x)[i] - (&start.x)[i]);
					Vector4 &point = newPolygon[newCount];
					point.x = (end.x - start.x) * share + start.x;
					point.y = (end.y - start.y) * share + start.y;
					point.z = (end.z - start.z) * share + start.z;
					float x = point.x;
					float y = point.y;
					float z = point.z;
					unsigned int pointSides = 0x40;
					if (x > high.x)
						pointSides |= 1;
					else if (x < low.x)
						pointSides |= 8;
					if (y > high.y)
						pointSides |= 2;
					else if (y < low.y)
						pointSides |= 0x10;
					if (z > high.z)
						pointSides |= 4;
					else if (z < low.z)
						pointSides |= 0x20;
					newSides[newCount] = pointSides;
					sides |= pointSides;
					newCount++;
					if (polygonSides[j] & side)
					{
						newPolygon[newCount] = end;
						newSides[newCount] = polygonSides[next];
						sides |= polygonSides[next];
						newCount++;
					}
				}
				else if (!(polygonSides[j] & side))
				{
					newPolygon[newCount] = polygon[next];
					newSides[newCount] = polygonSides[next];
					sides |= polygonSides[next];
					newCount++;
				}
			}
			count = newCount;
			std::swap(polygon, newPolygon);
			std::swap(polygonSides, newSides);
		}
	}
	for (i = 0; i < 3; i++, side <<= 1)
	{
		if (sides & side)
		{
			int newCount = 0;
			sides = 0;
			for (int j = 0; j < count; j++)
			{
				int next = j + 1;
				if (next == count)
					next = 0;
				if ((polygonSides[j] & side) != (polygonSides[next] & side))
				{
					const Vector4 &start = polygon[j];
					const Vector4 &end = polygon[next];
					float share = (-(&high.x)[i] - (&start.x)[i]) / ((&end.x)[i] - (&start.x)[i]);
					Vector4 &point = newPolygon[newCount];
					point.x = (end.x - start.x) * share + start.x;
					point.y = (end.y - start.y) * share + start.y;
					point.z = (end.z - start.z) * share + start.z;
					float x = point.x;
					float y = point.y;
					float z = point.z;
					unsigned int pointSides = 0x40;
					if (x > high.x)
						pointSides |= 1;
					else if (x < low.x)
						pointSides |= 8;
					if (y > high.y)
						pointSides |= 2;
					else if (y < low.y)
						pointSides |= 0x10;
					if (z > high.z)
						pointSides |= 4;
					else if (z < low.z)
						pointSides |= 0x20;
					newSides[newCount] = pointSides;
					sides |= pointSides;
					newCount++;
					if (polygonSides[j] & side)
					{
						newPolygon[newCount] = end;
						newSides[newCount] = polygonSides[next];
						sides |= polygonSides[next];
						newCount++;
					}
				}
				else if (!(polygonSides[j] & side))
				{
					newPolygon[newCount] = polygon[next];
					newSides[newCount] = polygonSides[next];
					sides |= polygonSides[next];
					newCount++;
				}
			}
			count = newCount;
			std::swap(polygon, newPolygon);
			std::swap(polygonSides, newSides);
		}
	}
	if (count == 0)
		return 0;

	{
		Vector3 first(b.x - a.x, b.y - a.y, b.z - a.z);
		Vector3 second(c.x - a.x, c.y - a.y, c.z - a.z);
		normal.x = first.y * second.z - first.z * second.y;
		normal.y = first.z * second.x - first.x * second.z;
		normal.z = first.x * second.y - first.y * second.x;
	}
	float scale = 1.0f / count;
	Vector3 center(0.0f, 0.0f, 0.0f);
	for (i = 0; i < count; i++)
	{
		center.x += polygon[i].x;
		center.y += polygon[i].y;
		center.z += polygon[i].z;
	}
	center *= scale;

	// only where the body moves towards the triangle
	Vector3 point;
	TransformPoint(point, center, m_matrix);
	ContactPoint contact;
	contact.m_point = point;
	GetSpeedAt(contact.m_unk18, *s_body, point);
	if (contact.m_unk18.Dot(normal) >= 0.0f)
		return 0;
	contact.m_surface = triangle->GetSurface();
	Normalize(normal);
	contact.m_normal = normal;
	int numContacts = count < m_numFree ? count : m_numFree;
	for (i = 0; i < numContacts; i++)
	{
		Vector3 way(polygon[i].x - center.x, polygon[i].y - center.y, polygon[i].z - center.z);
		Vector3 place(way.x * 0.75f + center.x, way.y * 0.75f + center.y, way.z * 0.75f + center.z);
		TransformPoint(contact.m_point, place, m_matrix);
		contact.m_unk24 = place;
		float depthX = high.x - fabsf(place.x);
		float depthY = high.y - fabsf(place.y);
		float depthZ = high.z - fabsf(place.z);
		__asm
		{
			fld depthX
			fld depthY
			fld depthZ
			fcomi st, st(1)
			fcmovnb st, st(1)
			fcomi st, st(2)
			fcmovnb st, st(2)
			fstp contact.m_depth
			fcompp
		}
		*m_contacts++ = contact;
	}
	m_numFree -= numContacts;
	return numContacts;
}

// FUNCTION: FLATOUT 0x004a9a50
// name: inferred - contacts of a body with the triangles of the track, returns their number
int CollisionQuery::FindContacts(const TrackCollision *track, const TrackCollisionNode *const *nodes, const RigidBody *body, ContactPoint *contacts, const SurfaceProperties *surfaces, int categories, int maxContacts)
{
	const TrackCollisionNode *stack[512];
	unsigned int leaves[512];
	unsigned int numLeaves = 0;
	unsigned int count = 0;
	m_contacts = contacts;
	m_numFree = maxContacts;
	m_track = track;
	s_surfaces = surfaces;
	s_categories = categories;
	s_body = body;
	s_triangles = track->m_triangles;
	s_vertices = track->m_vertices;
	if (nodes)
	{
		for (int i = 0; i < 4; i++)
		{
			if (nodes[i])
				stack[count++] = nodes[i];
		}
		if (count == 0)
			return 0;
	}
	else
	{
		stack[0] = track->m_nodes;
		count = 1;
	}
	SetBox(body->m_box, body->m_matrix);
	track->GetFixedCenter(m_bounds.m_center, &m_fixedBox);
	Vector3 halfSize(m_bounds.m_halfSize.x, m_bounds.m_halfSize.y, m_bounds.m_halfSize.z);
	halfSize.x += fabsf(m_fixedBox.m_x.m_center * track->m_inverseScale.x - m_bounds.m_center.x);
	halfSize.y += fabsf(m_fixedBox.m_y.m_center * track->m_inverseScale.y - m_bounds.m_center.y);
	halfSize.z += fabsf(m_fixedBox.m_z.m_center * track->m_inverseScale.z - m_bounds.m_center.z);
	track->GetFixedHalfSize(halfSize, &m_fixedBox);
	do
	{
		const TrackCollisionNode *node = stack[--count];
		if ((node->m_flags & categories) && (node->Test(m_fixedBox) & 0x80000000))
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
	if (numLeaves > 0)
	{
		for (unsigned int i = 0; i < numLeaves; i++)
		{
			int numTriangles = ((leaves[i] >> 5) & 0x7F) + 1;
			const TrackTriangle *triangle = s_triangles + (leaves[i] >> 12);
			do
			{
				if ((triangle->m_flags & categories) && CollideTriangle(triangle) && m_numFree == 0)
					return maxContacts - m_numFree;
				triangle++;
			} while (--numTriangles);
		}
	}
	return maxContacts - m_numFree;
}

// FUNCTION: FLATOUT 0x004a9d60
// name: inferred - prepares everything for a turned box
void CollisionQuery::SetBox(const CenterBox &box, const Matrix &matrix)
{
	m_box.m_center = box.m_center;
	m_box.m_halfSize = box.m_halfSize;
	m_bounds.SetTransformed(matrix, box.m_center, box.m_halfSize);
	SetLimits(m_bounds.m_center, m_bounds.m_halfSize);
	m_matrix = matrix;
	m_matrix.SetPosition(m_bounds.m_center);
	m_inverse.SetInverseColumn(0, m_matrix);
	m_inverse.SetInverseColumn(1, m_matrix);
	m_inverse.SetInverseColumn(2, m_matrix);
	m_inverse.SetLastColumn();
	GetAbsolute(m_matrix, &m_absolute);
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

// FUNCTION: FLATOUT 0x004aa010
// name: inferred - moves a sphere along a line and stops at the first triangle, edge or corner. At an edge the normal is the way out if wanted
// Stays open: the exe has the cross product in inline assembly.
bool TrackCollision::SweepSphere(TrackHit *hit, const Segment &line, float radius, const TrackTriangle *const *triangles, int count, float *fraction, bool pushOut) const
{
	bool atEdge = false;
	bool found = false;
	if (line.m_direction.LengthSquared() < 0.001f)
	{
		found = TestSphere(hit, line.m_start, radius, triangles, count, pushOut);
		if (found)
			*fraction = 0.0f;
		return found;
	}

	s_vertices = m_vertices;
	float best = *fraction;
	for (int i = 0; i < count; i++)
	{
		const TrackTriangle *triangle = triangles[i];
		const TrackVertex *points[3];
		triangle->GetPoints(s_vertices, points);
		Vector3 edge1 = points[1]->m_position - points[0]->m_position;
		Vector3 edge2 = points[2]->m_position - points[0]->m_position;
		Vector3 normal;
		SetCross(normal, edge1, edge2);
		float speed = normal.Dot(line.m_direction);
		if (speed >= 0.0f)
			continue;
		float scale = FastInverseSqrt(normal.LengthSquared());
		normal *= scale;
		float distance = normal.Dot(points[0]->m_position) + radius - normal.Dot(line.m_start);
		float t = distance / (scale * speed);
		if (t >= 0.0f && t < best)
		{
			Vector3 position = line.m_direction * t + line.m_start;
			position += normal * -radius;
			if (IsPointInTriangle(points[0]->m_position, points[1]->m_position, points[2]->m_position, position))
			{
				best = t;
				hit->m_position = position;
				hit->m_normal = normal;
				hit->m_unk18 = normal;
				hit->m_surface = triangle->GetSurface();
				atEdge = false;
				found = true;
			}
			else
			{
				Segment edge;
				edge.m_start = points[0]->m_position;
				edge.m_direction = edge1;
				if (SweepSphereAgainstEdge(line, edge, radius, hit->m_position, &best))
				{
					hit->m_unk18 = normal;
					hit->m_surface = triangle->GetSurface();
					atEdge = true;
					found = true;
				}
				edge.m_start = points[1]->m_position;
				edge.m_direction = points[2]->m_position - points[1]->m_position;
				if (SweepSphereAgainstEdge(line, edge, radius, hit->m_position, &best))
				{
					hit->m_unk18 = normal;
					hit->m_surface = triangle->GetSurface();
					atEdge = true;
					found = true;
				}
				edge.m_start = points[2]->m_position;
				edge.m_direction = Vector3(-edge2.x, -edge2.y, -edge2.z);
				if (SweepSphereAgainstEdge(line, edge, radius, hit->m_position, &best))
				{
					hit->m_unk18 = normal;
					hit->m_surface = triangle->GetSurface();
					atEdge = true;
					found = true;
				}
			}
		}
	}
	*fraction = best;
	if (pushOut && atEdge)
	{
		hit->m_normal.x = line.m_direction.x * best + line.m_start.x - hit->m_position.x;
		hit->m_normal.y = line.m_direction.y * best + line.m_start.y - hit->m_position.y;
		hit->m_normal.z = line.m_direction.z * best + line.m_start.z - hit->m_position.z;
		Normalize(hit->m_normal);
	}
	return found;
}

// FUNCTION: FLATOUT 0x004aa5e0
// name: inferred - the first triangle that a sphere touches
bool TrackCollision::TestSphere(TrackHit *hit, const Vector3 &position, float radius, const TrackTriangle *const *triangles, int count, bool pushOut) const
{
	bool found = false;
	float radiusSquared = radius * radius;
	s_vertices = m_vertices;
	for (int i = 0; i < count; i++)
	{
		const TrackTriangle *triangle = triangles[i];
		const TrackVertex *points[3];
		triangle->GetPoints(s_vertices, points);
		Vector3 edge1;
		edge1.SetDifference(points[1]->m_position, points[0]->m_position);
		Vector3 edge2;
		edge2.SetDifference(points[2]->m_position, points[0]->m_position);
		if (GetSquaredDistance(position, points[0]->m_position, edge1, edge2, &hit->m_position) <= radiusSquared)
		{
			SetCross(hit->m_unk18, edge1, edge2);
			Normalize(hit->m_unk18);
			hit->m_surface = triangle->GetSurface();
			found = true;
			break;
		}
	}
	if (pushOut && found)
	{
		hit->m_normal.SetDifference(position, hit->m_position);
		Normalize(hit->m_normal);
	}
	return found;
}
