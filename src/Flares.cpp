// File name: string, see Flares.h.
#include "Camera.h"
#include "Flares.h"
#include "RenderDevice.h"
#include "SoundMath.h"

// FUNCTION: FLATOUT 0x004c73b0
// name: inferred - destructor
Flares::~Flares()
{
	if (m_unk1A4)
	{
		m_unk1A4->Release();
		m_unk1A4 = NULL;
	}
	if (m_unk590)
	{
		m_unk590->Release();
		m_unk590 = NULL;
	}
	if (m_unk4F0.m_texture)
	{
		m_unk4F0.m_texture->Release();
		m_unk4F0.m_texture = NULL;
	}
}

// FUNCTION: FLATOUT 0x004c7940
// name: inferred - a square on the screen where the sun stands, unless it is more than ten pixels outside
void Flares::DrawSun(const CameraView *view)
{
	Matrix projection;
	view->m_volume.GetProjection(projection);
	Matrix inverse;
	inverse.SetInverseColumn(0, view->m_worldMatrix);
	inverse.SetInverseColumn(1, view->m_worldMatrix);
	inverse.SetInverseColumn(2, view->m_worldMatrix);
	inverse.SetLastColumn();
	Matrix matrix;
	matrix.SetFullProduct(inverse, projection);

	Vector3 point = *(const Vector3 *)view->m_worldMatrix.m[3] + m_direction;
	m_projected.x = point.x * matrix.m[0][0] + point.y * matrix.m[1][0] + point.z * matrix.m[2][0] + matrix.m[3][0];
	m_projected.y = point.x * matrix.m[0][1] + point.y * matrix.m[1][1] + point.z * matrix.m[2][1] + matrix.m[3][1];
	m_projected.z = point.x * matrix.m[0][2] + point.y * matrix.m[1][2] + point.z * matrix.m[2][2] + matrix.m[3][2];
	m_projected.w = point.x * matrix.m[0][3] + point.y * matrix.m[1][3] + point.z * matrix.m[2][3] + matrix.m[3][3];
	if (m_projected.z <= 0.0f)
		return;

	RenderDevice *device = g_renderDevice;
	int screenWidth = device->m_width;
	int screenHeight = device->m_height;
	int x, y, width, height;
	device->GetViewport(&x, &y, &width, &height);
	float aspectWidth, aspectHeight;
	device->GetAspectRatio(&aspectWidth, &aspectHeight);

	float scale = 1.0f / m_projected.w;
	float centerX = (m_projected.x * scale + 1.0f) * (width >> 1) + x;
	float centerY = (1.0f - m_projected.y * scale) * (height >> 1) + y;
	float size = PI / 2 / view->m_fov * width;
	float halfWidth = size * m_size * 0.5f;
	float halfHeight = aspectWidth / aspectHeight / screenWidth * screenHeight * size * m_size * 0.5f;
	float left = centerX - halfWidth;
	float right = centerX + halfWidth;
	float top = centerY - halfHeight;
	float bottom = centerY + halfHeight;
	if (right < x - 10.0f || left > x + width + 10.0f || bottom < y - 10.0f || top > y + height + 10.0f)
		return;

	device->Unk40();
	device->SetMaterial(&m_unk0);
	Quad quad;
	quad.m_left = left;
	quad.m_top = top;
	quad.m_right = right;
	quad.m_bottom = bottom;
	quad.m_sourceLeft = 0.0f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 1.0f;
	quad.m_sourceBottom = 1.0f;
	quad.m_color.m_value = 0xFFFFFFFF;
	device->DrawQuad(quad);
	device->Flush(3);
	device->Unk44();
}
