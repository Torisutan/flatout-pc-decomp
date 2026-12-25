// File name: inferred, see BoxCuller.h.
#include "BoxCuller.h"
#include "ViewVolume.h"
#include <math.h>
#include "VectorTools.h"

// FUNCTION: FLATOUT 0x004f88d0
// name: inferred - the planes of what the camera sees, all pointing inside: the near and the far one, then the four sides through the camera.
// The original has inline assembly in TransformPoint and Rotate, written in C++, stays OPEN
void BoxCuller::Set(const Matrix &camera, const ViewVolume &volume)
{
	m_camera = camera;
	m_near = volume.m_near;
	m_far = volume.m_far;

	Vector3 normal(0.0f, 0.0f, 1.0f);
	Vector3 point(0.0f, 0.0f, volume.m_near);
	TransformPoint(point, m_camera, point);
	Rotate(*(Vector3 *)&m_planes[0], m_camera, normal);
	m_planes[0].w = m_planes[0].x * point.x + m_planes[0].y * point.y + m_planes[0].z * point.z;

	normal = Vector3(0.0f, 0.0f, -1.0f);
	point = Vector3(0.0f, 0.0f, volume.m_far);
	TransformPoint(point, m_camera, point);
	Rotate(*(Vector3 *)&m_planes[1], m_camera, normal);
	m_planes[1].w = m_planes[1].x * point.x + m_planes[1].y * point.y + m_planes[1].z * point.z;

	point = *(const Vector3 *)m_camera.m[3];
	normal = Vector3(volume.m_near, 0.0f, -volume.m_left);
	Normalize(normal);
	Rotate(*(Vector3 *)&m_planes[2], m_camera, normal);
	m_planes[2].w = m_planes[2].x * point.x + m_planes[2].y * point.y + m_planes[2].z * point.z;
	normal = Vector3(-volume.m_near, 0.0f, volume.m_right);
	Normalize(normal);
	Rotate(*(Vector3 *)&m_planes[3], m_camera, normal);
	m_planes[3].w = m_planes[3].x * point.x + m_planes[3].y * point.y + m_planes[3].z * point.z;
	normal = Vector3(0.0f, -volume.m_near, volume.m_top);
	Normalize(normal);
	Rotate(*(Vector3 *)&m_planes[4], m_camera, normal);
	m_planes[4].w = m_planes[4].x * point.x + m_planes[4].y * point.y + m_planes[4].z * point.z;
	normal = Vector3(0.0f, volume.m_near, -volume.m_bottom);
	Normalize(normal);
	Rotate(*(Vector3 *)&m_planes[5], m_camera, normal);
	m_planes[5].w = m_planes[5].x * point.x + m_planes[5].y * point.y + m_planes[5].z * point.z;

	for (int i = 0; i < 6; i++)
	{
		if (m_planes[i].x < 0.0f)
		{
			m_inside[0][i] = 0;
			m_signs[0][i] = -1.0f;
		}
		else
		{
			m_inside[0][i] = 3;
			m_signs[0][i] = 1.0f;
		}
		if (m_planes[i].y < 0.0f)
		{
			m_inside[1][i] = 1;
			m_signs[1][i] = -1.0f;
		}
		else
		{
			m_inside[1][i] = 4;
			m_signs[1][i] = 1.0f;
		}
		if (m_planes[i].z < 0.0f)
		{
			m_inside[2][i] = 2;
			m_signs[2][i] = -1.0f;
		}
		else
		{
			m_inside[2][i] = 5;
			m_signs[2][i] = 1.0f;
		}
	}

	float scale = 1.0f / volume.m_near;
	float right = volume.m_right * scale;
	float top = volume.m_top * scale;
	m_radius = sqrtf(right * right + top * top + 1.0f) * volume.m_far;
}

// FUNCTION: FLATOUT 0x004f9220
// name: inferred - 0 when the box is completely outside of one plane, its smallest corner is followed by its largest one
int BoxCuller::TestBox(const float *box) const
{
	for (int i = 0; i < 6; i++)
	{
		const Vector4 &plane = m_planes[i];
		Vector3 corner(box[m_inside[0][i]], box[m_inside[1][i]], box[m_inside[2][i]]);
		if (plane.x * corner.x + plane.y * corner.y + plane.z * corner.z - plane.w < 0.0f)
			return 0;
	}
	return 1;
}
