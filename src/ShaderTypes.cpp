// File name: inferred (0x50d4c0 to 0x50de50, far behind the functions of the base class in Shader.cpp).
#include "Shader.h"
#include "File.h"
#include "LuaTable.h"
#include <string.h>

unsigned int g_shaderLight;
unsigned int g_customColor;
Vector4 g_waterConstants[3];

// FUNCTION: FLATOUT 0x0050d4f0
// name: inferred - the world matrix has to be set again
int DynamicShader::Begin(Material *material)
{
	g_transformChanged = 1;
	return Shader::Begin(material);
}

// FUNCTION: FLATOUT 0x0050d580
// name: inferred - with the light of the object
void DynamicShader::Draw(DrawCall *call, unsigned int color)
{
	if (call->m_bones)
		g_direct3DDevice->SetVertexShaderConstantF(32, (const float *)call->m_bones, 1);
	unsigned int light = color & 0xFFFF0000;
	if (g_lightChanged || light != g_shaderLight)
		SetLight(light);
	UpdateTransform();
	UpdateStates();
	DrawBuffers(call);
}

// FUNCTION: FLATOUT 0x0050d660
// name: inferred - starts with white
int CustomColorShader::Begin(Material *material)
{
	SetDeclaration();
	int numPasses = Shader::Begin(material);
	g_customColor = 0xFFFFFFFF;
	Vector4 &color = g_vertexConstants[32];
	color.x = color.y = color.z = 1.0f;
	color.w = 1.0f;
	g_direct3DDevice->SetVertexShaderConstantF(32, &color.x, 1);
	return numPasses;
}

// FUNCTION: FLATOUT 0x0050d720
// name: inferred - with the colour of the object
void CustomColorShader::Draw(DrawCall *call, unsigned int color)
{
	if (color != g_customColor)
	{
		g_customColor = color;
		Vector4 &constant = g_vertexConstants[32];
		constant.z = (color & 0xFF) * (1.0f / 255.0f);
		constant.y = ((color >> 8) & 0xFF) * (1.0f / 255.0f);
		constant.x = ((color >> 16) & 0xFF) * (1.0f / 255.0f);
		constant.w = (color >> 24) * (1.0f / 255.0f);
		g_direct3DDevice->SetVertexShaderConstantF(32, &constant.x, 1);
	}
	UpdateTransform();
	UpdateStates();
	DrawBuffers(call);
}

// FUNCTION: FLATOUT 0x0050d8f0
// name: inferred - with the light and the bones of the object
void SkinnedShader::Draw(DrawCall *call, unsigned int color)
{
	g_renderDevice->SetBones(call->m_bones->m_count, call->m_bones->m_matrices);
	unsigned int light = color & 0xFFFF0000;
	if (g_lightChanged || light != g_shaderLight)
		SetLight(light);
	UpdateTransform();
	UpdateStates();
	DrawBuffers(call);
}

// FUNCTION: FLATOUT 0x0050d9a0
// name: inferred - the third byte of the colour goes from one light to the other, the fourth scales the direct light
void Shader::SetLight(unsigned int color)
{
	unsigned int mix = (color >> 16) & 0xFF;
	unsigned int brightness = color >> 24;
	unsigned int oldMix = (g_shaderLight >> 16) & 0xFF;
	unsigned int oldBrightness = g_shaderLight >> 24;
	if (g_lightChanged)
	{
		oldMix = mix + 1;
		oldBrightness = brightness + 1;
	}
	if (oldMix != mix)
	{
		float factor = mix * (1.0f / 255.0f);
		g_vertexConstants[16].x = g_light[1].x;
		g_vertexConstants[16].y = g_light[1].y;
		g_vertexConstants[16].z = g_light[1].z;
		g_vertexConstants[16].w = 0.0f;
		g_vertexConstants[17].x = (g_light[0].x - g_light[1].x) * factor + g_light[1].x;
		g_vertexConstants[17].y = (g_light[0].y - g_light[1].y) * factor + g_light[1].y;
		g_vertexConstants[17].z = (g_light[0].z - g_light[1].z) * factor + g_light[1].z;
		g_vertexConstants[17].w = 0.0f;
		g_vertexConstants[18].x = (g_vertexConstants[17].x - g_light[1].x) * 0.5f;
		g_vertexConstants[18].y = (g_vertexConstants[17].y - g_light[1].y) * 0.5f;
		g_vertexConstants[18].z = (g_vertexConstants[17].z - g_light[1].z) * 0.5f;
		g_vertexConstants[18].w = 0.0f;
		g_vertexConstants[19].x = g_vertexConstants[18].x + g_light[1].x;
		g_vertexConstants[19].y = g_vertexConstants[18].y + g_light[1].y;
		g_vertexConstants[19].z = g_vertexConstants[18].z + g_light[1].z;
		g_vertexConstants[19].w = 0.0f;
	}
	if (oldBrightness != brightness)
	{
		Vector4 light = g_unk6C49A0;
		float factor = brightness * (0.8f / 255.0f) + 0.2f;
		light.x *= factor;
		light.y *= factor;
		light.z *= factor;
		light.w *= factor;
		g_vertexConstants[21].Set(light.x, light.y, light.z, light.w);
		g_pixelConstants[2].Set(light.x, light.y, light.z, light.w);
		if (g_hasPixelShaders)
			g_direct3DDevice->SetPixelShaderConstantF(2, &g_pixelConstants[2].x, 1);
	}
	g_direct3DDevice->SetVertexShaderConstantF(16, &g_vertexConstants[16].x, 6);
	g_shaderLight = color;
	g_lightChanged = 0;
}

// FUNCTION: FLATOUT 0x0050dc20
// name: inferred - reads the speed of the two textures
WaterShader::WaterShader(ID3DXEffect *effect, const char *name, int priority) : Shader(effect, name, priority)
{
	m_type = "Water";
	if (FileExists("data/global/water/water.bed", 0))
	{
		LuaState lua("water");
		lua.RunFile("data/global/water/water.bed", 0);
		g_waterConstants[0] = lua.GetVector4("WaterScroll_1");
		g_waterConstants[1] = lua.GetVector4("WaterScroll_2");
	}
	else
	{
		g_waterConstants[0].Set(0.05f, 0.05f, 0.05f, 0.05f);
		g_waterConstants[1].Set(0.04f, 0.04f, 0.317f, 0.0417f);
	}
	g_waterConstants[2].Set(0.5f, 0.5f, 0.5f, 0.5f);
}

// FUNCTION: FLATOUT 0x0050dde0
// name: inferred - the speed of the textures is in constants 64 to 66
int WaterShader::Begin(Material *material)
{
	int numPasses = Shader::Begin(material);
	memcpy(&g_vertexConstants[64], g_waterConstants, sizeof(g_waterConstants));
	g_direct3DDevice->SetVertexShaderConstantF(64, &g_vertexConstants[64].x, 3);
	return numPasses;
}
