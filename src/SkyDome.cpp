// File name: string, see SkyDome.h.
#include "Camera.h"
#include "DeviceTexture.h"
#include "RenderDevice.h"
#include "SkyDome.h"
#include "SoundMath.h"
#include "Texture.h"

Vector4 g_cloudScroll;	// 0x006c44c0

// FUNCTION: FLATOUT 0x004c8a80
// name: inferred - see SkyDomeOwner
void SkyDomeOwner::Draw(CameraView *view, int time, float aspectRatio, int parts)
{
	RenderDevice *device = g_renderDevice;
	ViewVolume volume;
	volume.SetPerspective(view->m_fov, 1.0f / aspectRatio, 5.0f, 50000.0f);
	device->SetProjection(volume);
	device->SetState(2, 0);
	device->SetState(3, 8);
	m_sky->Draw(view, time, parts);
	device->Flush(3);
	device->SetState(2, 1);
	device->SetState(3, 4);
}

// FUNCTION: FLATOUT 0x004d3480
// name: string - see SkyDome.h, nothing is built yet
SkyDome::SkyDome()
{
	m_parts = 0;
}

// FUNCTION: FLATOUT 0x004d3630
// name: inferred - destructor, only the last part can be without a buffer
SkyDome::~SkyDome()
{
	m_unk184C.m_vertexBuffer->Release();
	m_unk184C.m_vertexBuffer = NULL;
	m_unk1920[0].m_vertexBuffer->Release();
	m_unk1920[0].m_vertexBuffer = NULL;
	m_unk1920[1].m_vertexBuffer->Release();
	m_unk1920[1].m_vertexBuffer = NULL;
	if (m_unk1AD8.m_vertexBuffer)
	{
		m_unk1AD8.m_vertexBuffer->Release();
		m_unk1AD8.m_vertexBuffer = NULL;
	}
}

// FUNCTION: FLATOUT 0x004d4750
// name: inferred - the texture of the clouds moves with the time and against the camera
void SkyDome::ScrollClouds(const Vector3 &position, int time)
{
	float scale = 1.0f / (m_unk1834 / m_unk1838);
	float wind = time * (0.001f / 160.0f);	// one length of the texture in 160 seconds
	float u = fmodf(wind + scale * position.x, 1.0f);
	float v = fmodf(scale * position.z, 1.0f);
	g_cloudScroll.Set(u, v, 0.0f, 0.0f);
	m_scroll[0] = u;
	m_scroll[1] = v;
}

