// File name: inferred, see CarLights.h.
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Camera.h"
#include "Car.h"
#include "CarLights.h"
#include "File.h"
#include "FloatToInt.h"
#include "LuaTable.h"
#include "RenderDevice.h"
#include "VectorTools.h"

enum
{
	MAX_LAMPS_DRAWN = 16	// name: inferred - room on the stack in 0x4c2c80, which does not test the number
};

Material g_lampMaterial;
DrawCall g_lampDrawCall;
int g_lampsReady;
PointerList<Lamp *> g_lamps(16);

// FUNCTION: FLATOUT 0x00422d70
// name: inferred - from the error text "Cannot find required dummy object<%s>", 0x422e50 calls it for the lights
Dummy *FindRequiredDummy(const PointerList<Dummy *> &dummies, const char *name)
{
	Dummy *found = NULL;
	for (Dummy **p = dummies.Begin(); p != dummies.End(); p++)
	{
		if (!stricmp((*p)->m_name.c_str(), name))
		{
			found = *p;
			break;
		}
	}
	if (!found)
		FatalError("Cannot find required dummy object<%s>", name);
	return found;
}

// FUNCTION: FLATOUT 0x00422de0
// name: inferred - from the error text "Cannot find required material<%s>", 0x422e50 calls it for the lights
Material *FindRequiredMaterial(const Array<Material *> &materials, const char *name)
{
	Material *found = NULL;
	for (Material **p = materials.m_begin; p != materials.m_end; p++)
	{
		if (!stricmp((*p)->m_name.c_str(), name))
		{
			found = *p;
			break;
		}
	}
	if (!found)
		FatalError("Cannot find required material<%s>", name);
	return found;
}

// FUNCTION: FLATOUT 0x00422e50
// name: inferred - reads "lights.ini", which has the list "Lights", and makes the lights of the car
void Car::LoadLights(const char *directory)
{
	char path[512];
	sprintf(path, "%slights.ini", directory);
	if (!FileExists(path, 0))
		return;

	LuaState lua("unnamed");
	lua.RunFile(path, 0);
	int count = lua.GetInt("Count");
	LuaValue lights = lua["Lights"];
	for (int i = 0; i < count; i++)
	{
		LuaStackGuard guard(lua.m_state);
		LuaValue entry = lights[i + 1];
		CarLight *light = new CarLight;
		light->m_position = *(const Vector3 *)FindRequiredDummy(m_dummies, entry.GetString("Position"))->m_matrix.m[3];
		if (m_unk10D8)
			light->m_point = m_unk10D8->FindNearestPoint(light->m_position);
		light->m_damageSpeed = entry.GetVector2("DamageSpeed");
		light->m_material = FindRequiredMaterial(m_materials, entry.GetString("Material"));
		light->m_material->m_shader = g_renderDevice->GetShader(10);
		light->m_material->m_unk8 = m_lightTexture;
		light->m_material->m_flags &= ~0x40;
		light->m_texture = light->m_material->m_texture;
		light->m_brokenTexture = m_damagedLights;
		light->m_numLamps = entry.GetInt("NumFlares");
		LuaValue flares = entry["Flares"];
		for (int j = 0; j < light->m_numLamps; j++)
		{
			Lamp *lamp = new Lamp;
			light->m_lamps[j] = lamp;
			Dummy *dummy = FindRequiredDummy(m_dummies, flares[j + 1].GetString("Orientation"));
			Matrix matrix = dummy->m_matrix;
			matrix.Orthonormalize();
			lamp->m_matrix = matrix;
			Vector4 mapping = flares[j + 1].GetVector4("Mapping");
			lamp->m_mapping.x = mapping.x;
			lamp->m_mapping.y = mapping.y;
			lamp->m_mapping.z = mapping.z;
			lamp->m_mapping.w = mapping.w;
			Vector2 size = flares[j + 1].GetVector2("Size");
			lamp->m_size = size;
			lamp->m_radius = sqrtf(size.y * size.y * 0.25f + size.x * size.x * 0.25f);
			lamp->m_sharpness = flares[j + 1].GetFloat("Sharpness");
			float maxAlpha = flares[j + 1].GetFloat("MaxAlpha");
			float minAlpha = flares[j + 1].GetFloat("MinAlpha");
			lamp->m_minAlpha = minAlpha;
			lamp->m_maxAlpha = maxAlpha;
			float x = lamp->m_size.x * 0.5f;
			float y = lamp->m_size.y * 0.5f;
			lamp->m_corners[0].x = x;
			lamp->m_corners[0].y = y;
			lamp->m_corners[0].z = 0.0f;
			lamp->m_corners[1].x = -x;
			lamp->m_corners[1].y = y;
			lamp->m_corners[1].z = 0.0f;
			lamp->m_corners[2].x = -x;
			lamp->m_corners[2].y = -y;
			lamp->m_corners[2].z = 0.0f;
			lamp->m_corners[3].x = x;
			lamp->m_corners[3].y = -y;
			lamp->m_corners[3].z = 0.0f;
			light->m_types[j] = flares[j + 1].GetInt("Toggle");
		}
		m_lights.Add(light);
	}
}

