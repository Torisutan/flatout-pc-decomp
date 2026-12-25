// Search for the triangles of the track in a box.
// File name: inferred (functions 0x4a78e0..0x4a9d60 share this object).
#ifndef COLLISIONQUERY_H
#define COLLISIONQUERY_H

#include "TrackCollision.h"

struct ContactPoint;
struct SurfaceProperties;
class RigidBody;

// name: inferred - expanded in 0x4a9d60, the part that turns without signs
inline void GetAbsolute(const Matrix &matrix, Matrix *result)
{
	result->m[0][0] = fabsf(matrix.m[0][0]);
	result->m[0][1] = fabsf(matrix.m[0][1]);
	result->m[0][2] = fabsf(matrix.m[0][2]);
	result->m[1][0] = fabsf(matrix.m[1][0]);
	result->m[1][1] = fabsf(matrix.m[1][1]);
	result->m[1][2] = fabsf(matrix.m[1][2]);
	result->m[2][0] = fabsf(matrix.m[2][0]);
	result->m[2][1] = fabsf(matrix.m[2][1]);
	result->m[2][2] = fabsf(matrix.m[2][2]);
}

// name: inferred - a box and the list for the triangles that are found
class CollisionQuery
{
public:
	int FindTriangles(const TrackCollision *track, const TrackCollisionNode *const *nodes, const CenterBox &box, const TrackTriangle **results, const SurfaceProperties *surfaces,
		int categories, int maxResults);	// 0x004a78e0
	int FindTriangles(const TrackCollision *track, const TrackCollisionNode *const *nodes, const CenterBox &box, const Matrix &matrix,
		const TrackTriangle **results, const SurfaceProperties *surfaces, int categories, int maxResults);	// 0x004a7da0

	int FindContacts(const TrackCollision *track, const TrackCollisionNode *const *nodes, const RigidBody *body, ContactPoint *contacts,
		const SurfaceProperties *surfaces, int categories, int maxContacts);	// 0x004a9a50

	static const unsigned char *s_vertices;	// 0x006bd934, of m_track
	static const TrackTriangle *s_triangles;	// 0x006bd938, of m_track
	static const RigidBody *s_body;				// 0x006bd93c, the one that FindContacts looks at
	static int s_categories;				// 0x006bd940, name: inferred - only nodes and triangles with one of these bits
	static const SurfaceProperties *s_surfaces;					// 0x006bd944
	static Vector3 s_low;					// 0x006c3f8c
	static Vector3 s_high;					// 0x006c3f98

private:
	void FindInTree(const TrackCollisionNode *root);		// 0x004a7af0
	void FindInTreeTurned(const TrackCollisionNode *root);	// 0x004a7f40
	bool OverlapsTriangle(const TrackTriangle *triangle) const;	// 0x004a80c0
	bool OverlapsNode(const TrackCollisionNode *node) const;	// 0x004a8400
	// name: inferred - adds the contacts of the body with one triangle and returns their number, contains inline assembly
	int CollideTriangle(const TrackTriangle *triangle);	// 0x004a87d0
	void SetBox(const CenterBox &box, const Matrix &matrix);	// 0x004a9d60

	// name: inferred - expanded in 0x4a78e0 and 0x4a9d60
	static void SetLimits(const Vector3 &center, const Vector3 &halfSize)
	{
		s_low.x = center.x - halfSize.x;
		s_low.y = center.y - halfSize.y;
		s_low.z = center.z - halfSize.z;
		s_high.x = halfSize.x + center.x;
		s_high.y = halfSize.y + center.y;
		s_high.z = halfSize.z + center.z;
	}

public:
	Matrix m_inverse;			// +0x000, of m_matrix
	Matrix m_matrix;			// +0x040, place of the box, its position is the center
	Matrix m_absolute;			// +0x080, name: inferred - m_matrix without signs, only the part that turns
	Vector3 m_edgeSizes[3];		// +0x0C0, name: inferred - extent of the box along the cross products of its axes with those of the track
	CenterBox m_box;			// +0x0E4
	CenterBox m_bounds;			// +0x0FC, name: inferred - box along the axes around the turned one
	FixedBox m_fixedBox;		// +0x114, in the whole numbers of the track
	const TrackCollision *m_track;	// +0x12C
	ContactPoint *m_contacts;	// +0x130, place for the next one
	const TrackTriangle **m_results;	// +0x134, place for the next one
	int m_numFree;				// +0x138, places that are left
};