// FUNCTION: FLATOUT 0x004d47d0
// name: inferred - "Horizon ref overflow" 0x664b20, a cylinder of four strips with a quarter of the texture each
void SkyDome::BuildHorizon(const char *texture, float radius, float height, float bottom)
{
	SpriteVertex *vertices = new SpriteVertex[HORIZON_VERTICES];
	int count = 0;
	for (int i = 0; i < 4; i++)
	{
		float top = i * 0.25f + 1.0f / 512.0f;
		float low = (i + 1) * 0.25f - 1.0f / 512.0f;
		for (int j = 0; j <= 64; j++)
		{
			float angle = (i * 64 + j) * (2.0f * PI / 256.0f);
			float u = j * ((1.0f - 1.0f / 256.0f) / 64.0f) + 1.0f / 512.0f;
			vertices[count].m_position.x = (float)cos(angle) * radius;
			vertices[count].m_position.y = bottom + height;
			vertices[count].m_position.z = (float)cos(angle - PI / 2) * radius;
			vertices[count].m_color = 0xFFFFFFFF;
			vertices[count].m_u = u;
			vertices[count].m_v = top;
			count++;
			vertices[count].m_position.x = (float)cos(angle) * radius;
			vertices[count].m_position.y = bottom;
			vertices[count].m_position.z = (float)cos(angle - PI / 2) * radius;
			vertices[count].m_color = 0xFFFFFFFF;
			vertices[count].m_u = u;
			vertices[count].m_v = low;
			count++;
		}
	}
	if (count > HORIZON_VERTICES)
		FatalError("Horizon ref overflow");

	m_unk1B10.m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_unk1B10.m_unk20.Set(1.0f, 1.0f, 1.0f, 1.0f);
	m_unk1B10.m_flags = 0x43;
	m_unk1B10.m_unk14 = 1;
	m_unk1B10.m_unk18 = 2;
	m_unk1B10.m_shader = g_renderDevice->GetShader(15);
	m_unk1B10.m_texture = g_textureManager->Load(texture, 1, 4);
	((DeviceTexture *)m_unk1B10.m_texture)->m_unk44 += 1.0f;
	((DeviceTexture *)m_unk1B10.m_texture)->m_unk48 += 1.0f;

	DrawCall &call = m_unk1AD8;
	call.m_material = &m_unk1B10;
	call.m_unk8 = 0;
	call.m_format = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
	call.m_vertexSize = sizeof(SpriteVertex);
	call.m_numVertices = HORIZON_VERTICES;
	call.m_primitiveType = D3DPT_TRIANGLESTRIP;
	call.m_numIndices = 0;
	call.m_numPrimitives = HORIZON_VERTICES - 2;
	call.m_memory = NULL;
	call.m_indices = NULL;
	VertexBuffer *buffer = g_renderDevice->CreateVertexBuffer(call.m_format, call.m_vertexSize, call.m_numVertices, D3DUSAGE_WRITEONLY, D3DPOOL_MANAGED);
	if (!buffer)
		FatalError("Cannot create vertex buffers");
	void *memory = buffer->Lock(0, 0, 0);
	if (memory)
	{
		memcpy(memory, vertices, call.m_numVertices * sizeof(SpriteVertex));
		buffer->Unlock();
	}
	else
		FatalError("Cannot lock vertex buffers");
	call.m_unk20 = 0;
	call.m_firstIndex = 0;
	call.m_vertexBuffer = buffer;
	call.m_indexBuffer = NULL;
	delete[] vertices;
	m_parts |= SKY_HORIZON;
}

// FUNCTION: FLATOUT 0x004d4ab0
// name: inferred - the sky does not move against the camera, only the first cloud layer is above it
void SkyDome::Draw(const CameraView *view, int time, int parts)
{
	parts &= m_parts;
	RenderDevice *device = g_renderDevice;
	Matrix saved = *device->GetUnk6C5130();
	Matrix world;
	world.SetIdentity();
	Matrix camera = saved;
	camera.SetPosition(Vector3(0.0f, 0.0f, 0.0f));
	device->SetWorldMatrix(world);
	device->SetCameraMatrix(camera);
	if (parts & SKY_DOME)
	{
		device->BeginMaterial(&m_unk1880);
		device->BeginPass(0);
		device->Draw(&m_unk184C, 0);
		device->EndMaterial();
	}
	if (parts & (SKY_CLOUDS | SKY_HIGH_CLOUDS))
		ScrollClouds(*(const Vector3 *)view->m_worldMatrix.m[3], time);
	if (parts & SKY_CLOUDS)
	{
		world.SetPosition(Vector3(0.0f, m_cloudHeight, 0.0f));
		device->SetWorldMatrix(world);
		m_unk1920[0].m_material = &m_unk1990[0];
		device->BeginMaterial(&m_unk1990[0]);
		device->BeginPass(0);
		g_renderDevice->m_device->SetVertexShaderConstantF(32, &g_cloudScroll.x, 1);
		device->Draw(&m_unk1920[0], 0);
		device->EndMaterial();
	}
	if (parts & SKY_HIGH_CLOUDS)
	{
		world.SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		device->SetWorldMatrix(world);
		device->BeginMaterial(&m_unk1990[1]);
		device->BeginPass(0);
		g_renderDevice->m_device->SetVertexShaderConstantF(32, &g_cloudScroll.x, 1);
		device->Draw(&m_unk1920[1], 0);
		device->EndMaterial();
	}
	if (parts & SKY_HORIZON)
	{
		world.SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		device->SetWorldMatrix(world);
		device->BeginMaterial(&m_unk1B10);
		device->BeginPass(0);
		device->Draw(&m_unk1AD8, 0);
		device->EndMaterial();
	}
	device->SetCameraMatrix(saved);
}
