// File name: inferred, see Shader.h.
#include "Shader.h"
#include "DeviceTexture.h"
#include "FloatToInt.h"
#include <string.h>

int g_alphaTest;
int g_alphaReference;
int g_alphaBlend;
int g_sourceBlend;
int g_destinationBlend;
int g_depthWrite;
int g_cullMode;
int g_depthFunction;
int g_alphaFunction;
int g_materialFlags;
unsigned int g_textureFactor;
Vector4 g_unk6C49A0;
Vector4 g_vertexConstants[96];
Vector4 g_pixelConstants[8];
int g_hasPixelShaders;

BlendMode g_blendModes[8] =
{
	{ D3DBLEND_ONE, D3DBLEND_ZERO },
	{ D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA },
	{ D3DBLEND_ONE, D3DBLEND_ONE },
	{ D3DBLEND_SRCALPHA, D3DBLEND_ONE },
	{ D3DBLEND_ZERO, D3DBLEND_SRCALPHA },
	{ D3DBLEND_ZERO, D3DBLEND_SRCCOLOR },
	{ D3DBLEND_ZERO, D3DBLEND_INVSRCALPHA },
	{ D3DBLEND_ONE, D3DBLEND_INVSRCALPHA }
};

D3DVERTEXELEMENT9 g_posElements[2] =
{
	{ 0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0 },
	D3DDECL_END()
};

D3DVERTEXELEMENT9 g_posColorElements[3] =
{
	{ 0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0 },
	{ 0, 12, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0 },
	D3DDECL_END()
};

D3DVERTEXELEMENT9 g_posTex2Elements[4] =
{
	{ 0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0 },
	{ 0, 12, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0 },
	{ 0, 20, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1 },
	D3DDECL_END()
};

D3DVERTEXELEMENT9 g_posColorTex1Elements[4] =
{
	{ 0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0 },
	{ 0, 12, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0 },
	{ 0, 16, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0 },
	D3DDECL_END()
};

D3DVERTEXELEMENT9 g_posNormColorTex1Elements[5] =
{
	{ 0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0 },
	{ 0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0 },
	{ 0, 24, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0 },
	{ 0, 28, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0 },
	D3DDECL_END()
};

D3DVERTEXELEMENT9 g_posNormTex1Elements[4] =
{
	{ 0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0 },
	{ 0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0 },
	{ 0, 24, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0 },
	D3DDECL_END()
};

D3DVERTEXELEMENT9 g_posNormTex2Elements[5] =
{
	{ 0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0 },
	{ 0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0 },
	{ 0, 24, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0 },
	{ 0, 32, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1 },
	D3DDECL_END()
};

D3DVERTEXELEMENT9 g_posprojTex1Elements[3] =
{
	{ 0, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITIONT, 0 },
	{ 0, 16, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0 },
	D3DDECL_END()
};

const VertexFormat g_vertexFormats[9] =
{
	{ "Pos", g_posElements, 12 },
	{ "PosColor", g_posColorElements, 16 },
	{ "PosTex2", g_posTex2Elements, 28 },
	{ "PosColorTex1", g_posColorTex1Elements, 24 },
	{ "PosNormColorTex1", g_posNormColorTex1Elements, 36 },
	{ "PosNormTex1", g_posNormTex1Elements, 32 },
	{ "PosNormTex2", g_posNormTex2Elements, 40 },
	{ "PosprojTex1", g_posprojTex1Elements, 24 },
	{ NULL, NULL, 0 }
};

// FUNCTION: FLATOUT 0x00508e80
// name: inferred - looks up the parameters of the effect and the format of its vertices
Shader::Shader(ID3DXEffect *effect, const char *name, int priority)
{
	m_type = "Default";
	m_name = name;
	m_priority = priority;
	m_effect = effect;
	m_texture0 = NULL;
	m_texture1 = NULL;
	m_texture2 = NULL;
	m_texture3 = NULL;
	m_pass = -1;
	m_texture0Handle = effect->GetParameterByName(NULL, "Tex0");
	m_texture1Handle = effect->GetParameterByName(NULL, "Tex1");
	m_texture2Handle = effect->GetParameterByName(NULL, "Tex2");
	m_texture3Handle = effect->GetParameterByName(NULL, "Tex3");
	m_cubeMatrixHandle = effect->GetParameterByName(NULL, "mCub");
	m_unk7C = effect->GetParameterByName(NULL, "dFac");
	m_diffuseHandle = effect->GetParameterByName(NULL, "vDif");
	m_parameters = 0;
	if (m_texture0Handle)
		m_parameters |= SHADER_TEXTURE0;
	if (m_texture1Handle)
		m_parameters |= SHADER_TEXTURE1;
	if (m_texture2Handle)
		m_parameters |= SHADER_TEXTURE2;
	if (m_texture3Handle)
		m_parameters |= SHADER_TEXTURE3;
	if (m_cubeMatrixHandle)
		m_parameters |= SHADER_CUBE_MATRIX;
	if (m_unk7C)
		m_parameters |= SHADER_UNK20;
	if (m_diffuseHandle)
		m_parameters |= SHADER_DIFFUSE;
	m_declaration = NULL;
	m_vertexSize = 0;
	const char *format = NULL;
	m_effect->GetString("inputStreamFormat", &format);
	if (format)
	{
		int index = -1;
		for (int i = 0; i < 9; i++)
		{
			if (strcmp(format, g_vertexFormats[i].m_name) == 0)
			{
				index = i;
				break;
			}
		}
		if (index != -1)
		{
			m_vertexSize = g_vertexFormats[index].m_vertexSize;
			g_direct3DDevice->CreateVertexDeclaration(g_vertexFormats[index].m_elements, &m_declaration);
		}
	}
}

