// File name: string, see SkyDome.h.
#include "Camera.h"
#include "Color.h"
#include "DeviceTexture.h"
#include "LuaTable.h"
#include "RenderDevice.h"
#include "SkyDome.h"
#include "SoundMath.h"
#include "Texture.h"

Vector4 g_cloudScroll;	// 0x006c44c0

// FUNCTION: FLATOUT 0x004c84a0
// name: inferred - reads the values from the .ini file, builds the dome and the clouds and loads their textures
void SkyDomeOwner::Load(const char *directory, const char *name, const Vector3 &sunDirection, float sunIntensity)
{
	String file = directory;
	file += name;
	file += ".ini";
	String top = name;
	String bottom = name;
	top += "_clouds_top.tga";
	bottom += "_clouds_bottom.tga";
	{
		LuaState lua("atmosphere");
		lua.RunFile(file.c_str(), 0);
		SkyDome *sky = m_sky;
		sky->m_numCloudLayers = 2;
		sky->m_sunDirection = sunDirection;
		sky->m_sunIntensity = sunIntensity;
		sky->m_domeSides = lua.GetInt("SkyDome_Sides");
		sky->m_domeSlices = lua.GetInt("SkyDome_Slices");
		sky->m_domeRadius = lua.GetFloat("SkyDome_Radius");
		sky->m_domeAmbient = lua.GetFloat("SkyDome_Ambient");
		sky->m_cloudGridSize = lua.GetInt("CloudLayer_VtxGridSize");
		sky->m_cloudAltitude = lua.GetFloat("CloudLayer_Altitude");
		sky->m_cloudSize = lua.GetFloat("CloudLayer_Size");
		sky->m_cloudTiling = lua.GetFloat("CloudLayer_Tiling");
		sky->m_cloudCurvature = lua.GetFloat("CloudLayer_Curvature");
		sky->m_cloudVolume = lua.GetFloat("CloudLayer_Volume");
		sky->m_cloudAmbient = lua.GetFloat("CloudLayer_Ambient");
		LuaValue gradient = lua["SkyGradient"];
		int count = gradient.GetCount();
		if (count <= SKY_GRADIENT_SIZE)
		{
			sky->m_gradientSize = count;
			for (int i = 0; i < count; i++)
				sky->m_gradient[i] = gradient[i + 1].ToVector3();
		}
		else
			FatalError("Skydome gradient invalid.");
	}
	m_sky->BuildDome();
	m_sky->BuildClouds();
	TextureManager::SetDirectory(directory);
	m_sky->SetCloudTexture(0, top.c_str());
	m_sky->SetCloudTexture(1, bottom.c_str());
}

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

// FUNCTION: FLATOUT 0x004d3770
// name: inferred - colour of the dome in a direction, the same formula as in 0x4d38d0 without the limit 1
void SkyDome::GetColor(const Vector3 &direction, Vector3 &color) const
{
	float radius = m_domeRadius;
	Vector3 sun = m_sunDirection;
	float intensity = m_sunIntensity;
	float ambient = m_domeAmbient;
	int last = m_gradientSize - 1;
	float height = direction.y * radius;
	float fraction = 1.0f - height / radius;
	float place = last * fraction;
	int first = (int)place;
	int second = first + 1;
	if (second > last)
		second = last;
	Vector3 a = m_gradient[first];
	Vector3 b = m_gradient[second];
	float part = place - first;
	Vector3 gradient;
	gradient.x = a.x * (1.0f - part) + b.x * part;
	gradient.y = a.y * (1.0f - part) + b.y * part;
	gradient.z = a.z * (1.0f - part) + b.z * part;
	float cosine = sun.Dot(direction);
	if (cosine < 0.0f)
		cosine = 0.0f;
	float light = pow(cosine, 3.0f) * intensity * 0.5f + ambient;
	gradient *= light;
	color = gradient;
}

