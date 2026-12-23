// Pieces of the race track.
// File name: inferred (0x409c20 and 0x409e10 work on this structure).
#ifndef TRACK_H
#define TRACK_H

#include "VectorMath.h"

// name: inferred - results of 0x409c20
enum
{
	SECTION_BESIDE = 0,
	SECTION_INSIDE = 1,
	SECTION_AHEAD = 2,
	SECTION_BEHIND = 3
};

// name: inferred - piece of the track in a list that is linked both ways, 0x4092d0 looks ahead through the pointer at +0x00
struct TrackSection
{
	int Locate(const Vector3 &point) const;			// 0x00409c20
	Vector3 GetPoint(float t, float side) const;	// 0x00409e10

	TrackSection *m_next;		// +0x00
	TrackSection *m_previous;	// +0x04
	Vector3 m_unk8;			// +0x08, normal of the left border, see 0x409750
	Vector3 m_unk14;		// +0x14, normal of the right border
	char m_pad20[0xC];		// +0x20
	Vector3 m_left;			// +0x2C
	Vector3 m_right;		// +0x38
	Vector3 m_unk44;		// +0x44
	char m_pad50[0x24];		// +0x50
	float m_length;			// +0x74, 0x402bc0 subtracts it from the distance
	int m_unk78;			// +0x78
	float m_distance;		// +0x7C, from the start of the track
	float m_unk80;			// +0x80, limit of the speed in km/h when it is above 1
	float m_unk84;			// +0x84, radius of the curve, see 0x4092d0
	int m_unk88;			// +0x88
	int m_unk8C;			// +0x8C
	float m_unk90;			// +0x90
};

#endif
