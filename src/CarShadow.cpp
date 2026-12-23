// Shadow of a car on the ground.
// File name: inferred (0x473670..0x475d00 work on the object that 0x4737d0 constructs).
#include "CarShadow.h"
#include "Camera.h"
#include "DynamicObject.h"
#include "FloatToInt.h"
#include "Ragdoll.h"
#include "RenderDevice.h"
#include "Setup.h"

Vector3 g_shadowScaleU;
Vector3 g_shadowScaleV;
Vector3 g_shadowCenter;
float g_shadowFadeScale;
float g_shadowFadeHeight;

// FUNCTION: FLATOUT 0x00473670
// name: inferred - a point of the ground, a little above it, with its place in the texture
void MakeShadowVertex(ShadowVertex &vertex, const Vector3 &position)
{
	vertex.m_position = position;
	vertex.m_position.y += 0.005f;
	vertex.m_color.m_value = 0xFFFFFFFF;
	Vector3 delta;
	delta.x = position.x - g_shadowCenter.x;
	delta.y = position.y - g_shadowCenter.y;
	delta.z = position.z - g_shadowCenter.z;
	vertex.m_u = delta.Dot(g_shadowScaleU) + 0.5f;
	vertex.m_v = delta.Dot(g_shadowScaleV) + 0.5f;
}

// FUNCTION: FLATOUT 0x00473700
// name: inferred - the same, weaker the lower the point is
void MakeFadedShadowVertex(ShadowVertex &vertex, const Vector3 &position)
{
	vertex.m_position = position;
	vertex.m_position.y += 0.005f;
	vertex.m_color.m_value = 0x80000000;
	Vector3 delta;
	delta.x = position.x - g_shadowCenter.x;
	delta.y = position.y - g_shadowCenter.y;
	delta.z = position.z - g_shadowCenter.z;
	vertex.m_u = delta.Dot(g_shadowScaleU) + 0.5f;
	vertex.m_v = delta.Dot(g_shadowScaleV) + 0.5f;
	float fade = (position.y - g_shadowFadeHeight) * g_shadowFadeScale;
	ClampToOne(fade);
	vertex.m_color.m_alpha = (unsigned int)(fade * 128.0f);
}

// FUNCTION: FLATOUT 0x004737d0
// name: inferred - constructor, stores the vtable
CarShadow::CarShadow()
{
	m_bounds.m_min.Clear();
	m_bounds.m_max.Clear();
	m_bounds.m_center.Clear();
	m_bounds.m_radius = 8.0f;
	m_ragdoll = NULL;
	for (int i = 0; i < 4; i++)
		m_wheelNodes[i] = NULL;
	m_node = NULL;
	m_unk38 = 8;
}

// FUNCTION: FLATOUT 0x00473910
// name: inferred - destructor, stores the vtable
CarShadow::~CarShadow()
{
	delete[] m_simpleCall.m_memory;
	delete[] m_simpleCall.m_indices;
	delete[] m_textureCall.m_memory;
	delete[] m_textureCall.m_indices;
	if (m_material.m_texture)
	{
		m_material.m_texture->Release();
		m_material.m_texture = NULL;
	}
}

