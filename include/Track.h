// Pieces of the race track.
// File name: inferred (0x409c20 and 0x409e10 work on this structure).
#ifndef TRACK_H
#define TRACK_H

#include <stddef.h>
#include "VectorMath.h"

// name: inferred - results of 0x409c20
enum
{
	SECTION_BESIDE = 0,
	SECTION_INSIDE = 1,
	SECTION_AHEAD = 2,
	SECTION_BEHIND = 3
};

// name: inferred - cubic curve through b (t = 0) and c (t = 1), expanded in 0x4042c0, 0x4047c0, 0x404c30 and 0x404f30
inline float Interpolate(float a, float b, float c, float d, const float &t, const float &t2, const float &t3)
{
	float before = -0.5f * a;
	float after = 0.5f * d;
	return (1.5f * b + before - 1.5f * c + after) * t3 + (a - 2.5f * b + 2.0f * c - after) * t2 + (0.5f * c + before) * t + b;
}

// name: inferred - a place on such a curve with its powers. Four functions keep the square and the cube at the same place, in the last 16 bytes of the stack
// frame, and never touch the last four: 0x409d00, 0x409e10, 0x404c30 and 0x484230 (Spline). The place of m_time is empty too, t is read from elsewhere; only
// in 0x404c30 a later Vector3 lies over it. Not Vector4: that is aligned to 16 bytes, the frames here are not. What the fourth float is stays open.
struct CurveTime
{
	float m_time;		// +0x0
	float m_square;		// +0x4
	float m_cube;		// +0x8
	float m_unkC;		// +0xC, never read
};

// name: inferred - piece of the track in a list that is linked both ways, 0x4092d0 looks ahead through the pointer at +0x00
struct TrackSection
{
	// name: inferred - inlined in 0x401000
	TrackSection()
	{
		m_distance = 0.0f;
		m_next = NULL;
		m_previous = NULL;
		m_canReset = 1;
		m_unk80 = 0.0f;
		m_unk98 = 0;
	}

	float GetPart(const Vector3 &point) const;		// 0x00409bd0
	int Locate(const Vector3 &point) const;			// 0x00409c20
	Vector3 GetPoint(float t, float side) const;	// 0x00409e10
	Vector3 GetLinePoint(float t) const;			// 0x00409d00
	float GetCurveRadius(int *direction, float distance) const;	// 0x00409fa0
	void UpdateRadius();							// 0x0040a220

	// name: inferred - the section that lies the distance ahead and how far into it, inlined in 0x404c30
	const TrackSection *GetSectionAhead(float distance, float *width, float *t) const
	{
		const TrackSection *section = this;
		float smallest = section->m_unk78;
		while (distance > section->m_length)
		{
			distance -= section->m_length;
			if (smallest > section->m_unk78)
				smallest = section->m_unk78;
			section = section->m_next;
		}
		*width = smallest;
		*t = distance / section->m_length;
		return section;
	}

	TrackSection *m_next;		// +0x00
	TrackSection *m_previous;	// +0x04
	Vector3 m_unk8;			// +0x08, normal of the left border, see 0x409750
	Vector3 m_unk14;		// +0x14, normal of the right border
	Vector3 m_unk20;		// +0x20, normal of the front, see 0x409bd0
	Vector3 m_left;			// +0x2C
	Vector3 m_right;		// +0x38
	Vector3 m_unk44;		// +0x44, point of the line that 0x409d00 follows
	Vector3 m_unk50;		// +0x50, direction from m_unk44 to that of the next section
	Vector3 m_unk5C;		// +0x5C, at right angles to it
	float m_unk68;			// +0x68, smallest side a driver should use
	float m_unk6C;			// +0x6C, the best side
	float m_unk70;			// +0x70, largest side a driver should use
	float m_length;			// +0x74, 0x402bc0 subtracts it from the distance
	float m_unk78;			// +0x78, width
	float m_distance;		// +0x7C, from the start of the track
	float m_unk80;		// +0x80, name: string - "SpeedLimit" of "data/sectors.ai", km/h, a limit when it is above 1
	float m_unk84;			// +0x84, radius of the curve, see 0x4092d0
	int m_unk88;			// +0x88
	int m_unk8C;			// +0x8C
	float m_unk90;			// +0x90
	int m_canReset;			// +0x94, name: string - "CanReset" of "data/sectors.ai"
	int m_unk98;			// +0x98
};

float GetGroundHeight(const Vector3 &position);	// 0x00402d80

#endif