extern const unsigned char g_extremeVertices[32];	// 0x0068bdf4, see src/CollisionQuery.cpp

// name: inferred - limits of the box around a sphere, the next one makes them larger for a second sphere; both and the last one expanded in 0x41a040 and twice in 0x41ab90
inline void SetSphere(Vector3 &low, Vector3 &high, const Vector3 &center, float radius)
{
	low.x = center.x - radius;
	low.y = center.y - radius;
	low.z = center.z - radius;
	high.x = center.x + radius;
	high.y = center.y + radius;
	high.z = center.z + radius;
}

// name: inferred
// evidence: 0x0041a040 and 0x0041ab90 expand it, above the limit of the compiler, there is no copy of its own that is called. Only likely: a plain form that matches replaces it
__forceinline void AddSphere(Vector3 &low, Vector3 &high, const Vector3 &center, float radius)
{
	if (center.x + radius > high.x)
		high.x = center.x + radius;
	else if (center.x - radius < low.x)
		low.x = center.x - radius;
	if (center.y + radius > high.y)
		high.y = center.y + radius;
	else if (center.y - radius < low.y)
		low.y = center.y - radius;
	if (center.z + radius > high.z)
		high.z = center.z + radius;
	else if (center.z - radius < low.z)
		low.z = center.z - radius;
}

// name: inferred - box between two corners
inline void SetLimits(CenterBox &box, const Vector3 &low, const Vector3 &high)
{
	box.m_halfSize.x = high.x - low.x;
	box.m_halfSize.y = high.y - low.y;
	box.m_halfSize.z = high.z - low.z;
	box.m_halfSize *= 0.5f;
	box.m_center.x = low.x + high.x;
	box.m_center.y = low.y + high.y;
	box.m_center.z = low.z + high.z;
	box.m_center *= 0.5f;
}

// name: inferred - sides of a box around the origin that a point lies outside of, one bit each, expanded five times in 0x4a87d0
inline unsigned int GetSides(const Vector4 &point, const float *high, const float *low)
{
	unsigned int sides = 0;
	if (point.x > high[0])
		sides = 1;
	else if (point.x < low[0])
		sides = 8;
	if (point.y > high[1])
		sides |= 2;
	else if (point.y < low[1])
		sides |= 0x10;
	if (point.z > high[2])
		sides |= 4;
	else if (point.z < low[2])
		sides |= 0x20;
	return sides;
}

// name: inferred - cuts a polygon off at one side of the box, returns the new number of corners, expanded twice in 0x4a87d0
inline int CutPolygon(const Vector4 *polygon, const unsigned int *polygonSides, int count, Vector4 *newPolygon, unsigned int *newSides, unsigned int *allSides,
	int axis, float limit, unsigned int side, const float *high, const float *low)
{
	int newCount = 0;
	unsigned int sides = 0;
	for (int i = 0; i < count; i++)
	{
		int next = i + 1;
		if (next == count)
			next = 0;
		const Vector4 &a = polygon[i];
		const Vector4 &b = polygon[next];
		unsigned int isOutside = polygonSides[i] & side;
		if (isOutside != (polygonSides[next] & side))
		{
			float share = (limit - (&a.x)[axis]) / ((&b.x)[axis] - (&a.x)[axis]);
			Vector4 &cut = newPolygon[newCount];
			cut.x = (b.x - a.x) * share + a.x;
			cut.y = (b.y - a.y) * share + a.y;
			cut.z = (b.z - a.z) * share + a.z;
			newSides[newCount] = GetSides(cut, high, low) | 0x40;
			sides |= newSides[newCount];
			newCount++;
			if (!isOutside)
				continue;
		}
		else if (isOutside)
			continue;
		newPolygon[newCount] = b;
		newSides[newCount] = polygonSides[next];
		sides |= newSides[newCount];
		newCount++;
	}
	*allSides = sides;
	return newCount;
}

// name: inferred - looks at the sign bits only, expanded in 0x4a7af0 and 0x4a80c0
inline bool IsOneNegative(const float &a, const float &b)
{
	return (*(const int *)&a | *(const int *)&b) < 0;
}

#endif