// FUNCTION: FLATOUT 0x004739d0
// name: inferred - makes the texture and the triangles
void CarShadow::Init(int flags, int size)
{
	int i;
	m_flags = flags;
	if (!(g_displayAdapter->GetCaps()->m_flags & 4))
		m_flags &= ~SHADOW_TEXTURE;
	if (m_flags & SHADOW_TEXTURE)
	{
		m_material.m_unk14 = 5;
		m_material.m_flags = 0xE;
		m_material.m_shader = g_renderDevice->GetShader(17);
		m_textureMaterial.m_flags = 2;
		if (m_flags & SHADOW_SKIN)
			m_textureMaterial.m_shader = g_renderDevice->GetShader(33);
		else
			m_textureMaterial.m_shader = g_renderDevice->GetShader(13);
		m_material.m_texture = g_displayAdapter->CreateTargetTexture(NULL, size, size, 1, g_displayAdapter->FindTextureFormat(4, 2, 1, 10));
		if (!m_material.m_texture)
		{
			m_material.m_texture = g_displayAdapter->CreateTargetTexture(NULL, size, size, 1, 1);
			if (!m_material.m_texture)
				m_flags &= ~SHADOW_TEXTURE;
		}
		m_textureCall.m_material = &m_material;
		m_textureCall.m_memory = new char[MAX_SHADOW_VERTICES * sizeof(ShadowVertex)];
		m_textureCall.m_indices = new unsigned short[MAX_SHADOW_VERTICES];
		m_textureCall.m_vertexSize = sizeof(ShadowVertex);
		m_textureCall.m_format = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
		m_textureCall.m_primitiveType = D3DPT_TRIANGLELIST;
		m_textureCall.m_unk11 = 0;
		m_textureCall.m_layer = SHADOW_LAYER;
		m_textureCall.m_numIndices = 0;
		m_textureCall.m_numPrimitives = 0;
		m_textureCall.m_numVertices = 0;
		for (i = 0; i < MAX_SHADOW_VERTICES; i++)
			m_textureCall.m_indices[i] = i;
	}
	if (m_flags & SHADOW_SIMPLE)
	{
		m_simpleCall.m_material = &m_material;
		m_simpleCall.m_memory = new char[MAX_SHADOW_VERTICES * sizeof(ShadowVertex)];
		m_simpleCall.m_indices = new unsigned short[MAX_SHADOW_VERTICES];
		m_simpleCall.m_vertexSize = sizeof(ShadowVertex);
		m_simpleCall.m_format = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
		m_simpleCall.m_primitiveType = D3DPT_TRIANGLELIST;
		m_simpleCall.m_unk11 = 0;
		m_simpleCall.m_layer = SHADOW_LAYER;
		m_simpleCall.m_numIndices = 0;
		m_simpleCall.m_numPrimitives = 0;
		m_simpleCall.m_numVertices = 0;
		for (i = 0; i < MAX_SHADOW_VERTICES; i++)
			m_simpleCall.m_indices[i] = i;
	}
}

// FUNCTION: FLATOUT 0x00473bb0
// name: inferred - see DrawnObject::Draw
void CarShadow::Draw(const CameraView *view, int a, DrawList *lists)
{
	const Vector3 &low = m_bounds.m_min;
	const Vector3 &high = m_bounds.m_max;
	Vector3 center = low + high;
	center *= 0.5f;
	center -= *(const Vector3 *)view->m_matrix.m[3];
	float distance = center.Dot(*(const Vector3 *)view->m_matrix.m[2]);
	if (distance < 0.0f)
		distance = 0.0f;
	DrawEntry entry;
	entry.m_place = NULL;
	entry.m_distance = distance;
	entry.m_unkC = a << 8;
	if (m_textureCall.m_numVertices > 0)
	{
		entry.m_call = &m_textureCall;
		lists[SHADOW_LAYER].Add(entry);
	}
	if (m_simpleCall.m_numVertices > 0)
	{
		entry.m_call = &m_simpleCall;
		lists[SHADOW_LAYER].Add(entry);
	}
}

// FUNCTION: FLATOUT 0x00473cb0
// name: inferred - collects the triangles of the ground again
void CarShadow::Update()
{
	m_bounds.m_min.Clear();
	m_bounds.m_max.Clear();
	m_bounds.m_center.Clear();
	m_textureCall.m_numVertices = 0;
	m_textureCall.m_numIndices = 0;
	m_textureCall.m_numPrimitives = 0;
	m_simpleCall.m_numVertices = 0;
	m_simpleCall.m_numIndices = 0;
	m_simpleCall.m_numPrimitives = 0;
	if (!m_ragdoll || m_ragdoll->m_isSimulated)
	{
		if (m_flags & SHADOW_SIMPLE)
			UpdateSimple();
		if (m_flags & SHADOW_TEXTURE)
			UpdateTexture();
	}
	UpdateBounds();
}