// FUNCTION: FLATOUT 0x005090a0
// name: inferred - releases the declaration and the effect
Shader::~Shader()
{
	if (m_declaration)
		m_declaration->Release();
	if (m_effect)
		m_effect->Release();
}

// FUNCTION: FLATOUT 0x00509120
// name: inferred - render states of the material
void Shader::SetStates(Material *material)
{
	int alphaTest = material->m_flags & 0x40;
	int alphaBlend = 0;
	if (material->m_unk14)
	{
		int source = g_blendModes[material->m_unk14].m_source;
		int destination = g_blendModes[material->m_unk14].m_destination;
		alphaBlend = 1;
		ChangeRenderState(D3DRS_SRCBLEND, source, g_sourceBlend);
		ChangeRenderState(D3DRS_DESTBLEND, destination, g_destinationBlend);
	}
	ChangeRenderState(D3DRS_ALPHATESTENABLE, alphaTest, g_alphaTest);
	if (alphaTest)
		ChangeRenderState(D3DRS_ALPHAREF, material->m_unk18, g_alphaReference);
	ChangeRenderState(D3DRS_ALPHABLENDENABLE, alphaBlend, g_alphaBlend);
	if (material->m_flags & 0x80)
	{
		if (material->m_unk64 != g_textureFactor)
		{
			g_textureFactor = material->m_unk64;
			if (g_hasPixelShaders)
			{
				Vector4 color;
				color.x = ((g_textureFactor >> 16) & 0xFF) * (1.0f / 255.0f);
				color.y = ((g_textureFactor >> 8) & 0xFF) * (1.0f / 255.0f);
				color.z = (g_textureFactor & 0xFF) * (1.0f / 255.0f);
				color.w = (g_textureFactor >> 24) * (1.0f / 255.0f);
				g_direct3DDevice->SetPixelShaderConstantF(6, &color.x, 1);
			}
			else
				g_direct3DDevice->SetRenderState(D3DRS_TEXTUREFACTOR, g_textureFactor);
		}
	}
	if (material->m_flags & 2)
		ChangeRenderState(D3DRS_ZWRITEENABLE, 0, g_depthWrite);
	else
		UpdateRenderState(D3DRS_ZWRITEENABLE, g_depthWrite, g_unk6C4950);
	UpdateRenderState(D3DRS_ZFUNC, g_depthFunction, g_unk6C4958);
	ChangeRenderState(D3DRS_CULLMODE, (material->m_flags & 1) ? D3DCULL_NONE : g_unk6C4954, g_cullMode);
	unsigned int flags = material->m_flags;
	unsigned int address = flags & 0x3C;
	unsigned int oldAddress = g_materialFlags & 0x3C;
	if (address != oldAddress)
	{
		if ((address & 4) != (oldAddress & 4))
			g_direct3DDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, ((address & 4) | 2) >> 1);
		if ((address & 8) != (oldAddress & 8))
			g_direct3DDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, ((address & 8) | 4) >> 2);
		if ((address & 0x10) != (oldAddress & 0x10))
			g_direct3DDevice->SetSamplerState(1, D3DSAMP_ADDRESSU, ((address & 0x10) | 8) >> 3);
		if ((address & 0x20) != (oldAddress & 0x20))
			g_direct3DDevice->SetSamplerState(1, D3DSAMP_ADDRESSV, ((address & 0x20) | 0x10) >> 4);
	}
	g_materialFlags = flags;
	g_unk6C493C = (int)material;
	g_shader = this;
}

