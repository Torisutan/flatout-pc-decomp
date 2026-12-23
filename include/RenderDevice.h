// The object that draws, seen from the game.
// File name: inferred (0x504e93 stores its address in 0x6c0098).
#ifndef RENDERDEVICE_H
#define RENDERDEVICE_H

#include <windows.h>
#include <d3d9.h>
#include "Array.h"
#include "BlockList.h"
#include "Color.h"
#include "GameString.h"
#include "LineBatch.h"
#include "Material.h"
#include "VectorMath.h"

class VertexBuffer;
class IndexBuffer;

// name: inferred - a display mode of an adapter
struct DisplayMode
{
	virtual ~DisplayMode();	// deleted through its vtable in 0x504a40

	int m_width;			// +0x04
	int m_height;			// +0x08
	int m_colorDepth;		// +0x0C
	int m_multisampleTypes;	// +0x10, bit n for n samples
	int m_numRefreshRates;	// +0x14
	int m_refreshRates[1];	// +0x18, length not proven
};

// name: inferred - what slot 2 of the adapter returns
struct AdapterCaps
{
	unsigned int m_flags;	// +0x00, the shaders of shaderlib_pro.ini are used with bit 3, see 0x4384b0
	int m_unk4;				// +0x04
	unsigned int m_maxAnisotropy;	// +0x08
};

// name: inferred - a rectangle on the screen with one color, 0x4e2ee0 fills it, 0x5071b0 makes the four corners from it
struct Quad
{
	float m_left;			// +0x00
	float m_top;			// +0x04
	float m_right;			// +0x08
	float m_bottom;			// +0x0C
	float m_sourceLeft;		// +0x10
	float m_sourceTop;		// +0x14
	float m_sourceRight;	// +0x18
	float m_sourceBottom;	// +0x1C
	Color m_color;			// +0x20
};

enum
{
	CLEAR_COLOR = 1,			// name: inferred - flags of Clear, 0x504bd0
	CLEAR_DEPTH = 2,
	NUM_COUNTERS = 15,			// name: inferred - floats cleared in 0x504c50
	MAX_SPRITES = 256,			// name: inferred - 0x5071b0 draws the collected ones when there are so many
	NUM_SHADERS = 40,			// name: inferred - room between the two tables of 0x508d50 and 0x508d60
	NUM_SHADER_SETTINGS = 40,	// name: inferred - room up to +0x408
	SHADER_SPRITE = 15			// name: inferred - used in 0x5073b0 for a material without shader
};