// FUNCTION: FLATOUT 0x00475500
// name: inferred - box around all vertices
void CarShadow::UpdateBounds()
{
	Vector3 low;
	Vector3 high;
	low.Clear();
	high.Clear();
	int i;
	if (m_textureCall.m_numVertices)
	{
		const ShadowVertex *vertex = (const ShadowVertex *)m_textureCall.m_memory;
		low = vertex->m_position;
		high = vertex->m_position;
		vertex++;
		for (i = 1; i < m_textureCall.m_numVertices; i++, vertex++)
		{
			if (vertex->m_position.x < low.x)
				low.x = vertex->m_position.x;
			else if (vertex->m_position.x > high.x)
				high.x = vertex->m_position.x;
			if (vertex->m_position.y < low.y)
				low.y = vertex->m_position.y;
			else if (vertex->m_position.y > high.y)
				high.y = vertex->m_position.y;
			if (vertex->m_position.z < low.z)
				low.z = vertex->m_position.z;
			else if (vertex->m_position.z > high.z)
				high.z = vertex->m_position.z;
		}
	}
	if (m_simpleCall.m_numVertices)
	{
		const ShadowVertex *vertex = (const ShadowVertex *)m_simpleCall.m_memory;
		if (!m_textureCall.m_numVertices)
		{
			low = vertex->m_position;
			high = vertex->m_position;
		}
		for (i = 0; i < m_simpleCall.m_numVertices; i++, vertex++)
		{
			if (vertex->m_position.x < low.x)
				low.x = vertex->m_position.x;
			else if (vertex->m_position.x > high.x)
				high.x = vertex->m_position.x;
			if (vertex->m_position.y < low.y)
				low.y = vertex->m_position.y;
			else if (vertex->m_position.y > high.y)
				high.y = vertex->m_position.y;
			if (vertex->m_position.z < low.z)
				low.z = vertex->m_position.z;
			else if (vertex->m_position.z > high.z)
				high.z = vertex->m_position.z;
		}
	}
	m_bounds.m_min = low;
	m_bounds.m_max = high;
}

// FUNCTION: FLATOUT 0x00475c90
// name: inferred - all parts of a node with the material of the shadow
void DrawShadowNode(ObjectNode *node)
{
	g_displayAdapter->SetWorldMatrix(node->m_worldMatrix);
	Model *model = node->m_lods.m_lods[0].m_model;
	const BoneMatrices &bones = node->m_bones;
	for (unsigned int i = 0; i < model->m_parts.GetCount(); i++)
	{
		DrawCall *part = model->m_parts[i];
		if (bones.m_matrices)
			part->m_bones = &bones;
		g_displayAdapter->Draw(part, 0);
	}
}

// FUNCTION: FLATOUT 0x00475b40
// name: inferred - draws the car and its wheels, seen from the light, into the texture
void CarShadow::DrawTexture()
{
	if (!m_textureCall.m_numVertices)
		return;
	int width = m_material.m_texture->m_width;
	int height = m_material.m_texture->m_height;
	ViewVolume volume;
	volume.m_left = -m_halfWidth;
	volume.m_right = m_halfWidth;
	volume.m_bottom = -m_halfHeight;
	volume.m_top = m_halfHeight;
	volume.m_near = 1.0f;
	volume.m_far = 20.0f;
	volume.m_orthographic = 1;
	g_displayAdapter->Unk84(0);
	g_displayAdapter->SetRenderTarget(m_material.m_texture, NULL, 0, 0, 0);
	Color color;
	color.m_value = 0xFFFFFFFF;
	g_displayAdapter->Clear(color, 1.0f, CLEAR_COLOR);
	g_displayAdapter->SetViewport(1, 1, width - 2, height - 2, -1);
	g_displayAdapter->SetCameraMatrix(m_lightMatrix);
	g_displayAdapter->SetProjection(volume);
	g_displayAdapter->BeginMaterial(&m_textureMaterial);
	g_displayAdapter->BeginPass(0);
	DrawShadowNode(m_node);
	for (int i = 0; i < 4; i++)
	{
		if (m_wheelNodes[i])
			DrawShadowNode(m_wheelNodes[i]);
	}
	g_displayAdapter->EndMaterial();
}
