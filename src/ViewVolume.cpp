// Volume that a camera sees.
// File name: inferred, see ViewVolume.h.
#include "DynamicObject.h"
#include "VectorMath.h"
#include "ViewVolume.h"

// FUNCTION: FLATOUT 0x004f1a00
// name: inferred - the same matrices as D3DXMatrixPerspectiveOffCenterLH and D3DXMatrixOrthoOffCenterLH
void ViewVolume::GetProjection(Matrix &matrix) const
{
	if (!m_orthographic)
	{
		float size = 2.0f * m_near;
		matrix.m[0][0] = size / (m_right - m_left);
		matrix.m[0][1] = 0.0f;
		matrix.m[0][2] = 0.0f;
		matrix.m[0][3] = 0.0f;
		matrix.m[1][0] = 0.0f;
		matrix.m[1][1] = size / (m_top - m_bottom);
		matrix.m[1][2] = 0.0f;
		matrix.m[1][3] = 0.0f;
		matrix.m[2][0] = (m_left + m_right) / (m_left - m_right);
		matrix.m[2][1] = (m_bottom + m_top) / (m_bottom - m_top);
		matrix.m[2][2] = m_far / (m_far - m_near);
		matrix.m[2][3] = 1.0f;
		matrix.m[3][0] = 0.0f;
		matrix.m[3][1] = 0.0f;
		matrix.m[3][2] = m_far * m_near / (m_near - m_far);
		matrix.m[3][3] = 0.0f;
	}
	else
	{
		matrix.m[0][0] = 2.0f / (m_right - m_left);
		matrix.m[0][1] = 0.0f;
		matrix.m[0][2] = 0.0f;
		matrix.m[0][3] = 0.0f;
		matrix.m[1][0] = 0.0f;
		matrix.m[1][1] = 2.0f / (m_top - m_bottom);
		matrix.m[1][2] = 0.0f;
		matrix.m[1][3] = 0.0f;
		matrix.m[2][0] = 0.0f;
		matrix.m[2][1] = 0.0f;
		matrix.m[2][2] = 1.0f / (m_far - m_near);
		matrix.m[2][3] = 0.0f;
		matrix.m[3][0] = (m_left + m_right) / (m_left - m_right);
		matrix.m[3][1] = (m_bottom + m_top) / (m_bottom - m_top);
		matrix.m[3][2] = m_near / (m_near - m_far);
		matrix.m[3][3] = 1.0f;
	}
}

// FUNCTION: FLATOUT 0x004f3170
// name: inferred - near, far, left, right, top and bottom plane from the product of the view and the projection
void Frustum::SetPlanes(const Matrix &matrix)
{
	float lastX = matrix.m[0][3];
	float lastY = matrix.m[1][3];
	float lastZ = matrix.m[2][3];
	float lastW = matrix.m[3][3];
	float x = matrix.m[0][2];
	float y = matrix.m[1][2];
	float z = matrix.m[2][2];
	float w = matrix.m[3][2];
	m_planes[0].m_normal.x = x;
	m_planes[0].m_normal.y = y;
	m_planes[0].m_normal.z = z;
	m_planes[0].m_distance = w;
	m_planes[1].m_normal.x = lastX - x;
	m_planes[1].m_normal.y = lastY - y;
	m_planes[1].m_normal.z = lastZ - z;
	m_planes[1].m_distance = lastW - w;
	x = matrix.m[0][0];
	y = matrix.m[1][0];
	z = matrix.m[2][0];
	w = matrix.m[3][0];
	m_planes[2].m_normal.x = lastX + x;
	m_planes[2].m_normal.y = lastY + y;
	m_planes[2].m_normal.z = lastZ + z;
	m_planes[2].m_distance = lastW + w;
	m_planes[3].m_normal.x = lastX - x;
	m_planes[3].m_normal.y = lastY - y;
	m_planes[3].m_normal.z = lastZ - z;
	m_planes[3].m_distance = lastW - w;
	x = matrix.m[0][1];
	y = matrix.m[1][1];
	z = matrix.m[2][1];
	w = matrix.m[3][1];
	m_planes[4].m_normal.x = lastX - x;
	m_planes[4].m_normal.y = lastY - y;
	m_planes[4].m_normal.z = lastZ - z;
	m_planes[4].m_distance = lastW - w;
	m_planes[5].m_normal.x = lastX + x;
	m_planes[5].m_normal.y = lastY + y;
	m_planes[5].m_normal.z = lastZ + z;
	m_planes[5].m_distance = lastW + w;
	for (int i = 0; i < 6; i++)
	{
		float scale = 1.0f / m_planes[i].m_normal.Length();
		m_planes[i].m_normal.x *= scale;
		m_planes[i].m_normal.y *= scale;
		m_planes[i].m_normal.z *= scale;
		m_planes[i].m_distance *= scale;
		m_absolutePlanes[i].m_normal.x = fabsf(m_planes[i].m_normal.x);
		m_absolutePlanes[i].m_normal.y = fabsf(m_planes[i].m_normal.y);
		m_absolutePlanes[i].m_normal.z = fabsf(m_planes[i].m_normal.z);
		m_absolutePlanes[i].m_distance = fabsf(m_planes[i].m_distance);
	}
}