// VTABLE: FLATOUT 0x00666eb0
// name: inferred - all functions of the device, only the destructor has a body
// INSTANCE: FLATOUT 0x004ef700 ??_GRenderInterface@@UAEPAXI@Z
class RenderInterface
{
public:
	virtual ~RenderInterface() {}
	virtual const char *GetName() = 0;
	virtual const AdapterCaps *GetCaps() = 0;
	virtual float GetCounter(int counter) = 0;
	virtual void ClearCounters() = 0;
	virtual int GetUnk6C00F4() = 0;
	virtual int GetUnk6C00F8() = 0;
	virtual void Close() = 0;	// after a failed Open too
	virtual int Present() = 0;
	virtual void GetAspectRatio(float *width, float *height) = 0;
	virtual void SetViewport(int x, int y, int width, int height, int unused) = 0;
	virtual void GetViewport(int *x, int *y, int *width, int *height) = 0;
	virtual void Unk30() = 0;
	virtual void Clear(Color color, float depth, int flags) = 0;
	virtual int BeginFrame(float time) = 0;
	virtual void EndFrame() = 0;
	virtual void Unk40() = 0;
	virtual void Unk44() = 0;
	virtual void SaveRenderTarget() = 0;
	virtual void RestoreRenderTarget() = 0;
	virtual void SetRenderTarget(Texture *target, Texture *depth, int face, int depthTest, int unused) = 0;
	virtual void Flush(int unused) = 0;
	virtual void DrawLines() = 0;
	virtual void SetTextureQuality(int quality) = 0;
	virtual void SetState(int state, int value) = 0;
	virtual int GetState(int state) = 0;
	virtual void Unk68() = 0;
	virtual int BeginMaterial(Material *material) = 0;
	virtual void EndMaterial() = 0;
	virtual void BeginPass(int pass) = 0;
	virtual void SetMaterial(Material *material) = 0;
	virtual void SetUnk6C4960(int value) = 0;
	virtual void Unk80() = 0;
	virtual void Unk84(int a) = 0;
	virtual void Unk88(void *camera, int unused) = 0;
	virtual void SetLight(const Vector4 &a, const Vector4 &b) = 0;
	virtual void SetUnk6C4B40(const Vector4 &value) = 0;
	virtual void ResetWorldMatrix() = 0;
	virtual void SetWorldMatrix(const Matrix &matrix) = 0;
	virtual void SetCameraMatrix(const Matrix &camera) = 0;
	virtual void UnkA0() = 0;
	virtual const Vector4 *GetUnk6C508C() = 0;
	virtual const Matrix *GetWorldMatrix() = 0;
	virtual const Matrix *GetUnk6C5170() = 0;
	virtual const Matrix *GetUnk6C5130() = 0;
	virtual const Matrix *GetProjection() = 0;
	virtual void Draw(DrawCall *call, int unused) = 0;
	virtual void AddLine(const Vector3 &from, const Vector3 &to, const DWORD &color) = 0;	// slot 48
	virtual void AddLine(const Vector3 &from, const DWORD &fromColor, const Vector3 &to, const DWORD &toColor) = 0;	// slot 47
	virtual void DrawVertices(const SpriteVertex *vertices) = 0;
	virtual void DrawQuad(const Quad &quad) = 0;
	virtual VertexBuffer *CreateVertexBuffer(int format, int vertexSize, int count, int a, int b) = 0;
	virtual IndexBuffer *CreateIndexBuffer(int count, int a, int b) = 0;
	virtual VertexBuffer *GetDynamicVertexBuffer(DWORD format, int vertexSize) = 0;
	virtual IndexBuffer *GetDynamicIndexBuffer() = 0;
	virtual IndexBuffer *GetQuadIndices() = 0;
	virtual void LoadShaders(const char *fileName, const char *directory) = 0;
	virtual Shader *GetShader(int shader) = 0;
	virtual int GetUnk2C8(int index) = 0;
	virtual int GetUnk2CC(int index) = 0;
	virtual Texture *LoadTexture(const char *name, int flags) = 0;
	virtual Texture *ReloadTexture(Texture *texture, const char *name, int flags) = 0;
	virtual Texture *LoadTextureFromMemory(Texture *texture, const void *data, unsigned int size, int flags) = 0;
	virtual void UnkFC() = 0;
	virtual void Unk100() = 0;
	virtual void Unk104() = 0;
	virtual Texture *CreateTexture(Texture *texture, unsigned int width, unsigned int height, int numLevels, int usage, int format, int pool,
		int flags) = 0;	// "DX9 custom" is the name of the new texture
	virtual void Unk10C() = 0;
	virtual void Unk110() = 0;
	virtual void Unk114() = 0;
	virtual void FitTextureSize(unsigned int *width, unsigned int *height, int a, int flags) = 0;	// to what the device can do
	virtual int FindTextureFormat(int format, int type, int a, int flags) = 0;	// the next best one the device has
	virtual void Unk120(int count, const int *values) {}	// 0x00448f60, 0x451ba0 passes four values
};

