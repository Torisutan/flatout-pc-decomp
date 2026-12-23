// Collision triangles of the track and the ray that is tested against them.
// File name: inferred (0x4b26b0..0x4b45d4 share these types).
#ifndef TRACKCOLLISION_H
#define TRACKCOLLISION_H

#include "CollisionSpace.h"

// name: string - the file is "geometry/track_cdb.gen" (0x4bc7f0), boxes in whole numbers over triangles
class TrackCollision
{
public:
	TrackCollision();
	~TrackCollision();
	bool Load(const char *name);

	Vector3 m_scale;			// +0x00, from units to the whole numbers of a center, see 0x4b26d0
	Vector3 m_halfSizeScale;	// +0x0C, the same for half of a size
	Vector3 m_inverseScale;		// +0x18, back to units
	Vector3 m_unk24;			// +0x24
	int m_unk30[6];				// +0x30
	void *m_nodes;				// +0x48
	void *m_unk4C;				// +0x4C, 16 bytes each
	Vector3 *m_vertices;		// +0x50
	int m_unk54;				// +0x54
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
	Interval m_x;			// +0x4C
	Interval m_y;			// +0x54
	Interval m_z;			// +0x5C
	const TrackCollision *m_collision;	// +0x64
	void *m_nodes;			// +0x68, of m_collision
	void *m_unk6C;			// +0x6C
	int m_unk70;			// +0x70
	bool m_unk74;			// +0x74
	bool m_unk75;			// +0x75
};

#endif
