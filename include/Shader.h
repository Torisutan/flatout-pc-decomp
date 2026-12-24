// Effects that draw the materials.
// File name: inferred (function tables 0x667a50, 0x667c28, 0x667c3c, 0x667c50 and 0x667c64, functions 0x508e80 to 0x509810 and 0x50d4c0 to 0x50de50).
#ifndef SHADER_H
#define SHADER_H

#include <windows.h>
#include <d3d9.h>
#include <d3dx9.h>
#include "GameString.h"
#include "RefCounted.h"
#include "RenderDevice.h"
#include "VectorMath.h"

// name: inferred - which values of the material the effect has parameters for, see 0x508e80
enum
{
	SHADER_TEXTURE0 = 1,
	SHADER_TEXTURE1 = 2,
	SHADER_TEXTURE2 = 4,
	SHADER_TEXTURE3 = 8,
	SHADER_CUBE_MATRIX = 0x10,
	SHADER_UNK20 = 0x20,
	SHADER_DIFFUSE = 0x40
};

// VTABLE: FLATOUT 0x00667a50
// INSTANCE: FLATOUT 0x00509810 ??_GShader@@UAEPAXI@Z
// name: inferred - effect of a material
class Shader : public RefCounted
{
public:
	Shader(ID3DXEffect *effect, const char *name, int priority);
	virtual ~Shader();
	virtual int Begin(Material *material);
	virtual void BeginPass(int pass);
	virtual void End();
	virtual void Draw(DrawCall *call, unsigned int color);

	void SetStates(Material *material);
	void SetParameters(Material *material);
	void DrawBuffers(DrawCall *call);
	void SetLight(unsigned int color);	// 0x0050d9a0
	void SetTransform();				// 0x005075f0

	// name: inferred - both expanded in 0x508d80 and 0x508dd0
	void OnLostDevice()
	{
		if (m_effect)
			m_effect->OnLostDevice();
	}
	void OnResetDevice()
	{
		if (m_effect)
			m_effect->OnResetDevice();
	}
	// name: inferred - expanded in 0x509450 and 0x50d660
	void SetDeclaration();
	// name: inferred - both expanded in 0x50d580, 0x50d720, 0x50d8f0 and 0x50de50
	void UpdateTransform();
	void UpdateStates();

	int m_priority;			// +0x08, "Priority" in the list of shaders
	int m_unkC[3];			// +0x0C
	String m_type;			// +0x18, "Default", "Dynamic" and so on
	String m_name;			// +0x34
	int m_parameters;		// +0x50, SHADER_...
	ID3DXEffect *m_effect;	// +0x54
	IDirect3DBaseTexture9 *m_texture0;	// +0x58, the textures that the effect has now
	IDirect3DBaseTexture9 *m_texture1;	// +0x5C
	IDirect3DBaseTexture9 *m_texture2;	// +0x60
	IDirect3DBaseTexture9 *m_texture3;	// +0x64
	D3DXHANDLE m_texture0Handle;	// +0x68
	D3DXHANDLE m_texture1Handle;	// +0x6C
	D3DXHANDLE m_texture2Handle;	// +0x70
	D3DXHANDLE m_texture3Handle;	// +0x74
	D3DXHANDLE m_cubeMatrixHandle;	// +0x78
	D3DXHANDLE m_unk7C;				// +0x7C, "dFac"
	D3DXHANDLE m_diffuseHandle;		// +0x80
	IDirect3DVertexDeclaration9 *m_declaration;	// +0x84
	int m_vertexSize;		// +0x88
	int m_pass;				// +0x8C, -1: none
};

// VTABLE: FLATOUT 0x00667c28
// INSTANCE: FLATOUT 0x0050d4c0 ??_GDynamicShader@@UAEPAXI@Z
// name: string - "Dynamic", light and world matrix of its own for every object
class DynamicShader : public Shader
{
public:
	DynamicShader(ID3DXEffect *effect, const char *name, int priority) : Shader(effect, name, priority) { m_type = "Dynamic"; }
	virtual ~DynamicShader() {}	// evidence: the exe stores the table of this class first, as only a declared destructor does
	virtual int Begin(Material *material);
	virtual void Draw(DrawCall *call, unsigned int color);
};

// VTABLE: FLATOUT 0x00667c3c
// INSTANCE: FLATOUT 0x0050d630 ??_GCustomColorShader@@UAEPAXI@Z
// name: string - "CustomColor", constant 32 of the vertex shader is the colour of the object
class CustomColorShader : public Shader
{
public:
	CustomColorShader(ID3DXEffect *effect, const char *name, int priority) : Shader(effect, name, priority) { m_type = "CustomColor"; }
	virtual ~CustomColorShader() {}	// evidence: the exe stores the table of this class first, as only a declared destructor does
	virtual int Begin(Material *material);
	virtual void Draw(DrawCall *call, unsigned int color);
};

// VTABLE: FLATOUT 0x00667c50
// INSTANCE: FLATOUT 0x0050d850 ??_GSkinnedShader@@UAEPAXI@Z
// name: string - "Skinned", with the matrices of the bones
class SkinnedShader : public Shader
{
public:
	SkinnedShader(ID3DXEffect *effect, const char *name, int priority) : Shader(effect, name, priority) { m_type = "Skinned"; }
	virtual ~SkinnedShader() {}	// evidence: the exe stores the table of this class first, as only a declared destructor does
	virtual void Draw(DrawCall *call, unsigned int color);
};