// VTABLE: FLATOUT 0x00667918
// INSTANCE: FLATOUT 0x00504a20 ??_GRenderDevice@@UAEPAXI@Z
// name: inferred - a graphics adapter drawn on with Direct3D 9, 0x418 bytes allocated in 0x504c70
class RenderDevice : public RenderInterface
{
public:
	RenderDevice();
	virtual ~RenderDevice();
	virtual const char *GetName();
	virtual const AdapterCaps *GetCaps();
	virtual float GetCounter(int counter);
	virtual void ClearCounters();
	virtual int GetUnk6C00F4();
	virtual int GetUnk6C00F8();
	virtual void Close();
	virtual int Present();	// 0x00505500
	virtual void GetAspectRatio(float *width, float *height);
	virtual void SetViewport(int x, int y, int width, int height, int unused);
	virtual void GetViewport(int *x, int *y, int *width, int *height);
	virtual void Unk30();	// 0x00506bd0
	virtual void Clear(Color color, float depth, int flags);
	virtual int BeginFrame(float time);
	virtual void EndFrame();
	virtual void Unk40();	// 0x00506f90
	virtual void Unk44();
	virtual void SaveRenderTarget();
	virtual void RestoreRenderTarget();
	virtual void SetRenderTarget(Texture *target, Texture *depth, int face, int depthTest, int unused);
	virtual void Flush(int unused);
	virtual void DrawLines();
	virtual void SetTextureQuality(int quality);
	virtual void SetState(int state, int value);	// 0x00506480
	virtual int GetState(int state);
	virtual void Unk68();	// 0x00506d30
	virtual int BeginMaterial(Material *material);
	virtual void EndMaterial();
	virtual void BeginPass(int pass);
	virtual void SetMaterial(Material *material);
	virtual void SetUnk6C4960(int value);
	virtual void Unk80();
	virtual void Unk84(int a);	// 0x005df660
	virtual void Unk88(void *camera, int unused);	// 0x00507460
	virtual void SetLight(const Vector4 &a, const Vector4 &b);
	virtual void SetUnk6C4B40(const Vector4 &value);
	virtual void ResetWorldMatrix();
	virtual void SetWorldMatrix(const Matrix &matrix);
	virtual void SetCameraMatrix(const Matrix &camera);	// 0x00507820
	virtual void UnkA0();	// 0x00507a00
	virtual const Vector4 *GetUnk6C508C();
	virtual const Matrix *GetWorldMatrix();
	virtual const Matrix *GetUnk6C5170();
	virtual const Matrix *GetUnk6C5130();
	virtual const Matrix *GetProjection();
	virtual void Draw(DrawCall *call, int unused);
	virtual void AddLine(const Vector3 &from, const Vector3 &to, const DWORD &color);
	virtual void AddLine(const Vector3 &from, const DWORD &fromColor, const Vector3 &to, const DWORD &toColor);
	virtual void DrawVertices(const SpriteVertex *vertices);
	virtual void DrawQuad(const Quad &quad);
	virtual VertexBuffer *CreateVertexBuffer(int format, int vertexSize, int count, int a, int b);	// 0x00507d90
	virtual IndexBuffer *CreateIndexBuffer(int count, int a, int b);	// 0x00507e60
	virtual VertexBuffer *GetDynamicVertexBuffer(DWORD format, int vertexSize);
	virtual IndexBuffer *GetDynamicIndexBuffer();
	virtual IndexBuffer *GetQuadIndices();
	virtual void LoadShaders(const char *fileName, const char *directory);	// 0x00508a60
	virtual Shader *GetShader(int shader);
	virtual int GetUnk2C8(int index);
	virtual int GetUnk2CC(int index);
	virtual Texture *LoadTexture(const char *name, int flags);	// 0x0050af60
	virtual Texture *ReloadTexture(Texture *texture, const char *name, int flags);	// 0x0050b060
	virtual Texture *LoadTextureFromMemory(Texture *texture, const void *data, unsigned int size, int flags);	// 0x0050b410
	virtual void UnkFC();	// 0x0050b660
	virtual void Unk100();	// 0x0050b8b0
	virtual void Unk104();	// 0x0050ba20
	virtual Texture *CreateTexture(Texture *texture, unsigned int width, unsigned int height, int numLevels, int usage, int format, int pool, int flags);	// 0x0050ba50
	virtual void Unk10C();	// 0x0050bc60
	virtual void Unk110();	// 0x0050bdf0
	virtual void Unk114();	// 0x0050be20
	virtual void FitTextureSize(unsigned int *width, unsigned int *height, int a, int flags);	// 0x0050c460
	virtual int FindTextureFormat(int format, int type, int a, int flags);	// 0x0050be50

