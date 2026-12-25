// Test of boxes against what a camera sees.
// File name: inferred (0x4f88d0..0x4f9275 lie apart from the planes of 0x4f3170 and only serve the skid marks).
#ifndef BOXCULLER_H
#define BOXCULLER_H

#include "VectorMath.h"

class ViewVolume;

// name: inferred - what a camera sees as six planes, with the corner of a box that lies farthest inside of each plane; only the skid marks
// are tested with it
struct BoxCuller
{
	void Set(const Matrix &camera, const ViewVolume &volume);	// 0x004f88d0
	int TestBox(const float *box) const;	// 0x004f9220

	Vector4 m_planes[6];	// +0x000, the last float is the distance
	Matrix m_camera;		// +0x060
	float m_radius;			// +0x0A0, from the camera to a far corner
	float m_near;			// +0x0A4
	float m_far;			// +0x0A8
	int m_inside[3][6];		// +0x0AC, for x, y and z: which float of the box, the smallest corner comes first
	float m_signs[3][6];	// +0x0F4, name: inferred - 0x4f88d0 stores -1 for a negative part of the normal, else 1
};

#endif
