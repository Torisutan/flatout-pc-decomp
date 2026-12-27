// File name: string, see Flares.h.
#include "Camera.h"
#include "Color.h"
#include "DynamicObject.h"
#include "Flares.h"
#include "FloatToInt.h"
#include "Light.h"
#include "LineBatch.h"
#include "LuaTable.h"
#include "RenderDevice.h"
#include "SceneRenderer.h"
#include "SoundMath.h"
#include "Texture.h"
#include "TrackNodes.h"
#include "TrackObject.h"
#include "Tree.h"
#include "VectorTools.h"

Material g_unk6C3FC0[4];
Material g_unk6C4240[2];

// FUNCTION: FLATOUT 0x004c6a00
// name: inferred - constructor, reads the script of the flares and prepares the small pictures that show how much of the sun is visible
Flares::Flares(const char *name)
{
	RenderDevice *device = g_renderDevice;
	m_direction.Clear();
	LuaState lua("unnamed");
	lua.RunFile(name, 0);
	TextureManager *textures = GetTextureManager();
	TextureManager::SetDirectory("data/global/flares/");
	g_sharedTextureDirectory[0] = '\0';

	g_unk6C3FC0[0].m_shader = device->GetShader(38);
	g_unk6C3FC0[1].m_shader = device->GetShader(34);
	g_unk6C3FC0[2].m_shader = device->GetShader(36);
	g_unk6C3FC0[3].m_shader = device->GetShader(37);
	g_unk6C3FC0[0].m_flags = 2;
	g_unk6C3FC0[1].m_flags = 2;
	g_unk6C3FC0[2].m_flags = 2;
	g_unk6C3FC0[3].m_flags = 2;
	g_unk6C4240[0].m_shader = device->GetShader(39);
	g_unk6C4240[1].m_shader = device->GetShader(35);
	g_unk6C4240[0].m_flags = 0x42;
	g_unk6C4240[1].m_flags = 0x42;
	g_unk6C4240[0].m_unk18 = 128;
	g_unk6C4240[1].m_unk18 = 128;

	m_unk0.m_texture = textures->Load(lua.GetString("GlowMap"), 1, 0);
	m_unk0.m_unk18 = 1;
	m_unk0.m_flags = 0x42;
	m_unk0.m_shader = g_renderDevice->GetShader(15);
	m_unk0.m_unk14 = 2;
	m_unkB0.m_texture = textures->Load(lua.GetString("FlareMap"), 1, 0);
	m_unkB0.m_unk18 = 1;
	m_unkB0.m_flags = 0x42;
	m_unkB0.m_shader = g_renderDevice->GetShader(23);
	m_unkB0.m_unk14 = 3;
	m_size = DegreesToRadians(lua.GetFloat("GlowSize"));

	LuaValue flares = lua["Flares"];
	int count = flares.GetCount();
	for (int i = 0; i < count; i++)
	{
		LuaValue entry = flares[i + 1];
		Flare flare;
		Vector2 topLeft;
		Vector2 bottomRight;
		topLeft = entry["UVTopLeft"].ToVector2();
		bottomRight = entry["UVBottomRight"].ToVector2();
		flare.m_left = topLeft.x;
		flare.m_right = bottomRight.x;
		flare.m_top = topLeft.y;
		flare.m_bottom = bottomRight.y;
		flare.m_size = DegreesToRadians(entry.GetFloat("Size"));
		flare.m_sharpness = entry.GetFloat("Sharpness");
		flare.m_location = entry.GetFloat("Location");
		flare.m_angleScale = entry.GetFloat("AngleScale");
		flare.m_angleRotation = entry.GetFloat("AngleRotation");
		m_flares.Add(flare);
	}

	int format = device->FindTextureFormat(6, 2, 1, 10);
	m_unk4F0.m_texture = device->CreateTargetTexture(NULL, SUN_TEXTURE_SIZE, SUN_TEXTURE_SIZE, 1, format);
	if (!m_unk4F0.m_texture)
		m_unk4F0.m_texture = device->CreateTargetTexture(NULL, SUN_TEXTURE_SIZE, SUN_TEXTURE_SIZE, 1, 1);
	m_unk590 = device->CreateTargetTexture(NULL, SUN_TEXTURE_SIZE, SUN_TEXTURE_SIZE, 1, format);
	if (!m_unk590)
		m_unk590 = device->CreateTargetTexture(NULL, SUN_TEXTURE_SIZE, SUN_TEXTURE_SIZE, 1, 1);
	m_unk4F0.m_flags = 2;
	m_unk4F0.m_unk18 = 0;
	m_unk4F0.m_unk14 = 2;
	m_unk4F0.m_shader = device->GetShader(24);
	m_unkB0.m_unk4 = (int)m_unk590;

	m_view.m_nearClipping = 0.1f;
	m_view.m_farClipping = 300.0f;
	m_view.m_fov = DegreesToRadians(1.5f);
	m_view.m_matrix.Reset();
	m_view.m_worldMatrix.SetIdentity();
	m_view.m_volume.SetPerspective(m_view.m_fov, 1.0f, m_view.m_nearClipping, m_view.m_farClipping);

	m_unk180.m_unk8 = 0;
	m_unk180.m_format = 0;
	m_unk180.m_vertexSize = sizeof(ScreenVertex);
	m_unk180.m_numVertices = SUN_TEXTURE_SIZE * SUN_TEXTURE_SIZE * 4;
	m_unk180.m_primitiveType = D3DPT_TRIANGLELIST;
	m_unk180.m_numPrimitives = SUN_TEXTURE_SIZE * SUN_TEXTURE_SIZE * 2;
	m_unk180.m_numIndices = SUN_TEXTURE_SIZE * SUN_TEXTURE_SIZE * 6;
	m_unk180.m_vertexBuffer = device->CreateVertexBuffer(0, sizeof(ScreenVertex), SUN_TEXTURE_SIZE * SUN_TEXTURE_SIZE * 4, D3DUSAGE_WRITEONLY, D3DPOOL_MANAGED);
	if (m_unk180.m_vertexBuffer)
	{
		ScreenVertex *vertices = (ScreenVertex *)m_unk180.m_vertexBuffer->Lock(0, 0, 0);
		if (vertices)
		{
			float size = (float)SUN_TEXTURE_SIZE;
			float v = 0.5f / SUN_TEXTURE_SIZE;
			for (int y = 0; y < SUN_TEXTURE_SIZE; y++)
			{
				float u = 0.5f / SUN_TEXTURE_SIZE;
				for (int x = 0; x < SUN_TEXTURE_SIZE; x++)
				{
					vertices[0].m_x = 0.0f;
					vertices[0].m_y = 0.0f;
					vertices[0].m_z = 0.0f;
					vertices[0].m_w = 1.0f;
					vertices[0].m_u = u;
					vertices[0].m_v = v;
					vertices[1].m_x = size;
					vertices[1].m_y = 0.0f;
					vertices[1].m_z = 0.0f;
					vertices[1].m_w = 1.0f;
					vertices[1].m_u = u;
					vertices[1].m_v = v;
					vertices[2].m_x = size;
					vertices[2].m_y = size;
					vertices[2].m_z = 0.0f;
					vertices[2].m_w = 1.0f;
					vertices[2].m_u = u;
					vertices[2].m_v = v;
					vertices[3].m_x = 0.0f;
					vertices[3].m_y = size;
					vertices[3].m_z = 0.0f;
					vertices[3].m_w = 1.0f;
					vertices[3].m_u = u;
					vertices[3].m_v = v;
					vertices += 4;
					u += 1.0f / SUN_TEXTURE_SIZE;
				}
				v += 1.0f / SUN_TEXTURE_SIZE;
			}
			m_unk180.m_vertexBuffer->Unlock();
		}
	}
	m_unk594 = 0;
}