	HWND Open(HWND parent, HINSTANCE instance, const char *title, HICON icon, HCURSOR cursor, DisplayMode *mode, int refreshRate,
		int multisample, int flags);	// 0x00504de0

	void AllocateSprites();
	void DrawSprites();
	void DeleteShaders();
	void FreeBuffers();

	int m_unk4;						// +0x04
	int m_width;					// +0x08
	int m_height;					// +0x0C
	int m_unk10[5];					// +0x10, the third counts the calls of Present
	Array<DisplayMode *> m_modes;	// +0x24
	int m_unk30;					// +0x30
	GUID m_identifier;				// +0x34
	AdapterCaps m_adapterCaps;		// +0x44
	String m_name;					// +0x50
	int m_unk6C;					// +0x6C
	D3DCAPS9 m_caps;				// +0x70
	int m_unk1A0;					// +0x1A0
	SpriteVertex *m_sprites;		// +0x1A4, four for each sprite
	BlockList<VertexBuffer *> m_vertexBuffers;	// +0x1A8
	BlockList<IndexBuffer *> m_indexBuffers;	// +0x1C4
	LineBatch m_lines;				// +0x1E0
	int m_windowed;					// +0x224
	Shader *m_shaderTable[NUM_SHADERS];			// +0x228
	int m_unk2C8[NUM_SHADER_SETTINGS][2];		// +0x2C8
	Array<Shader *> m_shaders;		// +0x408
	float m_time;					// +0x414
};

// name: inferred - effect of a material
class Shader
{
public:
	virtual ~Shader();
	virtual int Begin(Material *material) = 0;
	virtual void BeginPass(int pass) = 0;
	virtual void End() = 0;
	virtual void Draw(DrawCall *call, int unused) = 0;
};

// name: inferred - vertices for Direct3D, the dynamic ones are filled from front to back
class VertexBuffer
{
public:
	virtual ~VertexBuffer();
	virtual void Unk4() = 0;
	virtual void *Lock(int offset, int size, int flags) = 0;
	virtual void *Lock(int size) = 0;
	virtual void Unlock() = 0;

	void Release()
	{
		if (--m_references <= 0)
			delete this;
	}

	// name: inferred - goes on with vertices of another size, expanded in 0x507d10
	void SetFormat(DWORD format, int vertexSize)
	{
		m_format = format;
		if (vertexSize != m_vertexSize)
		{
			m_vertexSize = vertexSize;
			m_numVertices = m_size / vertexSize;
			m_firstVertex = (m_offset + vertexSize - 1) / vertexSize;
			m_offset = m_firstVertex * vertexSize;
			m_freeSize = m_size - m_offset;
			m_freeVertices = m_numVertices - m_firstVertex;
		}
	}

	int m_references;		// +0x04
	int m_offset;			// +0x08
	int m_firstVertex;		// +0x0C
	int m_freeSize;			// +0x10
	int m_freeVertices;		// +0x14
	DWORD m_format;			// +0x18
	int m_vertexSize;		// +0x1C
	int m_unk20;			// +0x20
	IDirect3DVertexBuffer9 *m_buffer;	// +0x24
	int m_unk28[3];			// +0x28
	int m_size;				// +0x34
	int m_numVertices;		// +0x38
};

// name: inferred
class IndexBuffer
{
public:
	virtual ~IndexBuffer();

	virtual void *Lock(int offset, int size, int flags) = 0;
	virtual void *Lock(int size) = 0;
	virtual void Unlock() = 0;

	void Release()
	{
		if (--m_references <= 0)
			delete this;
	}

