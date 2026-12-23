// Volume that a camera sees.
// File name: inferred (0x4f1a00 makes the projection matrix from it).
#ifndef VIEWVOLUME_H
#define VIEWVOLUME_H

#include <math.h>

struct Matrix;

// name: inferred - part of CameraView
class ViewVolume
{
public:
	ViewVolume() : m_orthographic(0) {}	// expanded in 0x4f2f70

	void GetProjection(Matrix &matrix) const;	// 0x004f1a00
	// name: inferred - expanded in 0x465320, 0x466430 and 0x47e080. The ratio is height by width
	void SetPerspective(float fov, float ratio, float nearDistance, float farDistance)
	{
		m_orthographic = 0;
		m_right = (float)tan(fov * 0.5f) * nearDistance;
		m_left = -m_right;
		m_top = ratio * m_right;
		m_bottom = ratio * m_left;
		m_near = nearDistance;
		m_far = farDistance;
	}

	float m_left;			// +0x00, the edges at the near plane
	float m_right;			// +0x04
	float m_bottom;			// +0x08
	float m_top;			// +0x0C
	float m_near;			// +0x10
	float m_far;			// +0x14
	int m_orthographic;		// +0x18
};

#endif
