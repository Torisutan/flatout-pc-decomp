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
		matrix(0, 0) = size / (m_right - m_left);
		matrix(0, 1) = 0.0f;
		matrix(0, 2) = 0.0f;
		matrix(0, 3) = 0.0f;
		matrix(1, 0) = 0.0f;
		matrix(1, 1) = size / (m_top - m_bottom);
		matrix(1, 2) = 0.0f;
		matrix(1, 3) = 0.0f;
		matrix(2, 0) = (m_left + m_right) / (m_left - m_right);
		matrix(2, 1) = (m_bottom + m_top) / (m_bottom - m_top);
		matrix(2, 2) = m_far / (m_far - m_near);
		matrix(2, 3) = 1.0f;
		matrix(3, 0) = 0.0f;
		matrix(3, 1) = 0.0f;
		matrix(3, 2) = m_far * m_near / (m_near - m_far);
		matrix(3, 3) = 0.0f;
	}
	else
	{
		matrix(0, 0) = 2.0f / (m_right - m_left);
		matrix(0, 1) = 0.0f;
		matrix(0, 2) = 0.0f;
		matrix(0, 3) = 0.0f;
		matrix(1, 0) = 0.0f;
		matrix(1, 1) = 2.0f / (m_top - m_bottom);
		matrix(1, 2) = 0.0f;
		matrix(1, 3) = 0.0f;
		matrix(2, 0) = 0.0f;
		matrix(2, 1) = 0.0f;
		matrix(2, 2) = 1.0f / (m_far - m_near);
		matrix(2, 3) = 0.0f;
		matrix(3, 0) = (m_left + m_right) / (m_left - m_right);
		matrix(3, 1) = (m_bottom + m_top) / (m_bottom - m_top);
		matrix(3, 2) = m_near / (m_near - m_far);
		matrix(3, 3) = 1.0f;
	}
}

// FUNCTION: FLATOUT 0x004f3170
// name: inferred - near, far, left, right, top and bottom plane from the product of the view and the projection
void Frustum::SetPlanes(const Matrix &matrix)
{
	float x2 = matrix.m[0][2];
	float y2 = matrix.m[1][2];
	float z2 = matrix.m[2][2];
	float w2 = matrix.m[3][2];
	m_planes[0].m_normal.x = x2;
	m_planes[0].m_normal.y = y2;
	m_planes[0].m_normal.z = z2;
	m_planes[0].m_distance = w2;
	float lastX = matrix.m[0][3];
	float lastY = matrix.m[1][3];
	float lastZ = matrix.m[2][3];
	float lastW = matrix.m[3][3];
	m_planes[1].m_normal.x = lastX - x2;
	m_planes[1].m_normal.y = lastY - y2;
	m_planes[1].m_normal.z = lastZ - z2;
	m_planes[1].m_distance = lastW - w2;
	float x0 = matrix.m[0][0];
	float y0 = matrix.m[1][0];
	float z0 = matrix.m[2][0];
	float w0 = matrix.m[3][0];
	m_planes[2].m_normal.x = lastX + x0;
	m_planes[2].m_normal.y = lastY + y0;
	m_planes[2].m_normal.z = lastZ + z0;
	m_planes[2].m_distance = lastW + w0;
	m_planes[3].m_normal.x = lastX - x0;
	m_planes[3].m_normal.y = lastY - y0;
	m_planes[3].m_normal.z = lastZ - z0;
	m_planes[3].m_distance = lastW - w0;
	float x1 = matrix.m[0][1];
	float y1 = matrix.m[1][1];
	float z1 = matrix.m[2][1];
	float w1 = matrix.m[3][1];
	m_planes[4].m_normal.x = lastX - x1;
	m_planes[4].m_normal.y = lastY - y1;
	m_planes[4].m_normal.z = lastZ - z1;
	m_planes[4].m_distance = lastW - w1;
	m_planes[5].m_normal.x = lastX + x1;
	m_planes[5].m_normal.y = lastY + y1;
	m_planes[5].m_normal.z = lastZ + z1;
	m_planes[5].m_distance = lastW + w1;
	for (int i = 0; i < 6; i++)
	{
		m_planes[i].Normalize();
		m_absolutePlanes[i].m_normal.x = fabsf(m_planes[i].m_normal.x);
		m_absolutePlanes[i].m_normal.y = fabsf(m_planes[i].m_normal.y);
		m_absolutePlanes[i].m_normal.z = fabsf(m_planes[i].m_normal.z);
		m_absolutePlanes[i].m_distance = fabsf(m_planes[i].m_distance);
	}
}