// FUNCTION: FLATOUT 0x004d38d0
// name: inferred - "Skydome ref overflow", rings from the horizon up to the top, colours from the gradient and the sun
void SkyDome::BuildDome()
{
	int slices = m_domeSlices;
	float radius = m_domeRadius;
	int sides = m_domeSides;
	int numVertices = slices * sides;
	int numStripVertices = (sides + 1) * (slices * 2 - 2);
	SkyVertex *vertices = new SkyVertex[numVertices];
	Vector3 sun = m_sunDirection;
	float intensity = m_sunIntensity;
	float ambient = m_domeAmbient;
	int count = 0;
	for (int i = 0; i < slices; i++)
	{
		float height = PI / 2 - i * (PI / 2) / (slices - 1);
		int last = m_gradientSize - 1;
		for (int j = 0; j < sides; j++)
		{
			float angle = j * (2.0f * PI) / sides;
			Vector3 direction;
			direction.x = (float)cos(angle) * (float)cos(height - PI / 2);
			direction.y = (float)cos(height);
			direction.z = (float)cos(angle - PI / 2) * (float)cos(height - PI / 2);
			vertices[count].m_position = direction * radius;
			float fraction = 1.0f - vertices[count].m_position.y / radius;
			float place = last * fraction;
			int first = (int)place;
			int second = first + 1;
			if (second > last)
				second = last;
			Vector3 a = m_gradient[first];
			Vector3 b = m_gradient[second];
			float part = place - first;
			Vector3 color;
			color.x = a.x * (1.0f - part) + b.x * part;
			color.y = a.y * (1.0f - part) + b.y * part;
			color.z = a.z * (1.0f - part) + b.z * part;
			float cosine = sun.Dot(direction);
			if (cosine < 0.0f)
				cosine = 0.0f;
			float light = pow(cosine, 3.0f) * intensity * 0.5f + ambient;
			color.x *= light;
			if (color.x > 1.0f)
				color.x = 1.0f;
			color.y *= light;
			if (color.y > 1.0f)
				color.y = 1.0f;
			color.z *= light;
			if (color.z > 1.0f)
				color.z = 1.0f;
			vertices[count].m_color = Color((int)(color.x * 255.0f), (int)(color.y * 255.0f), (int)(color.z * 255.0f), 255).m_value;
			count++;
		}
	}
	if (count > numVertices)
		FatalError("Skydome ref overflow");

	m_unk1880.m_texture = NULL;
	m_unk1880.m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_unk1880.m_unk20.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_unk1880.m_flags = 3;
	m_unk1880.m_shader = g_renderDevice->GetShader(16);

	DrawCall &call = m_unk184C;
	call.m_material = &m_unk1880;
	call.m_unk8 = 0;
	call.m_format = D3DFVF_XYZ | D3DFVF_DIFFUSE;
	call.m_vertexSize = sizeof(SkyVertex);
	call.m_primitiveType = D3DPT_TRIANGLESTRIP;
	call.m_numVertices = numStripVertices;
	call.m_numPrimitives = numStripVertices - 2;
	call.m_numIndices = 0;
	call.m_memory = NULL;
	call.m_indices = NULL;
	VertexBuffer *buffer = g_renderDevice->CreateVertexBuffer(call.m_format, call.m_vertexSize, call.m_numVertices, D3DUSAGE_WRITEONLY, D3DPOOL_MANAGED);
	if (!buffer)
		FatalError("Cannot create vertex buffers");
	SkyVertex *memory = (SkyVertex *)buffer->Lock(0, 0, 0);
	if (memory)
	{
		int n = 0;
		for (int i = 0; i < slices - 1; i++)
		{
			for (int j = 0; j < sides; j++)
			{
				memory[n++] = vertices[i * sides + j];
				memory[n++] = vertices[(i + 1) * sides + j];
			}
			memory[n++] = vertices[i * sides];
			memory[n++] = vertices[(i + 1) * sides];
		}
	}
	else
		FatalError("Cannot lock vertex buffers");
	buffer->Unlock();
	call.m_unk20 = 0;
	call.m_firstIndex = 0;
	call.m_vertexBuffer = buffer;
	call.m_indexBuffer = NULL;
	m_parts |= SKY_DOME;
	delete[] vertices;
}

