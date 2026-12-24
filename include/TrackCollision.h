// Collision triangles of the track and the ray that is tested against them.
// File name: inferred (0x4b26b0..0x4b45d4 share these types).
#ifndef TRACKCOLLISION_H
#define TRACKCOLLISION_H

#include "CollisionSpace.h"
#include "Segment.h"

// name: inferred - a CenterBox axis in the whole numbers of TrackCollision::m_scale
struct PackedInterval
{
	short m_center;				// +0x0
	unsigned short m_halfSize;	// +0x2
};

// name: inferred - box over two smaller ones or over some triangles
struct TrackCollisionNode
{
	enum
	{
		LEAF = 0x10		// name: inferred - bit of m_flags, 0x4a7af0 looks at triangles then
	};

	// name: inferred - expanded in 0x4a7af0, 0x4a7f40 and 0x4ae0d0, the sign bit is set when the boxes overlap
	int Test(const FixedBox &box) const
	{
		int x = abs(box.m_x.m_center - m_x.m_center) - m_x.m_halfSize - box.m_x.m_halfSize;
		int y = abs(box.m_y.m_center - m_y.m_center) - m_y.m_halfSize - box.m_y.m_halfSize;
		int z = abs(box.m_z.m_center - m_z.m_center) - m_z.m_halfSize - box.m_z.m_halfSize;
		return x & y & z;
	}
	const TrackCollisionNode *GetChildren() const { return this + (m_flags >> 12); }

	unsigned int m_flags;	// +0x0, categories, LEAF, for a leaf the number of triangles - 1 from bit 5 on, from bit 12 on the first one
	PackedInterval m_x;		// +0x4
	PackedInterval m_y;		// +0x8
	PackedInterval m_z;		// +0xC
};

// name: inferred - corner of triangles
struct TrackVertex
{
	Vector3 m_position;		// +0x0
	unsigned short m_u;		// +0xC, name: inferred - place in the shadow map, 65535 is 1, see 0x4c0900
	unsigned short m_v;		// +0xE
};

// name: inferred - corner of the triangles without flag 0x10
struct TrackFloatVertex
{
	Vector3 m_position;		// +0x0
	float m_u;				// +0xC
	float m_v;				// +0x10
};

// name: inferred - triangle with indices of 24 bits, they count in units of 4 bytes from TrackCollision::m_vertices on
#pragma pack(push, 1)
struct TrackTriangle
{
	unsigned int GetIndex0() const { return (m_indices[0] & 0xFFFF) << 8 | m_index0; }
	unsigned int GetIndex1() const { return (m_indices[1] & 0xFF) << 16 | m_indices[0] >> 16; }
	unsigned int GetIndex2() const { return m_indices[1] >> 8; }
	unsigned char GetSurface() const { return m_extremes & 0x3F; }	// name: inferred - expanded in 0x4aa010 and 0x4aa5e0
	// name: inferred - expanded in 0x4a7af0 and 0x4a80c0
	void GetPoints(const unsigned char *vertices, const TrackVertex **points) const
	{
		unsigned int low = m_index0;
		unsigned int middle = m_indices[0];
		unsigned int high = m_indices[1];
		points[0] = (const TrackVertex *)(vertices + (((middle & 0xFFFF) << 8 | low) << 2));
		points[1] = (const TrackVertex *)(vertices + (((high & 0xFF) << 16 | middle >> 16) << 2));
		points[2] = (const TrackVertex *)(vertices + (high >> 8 << 2));
	}

	unsigned char m_flags;		// +0x0, categories
	unsigned short m_extremes;	// +0x1, name: inferred - bits 6 to 10 and 11 to 15 say which vertices are the highest and the lowest, see g_extremeVertices
	unsigned char m_index0;		// +0x3, lowest byte of the first index
	unsigned int m_indices[2];	// +0x4
};
#pragma pack(pop)