// FUNCTION: FLATOUT 0x004c73b0
// name: inferred - destructor
Flares::~Flares()
{
	if (m_unk180.m_vertexBuffer)
	{
		m_unk180.m_vertexBuffer->Release();
		m_unk180.m_vertexBuffer = NULL;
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

// FUNCTION: FLATOUT 0x004c7500
// name: inferred - purpose only, the name is unknown: draws the scene as shapes into a small texture, seen from the camera to the sun, and that texture point by point into another
// one: how much of the sun is hidden.
void Flares::Unk4c7500(const CameraView *view, DrawLists *lists, VisibleList *visible)
{
	m_unk594 = 0;
	if (!m_unk4F0.m_texture || !m_unk590)
		return;
	if (m_direction.Dot(*(const Vector3 *)view->m_worldMatrix.m[2]) < -0.001f)
		return;
	m_unk594 = 1;

	Matrix &matrix = m_view.m_matrix;
	Vector3 &side = *(Vector3 *)matrix.m[0];
	Vector3 &up = *(Vector3 *)matrix.m[1];
	Vector3 &forward = *(Vector3 *)matrix.m[2];
	forward = m_direction;
	Vector3 vertical(0.0f, 1.0f, 0.0f);
	forward *= 1.0f / GetLength(forward);
	SetCross(side, vertical, forward);
	side *= 1.0f / GetLength(side);
	SetCross(up, forward, side);
	*(Vector3 *)matrix.m[3] = *(const Vector3 *)view->m_worldMatrix.m[3];
	m_view.m_worldMatrix = matrix;

	Scene *scene = g_scene;
	visible->Clear();
	scene->m_nodes.FindAllVisible(&m_view, (VisibleSector **)&visible->m_end, 128.0f);
	RenderDevice *device = g_renderDevice;
	if (visible->m_end == visible->m_begin)
	{
		device->SetRenderTarget(m_unk590, NULL, 0, 0, 0);
		device->Clear(Color(0xFFFFFFFF), 1.0f, CLEAR_COLOR);
		return;
	}
	device->SetRenderTarget(m_unk4F0.m_texture, NULL, 0, 0, 0);
	device->Clear(Color(0xFFFFFFFF), 1.0f, CLEAR_COLOR);
	device->ResetWorldMatrix();
	device->SetCameraMatrix(m_view.m_worldMatrix);
	device->SetProjection(m_view.m_volume);
	lists->Clear();
	for (VisibleSector *next = (VisibleSector *)visible->m_begin; next != (VisibleSector *)visible->m_end; next++)
	{
		SceneNode *node = next->m_node;
		switch (node->m_unk4)
		{
		case 6:
			((const TrackModel *)node)->DrawFar(lists->m_lists);
			break;
		case 11:
			node->Draw(&m_view, next->m_planes, lists->m_lists);
			break;
		case 12:
			((const Tree *)(DrawnObject *)node)->DrawFar(&m_view, lists->m_lists);
			break;
		}
	}
	lists->DrawWithMaterials(0, g_unk6C3FC0);
	lists->DrawWithMaterials(1, g_unk6C3FC0);
	lists->DrawWithMaterials(3, g_unk6C3FC0);
	lists->DrawWithTextures(6, g_unk6C4240);
	lists->DrawWithTextures(19, g_unk6C4240);
	TrackObjects *objects = scene->m_objects;
	lists->DrawFarTreeShapes(16, objects->m_farTreeMaterials[1]);
	lists->DrawFarTreeShapes(15, objects->m_farTreeMaterials[0]);

	device->SetRenderTarget(m_unk590, NULL, 0, 0, 0);
	device->Clear(Color(0), 1.0f, CLEAR_COLOR);
	device->ResetWorldMatrix();
	device->SetCameraMatrix(m_view.m_worldMatrix);
	device->SetProjection(m_view.m_volume);
	m_unk180.m_material = &m_unk4F0;
	device->BeginMaterial(&m_unk4F0);
	device->BeginPass(0);
	m_unk180.m_indexBuffer = device->GetQuadIndices();
	device->Draw(&m_unk180, 0);
	device->EndMaterial();
}

// FUNCTION: FLATOUT 0x004c7940
// name: inferred - a square on the screen where the sun stands, unless it is more than ten pixels outside
void Flares::DrawSun(const CameraView *view)
{
	Matrix projection;
	view->m_volume.GetProjection(projection);
	Matrix inverse;
	const Matrix &camera = view->m_worldMatrix;
	inverse.SetInverseColumn(0, camera);
	inverse.SetInverseColumn(1, camera);
	inverse.SetInverseColumn(2, camera);
	inverse.SetLastColumn();
	Matrix matrix;
	matrix.SetFullProduct(inverse, projection);

	Vector3 point = m_direction + *(const Vector3 *)view->m_worldMatrix.m[3];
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
	float middleX = (float)(width >> 1);
	float middleY = (float)(height >> 1);
	float centerX = (m_projected.x * scale + 1.0f) * middleX + (float)x;
	float centerY = (1.0f - m_projected.y * scale) * middleY + (float)y;
	float pixelsPerRadian = PI / 2 / view->m_fov;
	float size = pixelsPerRadian * width;
	float halfWidth = size * m_size * 0.5f;
	float aspect = aspectWidth / aspectHeight;
	float pixelsX = (float)screenWidth;
	float pixelsY = (float)screenHeight;
	float halfHeight = (aspect / pixelsX * pixelsY * size) * m_size * 0.5f;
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

// FUNCTION: FLATOUT 0x004c7d80
// name: inferred - the flares lie on the line from the sun through the middle of the screen and fade when the camera looks away from the sun
void Flares::Draw(const CameraView *view)
{
	RenderDevice *device = g_renderDevice;
	Matrix projection;
	view->m_volume.GetProjection(projection);
	Matrix inverse;
	const Matrix &camera = view->m_worldMatrix;
	inverse.SetInverseColumn(0, camera);
	inverse.SetInverseColumn(1, camera);
	inverse.SetInverseColumn(2, camera);
	inverse.SetLastColumn();
	Matrix matrix;
	matrix.SetFullProduct(inverse, projection);

	Vector3 point = m_direction + *(const Vector3 *)view->m_worldMatrix.m[3];
	m_projected.x = point.x * matrix.m[0][0] + point.y * matrix.m[1][0] + point.z * matrix.m[2][0] + matrix.m[3][0];
	m_projected.y = point.x * matrix.m[0][1] + point.y * matrix.m[1][1] + point.z * matrix.m[2][1] + matrix.m[3][1];
	m_projected.z = point.x * matrix.m[0][2] + point.y * matrix.m[1][2] + point.z * matrix.m[2][2] + matrix.m[3][2];
	m_projected.w = point.x * matrix.m[0][3] + point.y * matrix.m[1][3] + point.z * matrix.m[2][3] + matrix.m[3][3];
	if (m_projected.z <= 0.0f || !m_unk594)
		return;

	Vector3 direction;
	direction.x = m_projected.x;
	direction.y = m_projected.y;
	direction.z = m_projected.w;
	Normalize(direction);
	int x, y, width, height;
	device->GetViewport(&x, &y, &width, &height);
	float aspectWidth, aspectHeight;
	device->GetAspectRatio(&aspectWidth, &aspectHeight);
	x = 0;
	y = 0;

	Vector2 center((float)(width >> 1), (float)(height >> 1));
	float scale = 1.0f / m_projected.w;
	Vector2 sun((m_projected.x * scale) * (float)(width >> 1) + center.x, center.y - (m_projected.y * scale) * (float)(height >> 1));
	Vector2 offset = center - sun;
	float brightness = fabsf(direction.z);
	float distance = 1.0f - brightness;
	float screenWidth = (float)width;
	float screenHeight = (float)height;
	float pixelsPerRadian = PI / 2 / view->m_fov;
	float unit = pixelsPerRadian * screenWidth;
	float aspect = aspectWidth / aspectHeight;
	float deviceWidth = (float)device->m_width;
	float deviceHeight = (float)device->m_height;
	float unitHeight = aspect / deviceWidth * deviceHeight * unit;
	float angle = (sun.x / screenWidth + sun.y / screenHeight) * PI;

	SpriteVertex vertices[4];
	vertices[0].m_position.z = 1.0f;
	vertices[1].m_position.z = 1.0f;
	vertices[2].m_position.z = 1.0f;
	vertices[3].m_position.z = 1.0f;
	device->Unk40();
	device->SetMaterial(&m_unkB0);
	for (int i = 0; i < (int)m_flares.GetCount(); i++)
	{
		const Flare &flare = m_flares[i];
		unsigned char shade = (unsigned char)(unsigned int)(FastPower(brightness, flare.m_sharpness) * 255.0f);
		if (shade <= 1)
			continue;
		float size = (distance * flare.m_angleScale + 1.0f) * flare.m_size * 0.5f;
		float halfWidth = size * unit;
		float halfHeight = size * unitHeight;
		Vector2 position(offset.x * flare.m_location + center.x, offset.y * flare.m_location + center.y);
		float turn = angle * flare.m_angleRotation;
		float sine = Sin(turn);
		float cosine = cosf(turn);
		Vector2 right(cosine * halfWidth, sine * halfHeight);
		Vector2 down(-(sine * halfWidth), cosine * halfHeight);
		unsigned int gray = (shade << 8) | shade;
		unsigned int color = (gray << 16) | (gray & 0xFFFFFF);
		vertices[0].m_position.x = position.x - right.x;
		vertices[0].m_position.y = position.y - right.y;
		vertices[0].m_position.z = 1.0f;
		vertices[1].m_position.x = position.x + right.x;
		vertices[1].m_position.y = position.y + right.y;
		vertices[1].m_position.z = 1.0f;
		vertices[2].m_position.x = position.x + right.x;
		vertices[2].m_position.y = position.y + right.y;
		vertices[2].m_position.z = 1.0f;
		vertices[3].m_position.x = position.x - right.x;
		vertices[3].m_position.y = position.y - right.y;
		vertices[3].m_position.z = 1.0f;
		vertices[0].m_position.x -= down.x;
		vertices[0].m_position.y -= down.y;
		vertices[1].m_position.x -= down.x;
		vertices[1].m_position.y -= down.y;
		vertices[2].m_position.x += down.x;
		vertices[2].m_position.y += down.y;
		vertices[3].m_position.x += down.x;
		vertices[3].m_position.y += down.y;
		vertices[0].m_color = color;
		vertices[1].m_color = color;
		vertices[2].m_color = color;
		vertices[3].m_color = color;
		vertices[0].m_u = vertices[3].m_u = flare.m_left;
		vertices[1].m_u = vertices[2].m_u = flare.m_right;
		vertices[0].m_v = vertices[1].m_v = flare.m_top;
		vertices[2].m_v = vertices[3].m_v = flare.m_bottom;
		device->DrawVertices(vertices);
	}
	device->Unk44();
}