// FUNCTION: FLATOUT 0x004d3ef0
// name: inferred - "Cloud ref overflow", a square grid that bends down to its edges, brighter towards the sun
void SkyDome::BuildClouds()
{
	int layers = m_numCloudLayers;
	int size = m_cloudGridSize;
	float altitude = m_cloudAltitude;
	float width = m_cloudSize;
	float tiling = m_cloudTiling;
	float curvature = m_cloudCurvature;
	int numVertices = size * size;
	int numStripVertices = (size - 1) * size * 2;
	SpriteVertex *vertices = new SpriteVertex[numVertices];
	Color *colors = new Color[numVertices];
	float ambient = m_cloudAmbient;
	float intensity = m_sunIntensity;
	Vector3 sun = m_sunDirection;
	int count = 0;
	for (int i = 0; i < size; i++)
	{
		for (int j = 0; j < size; j++)
		{
			float x = j / (size * 0.5f) - 1.0f;
			float z = i / (size * 0.5f) - 1.0f;
			Vector3 position;
			position.z = width * z;
			position.x = width * x;
			float distance = sqrtf(x * x + z * z);
			position.y = altitude - distance * curvature;
			vertices[count].m_position = position;
			Vector3 direction = position * (1.0f / position.Length());
			float cosine = sun.Dot(direction);
			if (cosine < 0.0f)
				cosine = 0.0f;
			else if (cosine > 1.0f)
				cosine = 1.0f;
			float power = pow(cosine, 4.0f);
			float light = intensity * power;
			float alpha = power * 2.0f + 0.5f;
			if (alpha > 1.0f)
				alpha = 1.0f;
			float bright = light * 0.5f + ambient * 0.5f;
			Vector3 color(bright, bright, bright);
			if (color.x > 1.0f)
				color.x = 1.0f;
			if (color.y > 1.0f)
				color.y = 1.0f;
			if (color.z > 1.0f)
				color.z = 1.0f;
			float dark = ambient * 0.5f;
			Vector3 shadow(dark, dark, dark);
			if (shadow.x > 1.0f)
				shadow.x = 1.0f;
			if (shadow.y > 1.0f)
				shadow.y = 1.0f;
			if (shadow.z > 1.0f)
				shadow.z = 1.0f;
			float fade = 3.0f - distance * 3.0f;
			if (fade < 0.0f)
				fade = 0.0f;
			else if (fade > 1.0f)
				fade = 1.0f;
			vertices[count].m_color = Color((int)(color.x * 255.0f), (int)(color.y * 255.0f), (int)(color.z * 255.0f), (int)(alpha * fade * 255.0f)).m_value;
			colors[count].Set((int)(shadow.x * 255.0f), (int)(shadow.y * 255.0f), (int)(shadow.z * 255.0f), (int)(fade * 255.0f));
			vertices[count].m_u = j * tiling / size;
			vertices[count].m_v = i * tiling / size;
			count++;
		}
	}
	if (count > numVertices)
		FatalError("Cloud ref overflow");

	for (int k = 0; k < layers; k++)
	{
		Material &material = m_unk1990[k];
		material.m_texture = NULL;
		material.m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
		material.m_unk20.Set(1.0f, 1.0f, 1.0f, 1.0f);
		material.m_flags = 0x43;
		material.m_unk14 = 1;
		material.m_unk18 = 2;
		material.m_shader = g_renderDevice->GetShader(29);
	}
	for (int layer = 0; layer < 2; layer++)
	{
		if (layer == 0)
		{
			for (int i = 0; i < numVertices; i++)
				vertices[i].m_color = colors[i].m_value;
		}
		DrawCall &call = m_unk1920[layer];
		call.m_material = &m_unk1990[layer];
		call.m_unk8 = 0;
		call.m_format = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
		call.m_vertexSize = sizeof(SpriteVertex);
		call.m_primitiveType = D3DPT_TRIANGLESTRIP;
		call.m_numVertices = numStripVertices;
		call.m_numPrimitives = numStripVertices - 2;
		call.m_numIndices = 0;
		call.m_memory = NULL;
		call.m_indices = NULL;
		VertexBuffer *buffer = g_renderDevice->CreateVertexBuffer(call.m_format, call.m_vertexSize, call.m_numVertices, D3DUSAGE_WRITEONLY, D3DPOOL_MANAGED);
		if (!buffer)
			FatalError("Cannot create vertex buffers");
		SpriteVertex *memory = (SpriteVertex *)buffer->Lock(0, 0, 0);
		if (memory)
		{
			int n = 0;
			for (int i = 0; i < size - 1; i++)
			{
				if (!(i & 1))
				{
					for (int j = 0; j < size; j++)
					{
						memory[n++] = vertices[i * size + j];
						memory[n++] = vertices[(i + 1) * size + j];
					}
				}
				else
				{
					for (int j = size - 1; j >= 0; j--)
					{
						memory[n++] = vertices[i * size + j];
						memory[n++] = vertices[(i + 1) * size + j];
					}
				}
			}
		}
		else
			FatalError("Cannot lock vertex buffers");
		buffer->Unlock();
		call.m_unk20 = 0;
		call.m_firstIndex = 0;
		call.m_vertexBuffer = buffer;
		call.m_indexBuffer = NULL;
	}
	delete[] colors;
	delete[] vertices;
	m_parts |= SKY_CLOUDS;
	if (layers > 1)
		m_parts |= SKY_HIGH_CLOUDS;
}

// FUNCTION: FLATOUT 0x004d4750
// name: inferred - the texture of the clouds moves with the time and against the camera
void SkyDome::ScrollClouds(int time, const Vector3 &position)
{
	float scale = 1.0f / (m_cloudSize / m_cloudTiling);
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
		ScrollClouds(time, *(const Vector3 *)view->m_worldMatrix.m[3]);
	if (parts & SKY_CLOUDS)
	{
		world.SetPosition(Vector3(0.0f, m_cloudVolume, 0.0f));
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