	int m_references;		// +0x04
	int m_unk8;				// +0x08
	int m_firstIndex;		// +0x0C
	int m_unk10[3];			// +0x10
	IDirect3DIndexBuffer9 *m_buffer;	// +0x1C
};

extern RenderDevice *g_renderDevice;	// 0x006c0098

extern IDirect3D9 *g_direct3D;				// 0x006c00d4
extern IDirect3DDevice9 *g_direct3DDevice;	// 0x006c00d8
extern HWND g_renderWindow;					// 0x006c00ec
extern RenderDevice *g_openDevice;			// 0x006c00e8
extern HINSTANCE g_renderInstance;			// 0x006bfda4
extern float g_counters[NUM_COUNTERS];		// 0x006bfd3c
extern int g_unk6C00F4;						// 0x006c00f4
extern int g_unk6C00F8;						// 0x006c00f8
extern DWORD g_viewportX;					// 0x006bfd94
extern DWORD g_viewportY;					// 0x006bfd98
extern DWORD g_viewportWidth;				// 0x006bfd9c
extern DWORD g_viewportHeight;				// 0x006bfda0
extern int g_hasStencil;					// 0x006c00dc
extern int g_stencilActive;					// 0x006c00e0
extern D3DVIEWPORT9 g_savedViewport;		// 0x006bff1c
extern IDirect3DSurface9 *g_savedTarget;	// 0x006c0118
extern IDirect3DSurface9 *g_savedDepth;		// 0x006c011c
extern Material *g_spriteMaterial;			// 0x006bff10
extern int g_numSprites;					// 0x006bff14
extern SpriteVertex *g_nextSprite;			// 0x006bff18
extern int g_spriteDepth;					// 0x006c5070, calls of 0x506f90 without 0x507120
extern IDirect3DVertexBuffer9 *g_streamSource;	// 0x006c00fc
extern int g_streamStride;					// 0x006c0100
extern IDirect3DIndexBuffer9 *g_indices;	// 0x006c0110
extern int g_transformChanged;				// 0x006c5064
extern int g_lightChanged;					// 0x006c5068
extern int g_worldIsIdentity;				// 0x006948fc
extern Vector4 g_timeConstant;				// 0x006c4ac0
extern Vector4 g_unk6C4B40;					// 0x006c4b40
extern Vector4 g_light[2];					// 0x006c4980
extern Matrix g_identity;					// 0x006c50b0
extern Matrix g_worldMatrix;				// 0x006c50f0
extern Matrix g_unk6C5130;					// 0x006c5130
extern Matrix g_unk6C5170;					// 0x006c5170
extern Matrix g_projection;					// 0x006c51b0
extern Vector4 g_unk6C508C;					// 0x006c508c
extern int g_textureQuality;				// 0x006c49cc
extern unsigned int g_maxTextureWidth;		// 0x006c49d0
extern unsigned int g_maxTextureHeight;		// 0x006c49d4
extern Shader *g_shader;					// 0x006c4938
extern int g_unk6C493C;						// 0x006c493c
extern Shader *g_unk6C4964;					// 0x006c4964, shader of the lines
extern Material g_lineMaterial;				// 0x006950d0
extern int g_unk6C4960;						// 0x006c4960
extern int g_unk6C4954;						// 0x006c4954, state 1
extern int g_unk6C4950;						// 0x006c4950, state 2
extern int g_unk6C4958;						// 0x006c4958, state 3
extern int g_unk6C495C;						// 0x006c495c, state 4
extern int g_unk6C492C;						// 0x006c492c, state 5
extern int g_unk6C4930;						// 0x006c4930, state 6
extern int g_unk6C4934;						// 0x006c4934, state 7
extern Array<VertexBuffer *> g_dynamicVertexBuffers;	// 0x006c5080
extern IndexBuffer *g_dynamicIndices;		// 0x006c00cc
extern IndexBuffer *g_quadIndices;			// 0x006c00d0

#endif