// FUNCTION: FLATOUT 0x00509450
// name: inferred - gives the values of the material to the effect
void Shader::SetParameters(Material *material)
{
	DeviceTexture *deviceTexture0 = (DeviceTexture *)material->m_texture;
	DeviceTexture *deviceTexture1 = (DeviceTexture *)material->m_unk4;
	DeviceTexture *deviceTexture2 = (DeviceTexture *)material->m_unk8;
	DeviceTexture *deviceTexture3 = (DeviceTexture *)material->m_unkC;
	IDirect3DBaseTexture9 *texture0 = NULL;
	IDirect3DBaseTexture9 *texture1 = NULL;
	IDirect3DBaseTexture9 *texture2 = NULL;
	IDirect3DBaseTexture9 *texture3 = NULL;
	if (deviceTexture0)
		texture0 = deviceTexture0->m_texture;
	if (deviceTexture1)
		texture1 = deviceTexture1->m_texture;
	if (deviceTexture2)
		texture2 = deviceTexture2->m_texture;
	if (deviceTexture3)
		texture3 = deviceTexture3->m_texture;
	if (texture0 != m_texture0 && (m_parameters & SHADER_TEXTURE0))
		m_effect->SetTexture(m_texture0Handle, texture0);
	if (texture1 != m_texture1 && (m_parameters & SHADER_TEXTURE1))
		m_effect->SetTexture(m_texture1Handle, texture1);
	if (texture2 != m_texture2 && (m_parameters & SHADER_TEXTURE2))
		m_effect->SetTexture(m_texture2Handle, texture2);
	if (texture3 != m_texture3 && (m_parameters & SHADER_TEXTURE3))
		m_effect->SetTexture(m_texture3Handle, texture3);
	if (m_parameters & SHADER_CUBE_MATRIX)
	{
		Matrix matrix = g_unk6C5130;
		matrix.m[3][0] = matrix.m[3][1] = matrix.m[3][2] = 0.0f;
		m_effect->SetMatrix(m_cubeMatrixHandle, (const D3DXMATRIX *)&matrix);
	}
	if (m_parameters & SHADER_UNK20)
		m_effect->SetInt(m_unk7C, material->m_unk64);
	if (m_parameters & SHADER_DIFFUSE)
		m_effect->SetVector(m_diffuseHandle, (const D3DXVECTOR4 *)&material->m_unk20);
	m_texture0 = texture0;
	m_texture1 = texture1;
	m_texture2 = texture2;
	m_texture3 = texture3;
	SetDeclaration();
}

// FUNCTION: FLATOUT 0x00509600
// name: inferred - vertices and indices in memory go through the dynamic buffers
void Shader::DrawBuffers(DrawCall *call)
{
	if (!call)
		return;
	int firstVertex = call->m_firstVertex;
	int minVertex = call->m_unk20;
	int firstIndex = call->m_firstIndex;
	VertexBuffer *buffer = call->m_vertexBuffer;
	if (!buffer)
	{
		int vertexSize = call->m_vertexSize;
		buffer = g_renderDevice->GetDynamicVertexBuffer(call->m_format, vertexSize);
		if (!buffer)
			return;
		int size = call->m_numVertices * vertexSize;
		void *vertices = buffer->Lock(size);
		if (!vertices)
			return;
		g_copyMemory(vertices, call->m_memory, size);
		firstVertex = buffer->m_firstVertex;
		call->m_unk8 &= ~0x4000;
		buffer->Unlock();
	}
	else if (call->m_memory && (call->m_unk8 & 0x4000))
	{
		int size = call->m_numVertices * call->m_vertexSize;
		void *vertices = buffer->Lock((minVertex + firstVertex) * call->m_vertexSize, size, 0);
		if (vertices)
		{
			g_copyMemory(vertices, call->m_memory, size);
			buffer->Unlock();
			call->m_unk8 &= ~0x4000;
		}
	}
	if (call->m_numIndices == 0)
	{
		int stride = buffer->m_vertexSize;
		IDirect3DVertexBuffer9 *source = buffer->m_buffer;
		if (source != g_streamSource || stride != g_streamStride)
			g_direct3DDevice->SetStreamSource(0, source, 0, stride);
		g_streamSource = source;
		g_streamStride = stride;
		g_direct3DDevice->DrawPrimitive(call->m_primitiveType, firstVertex, call->m_numPrimitives);
	}
	else
	{
		IndexBuffer *indexBuffer = call->m_indexBuffer;
		if (!indexBuffer)
		{
			int size = call->m_numIndices * sizeof(unsigned short);
			indexBuffer = g_dynamicIndices;
			void *indices = g_dynamicIndices->Lock(size);
			if (!indices)
				return;
			g_copyMemory(indices, call->m_indices, size);
			firstIndex = g_dynamicIndices->m_firstIndex;
			g_dynamicIndices->Unlock();
		}
		int stride = buffer->m_vertexSize;
		IDirect3DVertexBuffer9 *source = buffer->m_buffer;
		if (source != g_streamSource || stride != g_streamStride)
			g_direct3DDevice->SetStreamSource(0, source, 0, stride);
		g_streamSource = source;
		g_streamStride = stride;
		IDirect3DIndexBuffer9 *indices = indexBuffer->m_buffer;
		if (g_indices != indices)
			g_direct3DDevice->SetIndices(indices);
		g_indices = indices;
		g_direct3DDevice->DrawIndexedPrimitive(call->m_primitiveType, firstVertex, call->m_unk20, call->m_numVertices, firstIndex, call->m_numPrimitives);
	}
}