// FUNCTION: FLATOUT 0x004235b0
// name: inferred - sets textures, shaders and brightness of all lights from the brake and the gear
void Car::UpdateLights()
{
	float brakeBrightness = m_brake > 0.5f ? 1.0f : 0.0f;
	float reverseBrightness = m_performance.m_gearbox.m_gear == -1 ? 1.0f : 0.0f;
	bool isBraking = m_brake > 0.5f;
	bool isReversing = m_performance.m_gearbox.m_gear == -1;
	Shader *litShader = g_renderDevice->GetShader(10);
	Shader *shader = g_renderDevice->GetShader(14);
	CarLight **i = m_lights.Begin();
	CarLight **end = m_lights.End();
	for (; i != end; i++)
	{
		CarLight *light = *i;
		if (light->m_isWorking && m_flags & 0x40)
		{
			light->m_material->m_shader = litShader;
			light->m_material->m_texture = light->m_texture;
			bool isLit = false;
			for (int j = 0; j < light->m_numLamps; j++)
			{
				switch (light->m_types[j])
				{
				case LAMP_ALWAYS:
					light->m_lamps[j]->m_brightness = 1.0f;
					break;
				case LAMP_BRAKE:
					light->m_lamps[j]->m_brightness = brakeBrightness;
					isLit = isBraking;
					break;
				case LAMP_REVERSE:
					light->m_lamps[j]->m_brightness = reverseBrightness;
					isLit = isReversing;
					break;
				}
			}
			if (isLit)
				light->m_material->m_unk8 = m_litTexture;
			else
				light->m_material->m_unk8 = m_lightTexture;
		}
		else
		{
			light->m_material->m_texture = light->m_isWorking ? light->m_texture : light->m_brokenTexture;
			light->m_material->m_unk8 = 0;
			light->m_material->m_shader = shader;
			for (int j = 0; j < light->m_numLamps; j++)
				light->m_lamps[j]->m_brightness = 0.0f;
		}
	}
}

