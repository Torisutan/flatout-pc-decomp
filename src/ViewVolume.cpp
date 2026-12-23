// Volume that a camera sees.
// File name: inferred, see ViewVolume.h.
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