// name: inferred - what 0x4aa010 finds
struct TrackHit
{
	Vector3 m_position;		// +0x00
	Vector3 m_normal;		// +0x0C
	Vector3 m_unk18;		// +0x18
	unsigned char m_surface;	// +0x24, name: inferred - lowest six bits of TrackTriangle::m_extremes
};

struct Ray;
struct TrackTriangle;

// name: inferred - what 0x4b30c0 finds, 0x4c0900 reads it
struct RayHit
{
	const TrackTriangle *m_triangle;	// +0x00
	float m_u;				// +0x04, share of the second vertex
	float m_v;				// +0x08, share of the third vertex
	float m_distance;		// +0x0C
};

// name: string - the file is "geometry/track_cdb.gen" (0x4bc7f0), boxes in whole numbers over triangles
class TrackCollision
{
public:
	TrackCollision();
	~TrackCollision();
	bool Load(const char *name);
	// name: inferred - finds a triangle on the line, contains inline assembly
	int CastRay(Ray &ray, const Vector3 &start, int a, const Vector3 &direction, RayHit *hit, int flags, const int *b) const;	// 0x004b30c0
	bool SweepSphere(TrackHit *hit, const Segment &line, float radius, const TrackTriangle *const *triangles, int count, float *fraction, bool pushOut) const;	// 0x004aa010
	bool TestSphere(TrackHit *hit, const Vector3 &position, float radius, const TrackTriangle *const *triangles, int count, bool pushOut) const;	// 0x004aa5e0
	// name: inferred - expanded in 0x4a78e0, 0x4a7da0 and 0x4adcd0, center in the whole numbers of the track
	void GetFixedCenter(const Vector3 &center, FixedBox *result) const
	{
		result->m_x.m_center = (int)(center.x * m_scale.x);
		result->m_y.m_center = (int)(center.y * m_scale.y);
		result->m_z.m_center = (int)(center.z * m_scale.z);
	}
	// name: inferred - expanded in the same functions, the same for half of a size, rounded
	void GetFixedHalfSize(const Vector3 &halfSize, FixedBox *result) const
	{
		result->m_x.m_halfSize = (int)(halfSize.x * m_halfSizeScale.x + 0.5f);
		result->m_y.m_halfSize = (int)(halfSize.y * m_halfSizeScale.y + 0.5f);
		result->m_z.m_halfSize = (int)(halfSize.z * m_halfSizeScale.z + 0.5f);
	}

	Vector3 m_scale;			// +0x00, from units to the whole numbers of a center, see 0x4b26d0
	Vector3 m_halfSizeScale;	// +0x0C, the same for half of a size
	Vector3 m_inverseScale;		// +0x18, back to units
	Vector3 m_inverseHalfSizeScale;	// +0x24, name: inferred - back to units, 0x4a8400
	int m_unk30[6];				// +0x30
	unsigned char *m_vertices;	// +0x48, TrackVertex at every index of a triangle
	TrackCollisionNode *m_nodes;	// +0x4C
	TrackTriangle *m_triangles;	// +0x50
	int m_unk54;				// +0x54

	static const unsigned char *s_vertices;	// 0x006bd948, m_vertices of the track that is tested
};

// name: inferred - part of a line from a point in a direction, 0x4b30c0 looks for triangles on it
struct Ray
{
	Ray();
	void Update();

	Vector3 m_start;		// +0x00
	Vector3 m_end;			// +0x0C
	Vector3 m_difference;	// +0x18
	Vector3 m_direction;	// +0x24
	Vector3 m_inverse;		// +0x30, 1 / m_direction without sign
	float m_length;			// +0x3C
	float m_unk40;			// +0x40
	float m_distance;		// +0x44, 0x4b26d0 starts with the whole length
	void *m_unk48;			// +0x48
	FixedBox m_box;			// +0x4C
	const TrackCollision *m_collision;	// +0x64
	unsigned char *m_vertices;	// +0x68, of m_collision
	void *m_unk6C;			// +0x6C
	int m_unk70;			// +0x70
	bool m_unk74;			// +0x74
	bool m_unk75;			// +0x75
};

#endif
