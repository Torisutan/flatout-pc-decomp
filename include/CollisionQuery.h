// Search for the triangles of the track in a box.
// File name: inferred (functions 0x4a78e0..0x4a9d60 share this object).
#ifndef COLLISIONQUERY_H
#define COLLISIONQUERY_H

#include "TrackCollision.h"

// name: inferred - a box and the list for the triangles that are found
class CollisionQuery
{
public:
	int FindTriangles(const TrackCollision *track, const TrackCollisionNode *const *nodes, const CenterBox &box, const TrackTriangle **results, int unknown,
		int categories, int maxResults);	// 0x004a78e0
	int FindTriangles(const TrackCollision *track, const TrackCollisionNode *const *nodes, const CenterBox &box, const Matrix &matrix,
		const TrackTriangle **results, int unknown, int categories, int maxResults);	// 0x004a7da0

	static const unsigned char *s_vertices;	// 0x006bd934, of m_track
	static const TrackTriangle *s_triangles;	// 0x006bd938, of m_track
	static int s_categories;				// 0x006bd940, name: inferred - only nodes and triangles with one of these bits
	static int s_unk6BD944;					// 0x006bd944
	static Vector3 s_low;					// 0x006c3f8c
	static Vector3 s_high;					// 0x006c3f98

private:
	void FindInTree(const TrackCollisionNode *root);		// 0x004a7af0
	void FindInTreeTurned(const TrackCollisionNode *root);	// 0x004a7f40
	bool OverlapsTriangle(const TrackTriangle *triangle) const;	// 0x004a80c0
	bool OverlapsNode(const TrackCollisionNode *node) const;	// 0x004a8400
	void SetBox(const CenterBox &box, const Matrix &matrix);	// 0x004a9d60

	// name: inferred - expanded in 0x4a78e0 and 0x4a9d60
	static void SetLimits(const CenterBox &box)
	{
		s_low.x = box.m_center.x - box.m_halfSize.x;
		s_low.y = box.m_center.y - box.m_halfSize.y;
		s_low.z = box.m_center.z - box.m_halfSize.z;
		s_high.x = box.m_halfSize.x + box.m_center.x;
		s_high.y = box.m_halfSize.y + box.m_center.y;
		s_high.z = box.m_halfSize.z + box.m_center.z;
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
	int m_unk130;				// +0x130
	const TrackTriangle **m_results;	// +0x134, place for the next one
	int m_numFree;				// +0x138, places that are left
};

extern const unsigned char g_extremeVertices[32];	// 0x0068bdf4, see src/CollisionQuery.cpp

// name: inferred - looks at the sign bits only, expanded in 0x4a7af0 and 0x4a80c0
inline bool IsOneNegative(const float &a, const float &b)
{
	return (*(const int *)&a | *(const int *)&b) < 0;
}

#endif
