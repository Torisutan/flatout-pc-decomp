// Shadow of a car on the ground.
// File name: inferred (0x473670..0x475d00 work on the object that 0x4737d0 constructs).
#include "CarShadow.h"
#include "Camera.h"
#include "CollisionQuery.h"
#include "DynamicObject.h"
#include "FloatToInt.h"
#include "Ragdoll.h"
#include "RenderDevice.h"
#include "Setup.h"
#include "VectorTools.h"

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
	m_flags = flags;
	if (!(g_displayAdapter->GetCaps()->m_flags & ADAPTER_UNK4))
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
		int format = g_displayAdapter->FindTextureFormat(4, 2, 1, 10);
		m_material.m_texture = g_displayAdapter->CreateTargetTexture(NULL, size, size, 1, format);
		if (!m_material.m_texture)
		{
			m_material.m_texture = g_displayAdapter->CreateTargetTexture(NULL, size, size, 1, 1);
			if (!m_material.m_texture)
				m_flags &= ~SHADOW_TEXTURE;
		}
		m_textureCall.Allocate(&m_material, MAX_SHADOW_VERTICES, sizeof(ShadowVertex), MAX_SHADOW_VERTICES, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
		m_textureCall.m_unk11 = 0;
		m_textureCall.m_layer = SHADOW_LAYER;
		m_textureCall.NumberIndices(MAX_SHADOW_VERTICES);
	}
	if (m_flags & SHADOW_SIMPLE)
	{
		m_simpleCall.Allocate(&m_material, MAX_SHADOW_VERTICES, sizeof(ShadowVertex), MAX_SHADOW_VERTICES, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
		m_simpleCall.m_unk11 = 0;
		m_simpleCall.m_layer = SHADOW_LAYER;
		m_simpleCall.NumberIndices(MAX_SHADOW_VERTICES);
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
	center -= *(const Vector3 *)view->m_worldMatrix.m[3];
	float distance = center.Dot(*(const Vector3 *)view->m_worldMatrix.m[2]);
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

// FUNCTION: FLATOUT 0x00473d20
// name: inferred - lays the picture of the car on the ground: fits it to the box of the car as the light sees it and cuts the triangles of the ground at the
// three sides of the box that are turned away from the light.
void CarShadow::UpdateTexture()
{
	int i;
	float ground = 1000.0f;
	for (i = 0; i < 4; i++)
	{
		if (m_wheelNodes[i] && m_wheelNodes[i]->m_matrix.m[3][1] < ground)
			ground = m_wheelNodes[i]->m_matrix.m[3][1];
	}
	ground -= 0.35f;

	const ObjectNode *node = m_node;
	const Vector3 &direction = *(const Vector3 *)m_light.m[2];
	Plane planes[3];
	Vector3 point;
	const Vector3 &axisZ = *(const Vector3 *)node->m_worldMatrix.m[2];
	if (m_light.m[2][0] * node->m_worldMatrix.m[2][0] + m_light.m[2][1] * node->m_worldMatrix.m[2][1] + m_light.m[2][2] * node->m_worldMatrix.m[2][2] <= 0.0f)
	{
		planes[0].m_normal = axisZ;
		point = axisZ * (node->m_boxMax.z - 0.01f) + Vector3(node->m_worldMatrix.m[3]);
	}
	else
	{
		planes[0].m_normal = Vector3(-axisZ.x, -axisZ.y, -axisZ.z);
		point = axisZ * (node->m_boxMin.z + 0.01f) + Vector3(node->m_worldMatrix.m[3]);
	}
	planes[0].m_distance = planes[0].m_normal.x * point.x + planes[0].m_normal.y * point.y + planes[0].m_normal.z * point.z;
	const Vector3 &axisY = *(const Vector3 *)node->m_worldMatrix.m[1];
	if (m_light.m[2][0] * node->m_worldMatrix.m[1][0] + m_light.m[2][1] * node->m_worldMatrix.m[1][1] + m_light.m[2][2] * node->m_worldMatrix.m[1][2] <= 0.0f)
	{
		planes[1].m_normal = axisY;
		point = axisY * (node->m_boxMax.y - 0.01f) + Vector3(node->m_worldMatrix.m[3]);
	}
	else
	{
		float low = node->m_boxMin.y;
		if (ground < low)
			low = ground;
		planes[1].m_normal = Vector3(-axisY.x, -axisY.y, -axisY.z);
		point = axisY * (low + 0.01f) + Vector3(node->m_worldMatrix.m[3]);
	}
	planes[1].m_distance = planes[1].m_normal.x * point.x + planes[1].m_normal.y * point.y + planes[1].m_normal.z * point.z;
	const Vector3 &axisX = *(const Vector3 *)node->m_worldMatrix.m[0];
	if (m_light.m[2][0] * node->m_worldMatrix.m[0][0] + m_light.m[2][1] * node->m_worldMatrix.m[0][1] + m_light.m[2][2] * node->m_worldMatrix.m[0][2] <= 0.0f)
	{
		planes[2].m_normal = axisX;
		point = axisX * (node->m_boxMax.x - 0.01f) + Vector3(node->m_worldMatrix.m[3]);
	}
	else
	{
		planes[2].m_normal = Vector3(-axisX.x, -axisX.y, -axisX.z);
		point = axisX * (node->m_boxMin.x + 0.01f) + Vector3(node->m_worldMatrix.m[3]);
	}
	planes[2].m_distance = planes[2].m_normal.x * point.x + planes[2].m_normal.y * point.y + planes[2].m_normal.z * point.z;

	Vector3 min = node->m_boxMin;
	Vector3 max = node->m_boxMax;
	if (ground < min.y)
		min.y = ground;
	min.x -= 0.1f;
	max.x += 0.1f;
	Vector3 center = (max + min) * 0.5f;
	TransformPoint(g_shadowCenter, center, node->m_worldMatrix);

	Matrix light = m_light;
	light.SetPosition(g_shadowCenter);
	Matrix view;
	view.SetInverseColumn(0, light);
	view.SetInverseColumn(1, light);
	view.SetInverseColumn(2, light);
	view.SetLastColumn();
	Matrix toLight;
	toLight.SetProduct(m_node->m_worldMatrix, view);
	Vector3 corners[8];
	corners[0] = Vector3(min.x, min.y, min.z);
	corners[1] = Vector3(min.x, min.y, max.z);
	corners[2] = Vector3(max.x, min.y, max.z);
	corners[3] = Vector3(max.x, min.y, min.z);
	corners[4] = Vector3(min.x, max.y, min.z);
	corners[5] = Vector3(min.x, max.y, max.z);
	corners[6] = Vector3(max.x, max.y, max.z);
	corners[7] = Vector3(max.x, max.y, min.z);
	float halfWidth = 0.0f;
	float halfHeight = 0.0f;
	float nearest = 0.0f;
	for (i = 0; i < 8; i++)
	{
		Vector3 point;
		TransformPoint(point, corners[i], toLight);
		float width = fabsf(point.x);
		if (width > halfWidth)
			halfWidth = width;
		float height = fabsf(point.y);
		if (height > halfHeight)
			halfHeight = height;
		if (point.z < nearest)
			nearest = point.z;
	}
	m_halfWidth = halfWidth * 1.01f;
	m_halfHeight = halfHeight * 1.01f;
	Vector3 side(m_light.m[0]);
	Vector3 forward(-m_light.m[1][0], -m_light.m[1][1], -m_light.m[1][2]);
	g_shadowScaleU = side * (1.0f / (m_halfWidth * 2.0f));
	g_shadowScaleV = forward * (1.0f / (m_halfHeight * 2.0f));

	Matrix place = m_light;
	place.SetPosition(direction * (nearest + 10.0f) + g_shadowCenter);
	const Scene *scene = g_scene;
	const TrackCollision *track = scene->m_collision;
	CenterBox box;
	box.m_center = Vector3(0.0f, 0.0f, 0.0f);
	box.m_halfSize = Vector3(m_halfWidth, m_halfHeight, 10.0f);
	CollisionQuery query;
	const TrackTriangle *triangles[MAX_SHADOW_VERTICES / 3];
	int count = query.FindTriangles(track, NULL, box, place, triangles, scene->m_surfaces, m_unk38, MAX_SHADOW_VERTICES / 3);
	if (!count)
		return;
	ShadowVertex *vertex = (ShadowVertex *)m_textureCall.m_memory;
	int numTriangles = 0;
	Vector3 firstPoints[8];
	Vector3 secondPoints[8];
	Vector3 *polygon = firstPoints;
	Vector3 *clipped = secondPoints;
	for (i = 0; i < count; i++)
	{
		const TrackVertex *points[3];
		triangles[i]->GetPoints(track->m_vertices, points);
		polygon[0] = points[0]->m_position;
		polygon[1] = points[1]->m_position;
		polygon[2] = points[2]->m_position;
		int numPoints = 3;
		int j;
		for (j = 0; j < 3; j++)
		{
			const Plane &plane = planes[j];
			int numClipped = 0;
			float limit = plane.m_distance;
			float distance = plane.m_normal.Dot(polygon[0]);
			int isInside = distance < limit;
			for (int k = 0; k < numPoints; k++)
			{
				if (isInside)
					clipped[numClipped++] = polygon[k];
				int nextPoint = k + 1;
				if (nextPoint == numPoints)
					nextPoint = 0;
				const Vector3 &next = polygon[nextPoint];
				float nextDistance = plane.m_normal.Dot(next);
				int isNextInside = nextDistance < limit;
				if (isInside != isNextInside)
				{
					float part = (limit - distance) / (nextDistance - distance);
					Vector3 edge = next - polygon[k];
					clipped[numClipped++].SetScaledSum(edge, part, polygon[k]);
				}
				distance = nextDistance;
				isInside = isNextInside;
			}
			numPoints = numClipped;
			if (numPoints < 3)
			{
				numPoints = 0;
				break;
			}
			Vector3 *swap = clipped;
			clipped = polygon;
			polygon = swap;
		}
		for (j = 0; j < numPoints - 2; j++)
		{
			MakeShadowVertex(*vertex++, polygon[0]);
			MakeShadowVertex(*vertex++, polygon[j + 1]);
			MakeShadowVertex(*vertex++, polygon[j + 2]);
			numTriangles++;
			if (numTriangles >= MAX_SHADOW_VERTICES / 3)
			{
				count = 0;
				break;
			}
		}
	}
	if (numTriangles)
	{
		m_textureCall.m_numPrimitives = numTriangles;
		m_textureCall.m_numVertices = numTriangles * 3;
		m_textureCall.m_numIndices = numTriangles * 3;
		m_lightMatrix.SetIdentity();
		*(Vector3 *)m_lightMatrix.m[0] = side;
		*(Vector3 *)m_lightMatrix.m[1] = Vector3(-forward.x, -forward.y, -forward.z);
		SetCross(*(Vector3 *)m_lightMatrix.m[2], *(Vector3 *)m_lightMatrix.m[0], *(Vector3 *)m_lightMatrix.m[1]);
		m_lightMatrix.SetPosition(g_shadowCenter);
		*(Vector3 *)m_lightMatrix.m[3] -= *(Vector3 *)m_lightMatrix.m[2] * 10.0f;
	}
}

// FUNCTION: FLATOUT 0x00474ea0
// name: inferred - the ground below the car without a picture of it: finds the size of its box seen from above and the triangles in it
void CarShadow::UpdateSimple()
{
	Vector3 up(0.0f, 1.0f, 0.0f);
	Vector3 side;
	Vector3 forward;
	float x = m_node->m_worldMatrix.m[0][0];
	float z = m_node->m_worldMatrix.m[0][2];
	Vector3 back(m_node->m_worldMatrix.m[2][0], 0.0f, m_node->m_worldMatrix.m[2][2]);
	float square = x * x + z * z;
	if (square > back.x * back.x + back.z * back.z)
	{
		side = Vector3(x, 0.0f, z);
		side *= 1.0f / sqrtf(square);
		SetCross(forward, up, side);
	}
	else
	{
		forward = Vector3(Negate(back.x), Negate(back.y), Negate(back.z));
		Normalize(forward);
		SetCross(side, forward, up);
	}

	Vector3 halfSize;
	halfSize.SetDifference(m_node->m_boxMax, m_node->m_boxMin);
	halfSize *= 0.5f;
	m_halfWidth = fabsf(side.Dot(*(const Vector3 *)m_node->m_worldMatrix.m[0]) * halfSize.x);
	m_halfHeight = fabsf(forward.Dot(*(const Vector3 *)m_node->m_worldMatrix.m[0]) * halfSize.x);
	float width = fabsf(side.Dot(*(const Vector3 *)m_node->m_worldMatrix.m[1]) * halfSize.y);
	if (width > m_halfWidth)
		m_halfWidth = width;
	float height = fabsf(forward.Dot(*(const Vector3 *)m_node->m_worldMatrix.m[1]) * halfSize.y);
	if (height > m_halfHeight)
		m_halfHeight = height;
	width = fabsf(side.Dot(*(const Vector3 *)m_node->m_worldMatrix.m[2]) * halfSize.z);
	if (width > m_halfWidth)
		m_halfWidth = width;
	height = fabsf(forward.Dot(*(const Vector3 *)m_node->m_worldMatrix.m[2]) * halfSize.z);
	if (height > m_halfHeight)
		m_halfHeight = height;

	g_shadowScaleU = side * (1.0f / (m_halfWidth * 2.0f));
	g_shadowScaleV = forward * (1.0f / (m_halfHeight * 2.0f));
	Vector3 center;
	center.SetSum(m_node->m_boxMin, m_node->m_boxMax);
	center *= 0.5f;
	TransformPoint(g_shadowCenter, center, m_node->m_worldMatrix);
	g_shadowFadeScale = 1.0f / 3.0f;
	g_shadowFadeHeight = g_shadowCenter.y - (fabsf(m_node->m_worldMatrix.m[0][1]) * halfSize.x + fabsf(m_node->m_worldMatrix.m[1][1]) * halfSize.y + fabsf(m_node->m_worldMatrix.m[2][1]) * halfSize.z) - 3.0f;

	const Scene *scene = g_scene;
	const TrackCollision *track = scene->m_collision;
	CenterBox box;
	box.m_center.x = g_shadowCenter.x;
	box.m_center.y = g_shadowCenter.y - 5.0f;
	box.m_center.z = g_shadowCenter.z;
	Vector3 size;
	size.x = (fabsf(side.x) + fabsf(forward.x)) * m_halfWidth;
	size.y = 5.0f;
	size.z = (fabsf(side.z) + fabsf(forward.z)) * m_halfHeight;
	size.x += 2.5f;
	size.z += 2.5f;
	box.m_halfSize = size;
	CollisionQuery query;
	const TrackTriangle *triangles[MAX_SHADOW_VERTICES / 3];
	int count = query.FindTriangles(track, NULL, box, triangles, scene->m_surfaces, m_unk38, MAX_SHADOW_VERTICES / 3);
	if (count)
	{
		ShadowVertex *vertex = (ShadowVertex *)m_simpleCall.m_memory;
		int numTriangles = 0;
		for (int i = 0; i < count; i++)
		{
			const TrackVertex *points[3];
			triangles[i]->GetPoints(track->m_vertices, points);
			MakeFadedShadowVertex(*vertex++, points[0]->m_position);
			MakeFadedShadowVertex(*vertex++, points[1]->m_position);
			MakeFadedShadowVertex(*vertex++, points[2]->m_position);
			numTriangles++;
			if (numTriangles >= MAX_SHADOW_VERTICES / 3)
				break;
		}
		if (numTriangles)
		{
			m_simpleCall.m_numPrimitives = numTriangles;
			m_simpleCall.m_numVertices = numTriangles * 3;
			m_simpleCall.m_numIndices = numTriangles * 3;
		}
	}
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