// FUNCTION: FLATOUT 0x004c2c80
// name: inferred - draws the shine of the lamps of all cars, stronger the straighter a lamp points to the view
void DrawLamps(const CameraView *view)
{
	SpriteVertex vertices[MAX_LAMPS_DRAWN * 4];
	if (g_lamps.IsEmpty())
		return;
	int count = g_lamps.GetCount();
	int numDrawn = 0;
	for (int i = 0; i < count; i++)
	{
		const Lamp *lamp = g_lamps.Begin()[i];
		Matrix matrix;
		matrix.SetProduct(lamp->m_matrix, lamp->m_parent->m_worldMatrix);
		Vector3 direction(matrix.m[3][0] - view->m_worldMatrix.m[3][0], matrix.m[3][1] - view->m_worldMatrix.m[3][1],
			matrix.m[3][2] - view->m_worldMatrix.m[3][2]);
		if (direction.Dot(*(const Vector3 *)view->m_worldMatrix.m[2]) <= view->m_nearClipping)
			continue;
		float scale = 1.0f / direction.Length();
		direction *= scale;
		float cosine = ((const Vector3 *)matrix.m[2])->Dot(Vector3(-direction.x, -direction.y, -direction.z));
		if (cosine <= 0.0f)
			continue;
		float power = FastPower(cosine, lamp->m_sharpness);
		int shade = (int)(((lamp->m_maxAlpha - lamp->m_minAlpha) * power + lamp->m_minAlpha) * lamp->m_brightness * 255.0f);
		if (!shade)
			continue;
		if (shade > 255)
			shade = 255;
		DWORD color = (((((0xFF << 8) | (shade & 0xFF)) << 8) | (shade & 0xFF)) << 8) | (shade & 0xFF);
		TransformPoint(vertices[numDrawn * 4].m_position, lamp->m_corners[0], matrix);
		TransformPoint(vertices[numDrawn * 4 + 1].m_position, lamp->m_corners[1], matrix);
		TransformPoint(vertices[numDrawn * 4 + 2].m_position, lamp->m_corners[2], matrix);
		TransformPoint(vertices[numDrawn * 4 + 3].m_position, lamp->m_corners[3], matrix);
		vertices[numDrawn * 4].m_color = color;
		vertices[numDrawn * 4 + 1].m_color = color;
		vertices[numDrawn * 4 + 2].m_color = color;
		vertices[numDrawn * 4 + 3].m_color = color;
		vertices[numDrawn * 4].m_u = lamp->m_mapping.x;
		vertices[numDrawn * 4].m_v = lamp->m_mapping.y;
		vertices[numDrawn * 4 + 1].m_u = lamp->m_mapping.z;
		vertices[numDrawn * 4 + 1].m_v = lamp->m_mapping.y;
		vertices[numDrawn * 4 + 2].m_u = lamp->m_mapping.z;
		vertices[numDrawn * 4 + 2].m_v = lamp->m_mapping.w;
		vertices[numDrawn * 4 + 3].m_u = lamp->m_mapping.x;
		vertices[numDrawn * 4 + 3].m_v = lamp->m_mapping.w;
		numDrawn++;
	}
	if (!numDrawn)
		return;

	RenderDevice *device = g_renderDevice;
	g_lampDrawCall.m_material = &g_lampMaterial;
	g_lampDrawCall.m_numPrimitives = numDrawn * 2;
	g_lampDrawCall.m_numVertices = numDrawn * 4;
	g_lampDrawCall.m_numIndices = numDrawn * 6;
	g_lampDrawCall.m_indexBuffer = device->GetQuadIndices();
	g_lampDrawCall.m_vertexBuffer = device->GetDynamicVertexBuffer(g_lampDrawCall.m_format, g_lampDrawCall.m_vertexSize);
	int size = g_lampDrawCall.m_numVertices * sizeof(SpriteVertex);
	if (!g_lampDrawCall.m_vertexBuffer)
		return;
	void *memory = g_lampDrawCall.m_vertexBuffer->Lock(size);
	if (!memory)
		return;
	memcpy(memory, vertices, size);
	g_lampDrawCall.m_firstVertex = g_lampDrawCall.m_vertexBuffer->m_firstVertex;
	g_lampDrawCall.m_unk20 = 0;
	g_lampDrawCall.m_vertexBuffer->Unlock();
	device = g_renderDevice;
	device->ResetWorldMatrix();
	int numPasses = device->BeginMaterial(&g_lampMaterial);
	for (int pass = 0; pass < numPasses; pass++)
	{
		device->BeginPass(pass);
		device->Draw(&g_lampDrawCall, 0);
	}
	device->EndMaterial();
}