// VTABLE: FLATOUT 0x00667c64
// INSTANCE: FLATOUT 0x0050ddb0 ??_GWaterShader@@UAEPAXI@Z
// name: string - "Water", moves its textures
class WaterShader : public Shader
{
public:
	WaterShader(ID3DXEffect *effect, const char *name, int priority);
	virtual ~WaterShader() {}	// evidence: the exe stores the table of this class first, as only a declared destructor does
	virtual int Begin(Material *material);
};

// name: inferred - a value of "inputStreamFormat" and what it means
struct VertexFormat
{
	const char *m_name;						// +0x00
	const D3DVERTEXELEMENT9 *m_elements;	// +0x04
	int m_vertexSize;						// +0x08
};

// name: inferred - factors for Material::m_unk14
struct BlendMode
{
	int m_source;		// +0x00
	int m_destination;	// +0x04
};

extern const VertexFormat g_vertexFormats[9];	// 0x0065d3b8
extern BlendMode g_blendModes[8];			// 0x00694940
extern D3DVERTEXELEMENT9 g_posElements[2];	// 0x00694980
extern D3DVERTEXELEMENT9 g_posColorElements[3];	// 0x00694990
extern D3DVERTEXELEMENT9 g_posTex2Elements[4];	// 0x006949a8
extern D3DVERTEXELEMENT9 g_posColorTex1Elements[4];	// 0x006949c8
extern D3DVERTEXELEMENT9 g_posNormColorTex1Elements[5];	// 0x006949e8
extern D3DVERTEXELEMENT9 g_posNormTex1Elements[4];	// 0x00694a10
extern D3DVERTEXELEMENT9 g_posNormTex2Elements[5];	// 0x00694a30
extern D3DVERTEXELEMENT9 g_posprojTex1Elements[3];	// 0x00694a58

// the render states that the device has now
extern int g_alphaTest;			// 0x006c4904
extern int g_alphaReference;	// 0x006c4908
extern int g_alphaBlend;		// 0x006c490c
extern int g_sourceBlend;		// 0x006c4910
extern int g_destinationBlend;	// 0x006c4914
extern int g_depthWrite;		// 0x006c4918
extern int g_cullMode;			// 0x006c491c
extern int g_depthFunction;		// 0x006c4920
extern int g_alphaFunction;		// 0x006c4924
extern int g_materialFlags;		// 0x006c4928, flags of the last material
extern unsigned int g_textureFactor;	// 0x006c4940

extern Vector4 g_unk6C49A0;		// 0x006c49a0, the alpha value of an object scales it
extern Vector4 g_vertexConstants[96];	// 0x006c49e0, for the vertex shaders
extern Vector4 g_pixelConstants[8];		// 0x006c4fe0, for the pixel shaders
extern int g_hasPixelShaders;	// 0x006c5060
extern unsigned int g_shaderLight;		// 0x006c506c, the last value given to 0x50d9a0
extern unsigned int g_customColor;		// 0x006c0128
extern Vector4 g_waterConstants[3];		// 0x006c51f0

// name: inferred - only when the value changes, expanded in 0x509120, 0x50d580, 0x50d720, 0x50d8f0 and 0x50de50
inline void ChangeRenderState(D3DRENDERSTATETYPE state, int value, int &current)
{
	if (value != current)
	{
		current = value;
		g_direct3DDevice->SetRenderState(state, value);
	}
}

// name: inferred - the value that RenderDevice::SetState has stored for later
inline void UpdateRenderState(D3DRENDERSTATETYPE state, int &current, const int &wanted)
{
	if (current != wanted)
	{
		current = wanted;
		g_direct3DDevice->SetRenderState(state, wanted);
	}
}

inline void Shader::SetDeclaration()
{
	if (g_vertexDeclaration != m_declaration)
	{
		g_direct3DDevice->SetVertexDeclaration(m_declaration);
		g_vertexDeclaration = m_declaration;
		g_unk6C010C = m_vertexSize;
	}
}

// FUNCTION: FLATOUT 0x0050d880
// name: inferred - states and parameters of the material, returns the number of passes
inline int Shader::Begin(Material *material)
{
	SetStates(material);
	SetParameters(material);
	UINT numPasses = 0;
	m_effect->Begin(&numPasses, D3DXFX_DONOTSAVESHADERSTATE);
	return numPasses;
}

// FUNCTION: FLATOUT 0x0050d540
// name: inferred - ends the pass before it
inline void Shader::BeginPass(int pass)
{
	if (m_pass != -1)
		m_effect->EndPass();
	m_effect->BeginPass(pass);
	m_pass = pass;
}

// FUNCTION: FLATOUT 0x0050d8c0
// name: inferred - ends the pass and the effect
inline void Shader::End()
{
	if (m_pass != -1)
	{
		m_effect->EndPass();
		m_pass = -1;
	}
	m_effect->End();
}

// the matrices of the object
inline void Shader::UpdateTransform()
{
	if (g_transformChanged)
		SetTransform();
}

// the states that a caller can change between two calls
inline void Shader::UpdateStates()
{
	if (g_alphaFunction != g_unk6C495C)
	{
		g_alphaFunction = g_unk6C495C;
		g_direct3DDevice->SetRenderState(D3DRS_ALPHAFUNC, g_unk6C495C);
	}
	if (g_depthFunction != g_unk6C4958)
	{
		g_depthFunction = g_unk6C4958;
		g_direct3DDevice->SetRenderState(D3DRS_ZFUNC, g_unk6C4958);
	}
}

// FUNCTION: FLATOUT 0x0050de50
// name: inferred - the light and the colour do not matter
inline void Shader::Draw(DrawCall *call, unsigned int color)
{
	UpdateTransform();
	UpdateStates();
	DrawBuffers(call);
}

#endif
