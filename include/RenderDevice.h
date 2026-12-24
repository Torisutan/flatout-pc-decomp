// The object that draws, seen from the game.
// File name: inferred (0x504e93 stores its address in 0x6c0098).
#ifndef RENDERDEVICE_H
#define RENDERDEVICE_H

#include <windows.h>
#include <d3d9.h>
#include <d3dx9.h>
#include "Array.h"
#include "BlockList.h"
#include "Color.h"
#include "DeviceBuffers.h"
#include "GameString.h"
#include "LineBatch.h"
#include "Material.h"
#include "Memory.h"
#include "VectorMath.h"
#include "ViewVolume.h"

class Image;
class Light;
class Shader;

// VTABLE: FLATOUT 0x00667bfc
// INSTANCE: FLATOUT 0x0050cd90 ??_GDisplayMode@@UAEPAXI@Z
// name: inferred - a display mode of an adapter
struct DisplayMode
{
	virtual ~DisplayMode() {}	// deleted through its vtable in 0x504a40

	int m_width;			// +0x04
	int m_height;			// +0x08
	int m_colorDepth;		// +0x0C
	int m_multisampleTypes;	// +0x10, bit n for n samples
	int m_numRefreshRates;	// +0x14
	int m_refreshRates[32];	// +0x18, the first is 0
};

// VTABLE: FLATOUT 0x00667c00
// INSTANCE: FLATOUT 0x0050cd90 ??_GDeviceDisplayMode@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004f9e30 ?Grow@?$Array@PAUDisplayMode@@@@QAEXXZ
// name: inferred - 0xA8 bytes, made in 0x50cb60
struct DeviceDisplayMode : public DisplayMode
{
	D3DDISPLAYMODE m_displayMode;	// +0x98
};

// name: inferred - bits of AdapterCaps::m_flags, 0x50cdb0
enum
{
	ADAPTER_HARDWARE_TRANSFORM = 2,
	ADAPTER_UNK4 = 4,		// without it the car shadow has no texture, 0x4739d0
	ADAPTER_PIXEL_SHADER = 8,
	ADAPTER_COMPRESSED_TEXTURES = 0x10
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

extern IDirect3D9 *g_direct3D;				// 0x006c00d4
extern D3DPRESENT_PARAMETERS g_presentParameters;	// 0x006bfed8

// name: inferred - flags of RenderDevice::Open
enum
{
	OPEN_TRIPLE_BUFFER = 1,
	OPEN_WINDOWED = 4,
	OPEN_PIXEL_SHADERS = 8,
	OPEN_WITHOUT_FRAME = 0x20
};

// VTABLE: FLATOUT 0x00666eb0
// name: inferred - all functions of the device, only the destructor has a body
// INSTANCE: FLATOUT 0x004ef700 ??_GRenderInterface@@UAEPAXI@Z
class RenderInterface
{
public:
	RenderInterface()	// name: inferred - expanded in 0x504980, which sets these four before the lists of RenderDevice
	{
		m_unk1C[0] = 0;
		m_unk1C[1] = 0;
		m_numFrames = 0;
		m_unk10[1] = 0;
	}
	virtual ~RenderInterface() {}
	virtual const char *GetName() = 0;
	virtual const AdapterCaps *GetCaps() = 0;
	virtual float GetCounter(int counter) = 0;
	virtual void ClearCounters() = 0;
	virtual int GetUnk6C00F4() = 0;
	virtual int GetBufferMemory() = 0;
	virtual void Close() = 0;	// after a failed Open too
	virtual int Present() = 0;
	virtual void GetAspectRatio(float *width, float *height) = 0;
	virtual void SetViewport(int x, int y, int width, int height, int unused) = 0;
	virtual void GetViewport(int *x, int *y, int *width, int *height) = 0;
	virtual void SaveScreen(const char *fileName) = 0;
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
	virtual void SetBones(unsigned int count, const Matrix *matrices) = 0;
	virtual int BeginMaterial(Material *material) = 0;
	virtual void EndMaterial() = 0;
	virtual void BeginPass(int pass) = 0;
	virtual void SetMaterial(Material *material) = 0;
	virtual void SetUnk6C4960(Shader *value) = 0;
	virtual void Unk80() = 0;
	virtual void Unk84(int a) = 0;
	virtual void SetSun(const Light *light, int unused) = 0;
	virtual void SetLight(const Vector4 &a, const Vector4 &b) = 0;
	virtual void SetUnk6C4B40(const Vector4 &value) = 0;
	virtual void ResetWorldMatrix() = 0;
	virtual void SetWorldMatrix(const Matrix &matrix) = 0;
	virtual void SetCameraMatrix(const Matrix &camera) = 0;
	virtual void SetProjection(const ViewVolume &volume) = 0;
	virtual const ViewVolume *GetViewVolume() = 0;
	virtual const Matrix *GetWorldMatrix() = 0;
	virtual const Matrix *GetUnk6C5170() = 0;
	virtual const Matrix *GetUnk6C5130() = 0;
	virtual const Matrix *GetProjection() = 0;
	virtual void Draw(DrawCall *call, int unused) = 0;
	virtual void AddLine(const Vector3 &from, const Vector3 &to, const DWORD &color) = 0;	// slot 48
	virtual void AddLine(const Vector3 &from, const DWORD &fromColor, const Vector3 &to, const DWORD &toColor) = 0;	// slot 47
	virtual void DrawVertices(const SpriteVertex *vertices) = 0;
	virtual void DrawQuad(const Quad &quad) = 0;
	virtual VertexBuffer *CreateVertexBuffer(DWORD format, int vertexSize, int numVertices, DWORD usage, D3DPOOL pool) = 0;
	virtual IndexBuffer *CreateIndexBuffer(int numIndices, DWORD usage, D3DPOOL pool) = 0;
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
	virtual Texture *LoadTextureFromImage(Texture *texture, const Image *image, int flags) = 0;
	virtual Texture *CreateCubeTexture(Texture *texture, unsigned int edge, int numLevels, int usage, int format, int pool) = 0;
	virtual Texture *Unk104(int a, int b, int c, int d) = 0;
	virtual Texture *CreateTexture(Texture *texture, unsigned int width, unsigned int height, int numLevels, int usage, int format, int pool,
		int flags) = 0;	// "BDX9 custom" is the name of the new texture
	virtual Texture *CreateDepthTexture(Texture *texture, unsigned int width, unsigned int height, int format) = 0;
	virtual Texture *CreateTargetTexture(Texture *texture, unsigned int width, unsigned int height, int numLevels, int format) = 0;
	virtual Texture *Unk114(int a, int b, int c, int d, int e, int f) = 0;
	virtual void FitTextureSize(unsigned int *width, unsigned int *height, int a, int flags) = 0;	// to what the device can do
	virtual int FindTextureFormat(int format, int type, int a, int flags) = 0;	// the next best one the device has
	virtual void Unk120(int count, const int *values) {}	// 0x00448f60, 0x451ba0 passes four values

	IDirect3DDevice9 *m_device;		// +0x04
	int m_width;					// +0x08
	int m_height;					// +0x0C
	int m_unk10[2];					// +0x10
	int m_numFrames;				// +0x18, calls of Present
	int m_unk1C[2];					// +0x1C
};

// VTABLE: FLATOUT 0x00667918
// INSTANCE: FLATOUT 0x00504a20 ??_GRenderDevice@@UAEPAXI@Z
// name: inferred - a graphics adapter drawn on with Direct3D 9, 0x418 bytes allocated in 0x504c70
class RenderDevice : public RenderInterface
{
public:
	RenderDevice();
	~RenderDevice();
	virtual const char *GetName();
	virtual const AdapterCaps *GetCaps();
	virtual float GetCounter(int counter);
	virtual void ClearCounters();
	virtual int GetUnk6C00F4();
	virtual int GetBufferMemory();
	virtual void Close();
	virtual int Present();	// 0x00505500
	virtual void GetAspectRatio(float *width, float *height);
	virtual void SetViewport(int x, int y, int width, int height, int unused);
	virtual void GetViewport(int *x, int *y, int *width, int *height);
	virtual void SaveScreen(const char *fileName);	// 0x00506bd0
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
	virtual void SetBones(unsigned int count, const Matrix *matrices);	// 0x00506d30
	virtual int BeginMaterial(Material *material);
	virtual void EndMaterial();
	virtual void BeginPass(int pass);
	virtual void SetMaterial(Material *material);
	virtual void SetUnk6C4960(Shader *value);
	virtual void Unk80();
	virtual void Unk84(int a);	// 0x005df660
	virtual void SetSun(const Light *light, int unused);	// 0x00507460
	virtual void SetLight(const Vector4 &a, const Vector4 &b);
	virtual void SetUnk6C4B40(const Vector4 &value);
	virtual void ResetWorldMatrix();
	virtual void SetWorldMatrix(const Matrix &matrix);
	virtual void SetCameraMatrix(const Matrix &camera);	// 0x00507820
	virtual void SetProjection(const ViewVolume &volume);	// 0x00507a00, name: inferred - makes g_projection from it
	virtual const ViewVolume *GetViewVolume();
	virtual const Matrix *GetWorldMatrix();
	virtual const Matrix *GetUnk6C5170();
	virtual const Matrix *GetUnk6C5130();
	virtual const Matrix *GetProjection();
	virtual void Draw(DrawCall *call, int unused);
	virtual void AddLine(const Vector3 &from, const Vector3 &to, const DWORD &color);
	virtual void AddLine(const Vector3 &from, const DWORD &fromColor, const Vector3 &to, const DWORD &toColor);
	virtual void DrawVertices(const SpriteVertex *vertices);
	virtual void DrawQuad(const Quad &quad);
	virtual VertexBuffer *CreateVertexBuffer(DWORD format, int vertexSize, int numVertices, DWORD usage, D3DPOOL pool);
	virtual IndexBuffer *CreateIndexBuffer(int numIndices, DWORD usage, D3DPOOL pool);
	virtual VertexBuffer *GetDynamicVertexBuffer(DWORD format, int vertexSize);
	virtual IndexBuffer *GetDynamicIndexBuffer();
	virtual IndexBuffer *GetQuadIndices();
	virtual void LoadShaders(const char *fileName, const char *directory);	// 0x00508a60
	Shader *LoadShader(const char *type, const char *fileName, int priority);
	virtual Shader *GetShader(int shader);
	virtual int GetUnk2C8(int index);
	virtual int GetUnk2CC(int index);
	virtual Texture *LoadTexture(const char *name, int flags);
	virtual Texture *ReloadTexture(Texture *texture, const char *name, int flags);	// 0x0050b060
	virtual Texture *LoadTextureFromMemory(Texture *texture, const void *data, unsigned int size, int flags);	// 0x0050b410
	virtual Texture *LoadTextureFromImage(Texture *texture, const Image *image, int flags);	// 0x0050b660
	virtual Texture *CreateCubeTexture(Texture *texture, unsigned int edge, int numLevels, int usage, int format, int pool);
	virtual Texture *Unk104(int a, int b, int c, int d);
	virtual Texture *CreateTexture(Texture *texture, unsigned int width, unsigned int height, int numLevels, int usage, int format, int pool, int flags);
	virtual Texture *CreateDepthTexture(Texture *texture, unsigned int width, unsigned int height, int format);
	virtual Texture *CreateTargetTexture(Texture *texture, unsigned int width, unsigned int height, int numLevels, int format);
	virtual Texture *Unk114(int a, int b, int c, int d, int e, int f);
	virtual void FitTextureSize(unsigned int *width, unsigned int *height, int a, int flags);	// 0x0050c460
	virtual int FindTextureFormat(int format, int type, int a, int flags);	// 0x0050be50

	HWND Open(HWND parent, HINSTANCE instance, const char *title, HICON icon, HCURSOR cursor, DisplayMode *mode, int refreshRate,
		int multisample, int flags);	// 0x00504de0

	void Init(unsigned int adapter);
	int AddModes(D3DFORMAT format);
	void CheckTextureFormats();
	void AllocateSprites();
	void DrawSprites();
	void DeleteShaders();
	void LoseShaders();
	void ResetShaders();
	void CreateDynamicBuffers();
	void FreeLostBuffers();
	void RestoreBuffers();
	void FreeBuffers();
	HRESULT ResetDevice();
	void FreeLostObjects();
	HRESULT InitStates();			// 0x005056b0
	HRESULT CreateDevice();			// 0x00505de0
	void FindDepthFormat(int trueColor);	// 0x00505f50
	static LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);	// 0x00505600

	Array<DisplayMode *> m_modes;	// +0x24
	int m_unk30;					// +0x30
	GUID m_identifier;				// +0x34
	AdapterCaps m_adapterCaps;		// +0x44
	String m_name;					// +0x50
	unsigned int m_adapter;			// +0x6C, number of the Direct3D adapter
	D3DCAPS9 m_caps;				// +0x70
	int m_unk1A0;					// +0x1A0
	SpriteVertex *m_sprites;		// +0x1A4, four for each sprite
	BlockList<VertexBuffer *> m_vertexBuffers;	// +0x1A8
	BlockList<IndexBuffer *> m_indexBuffers;	// +0x1C4
	LineBatch m_lines;				// +0x1E0
	int m_windowed;					// +0x224
	Shader *m_shaderTable[NUM_SHADERS];			// +0x228
	int m_unk2C8[NUM_SHADER_SETTINGS][2];		// +0x2C8
	PointerList<Shader *> m_shaders;	// +0x408
	float m_time;					// +0x414
};

extern RenderDevice *g_renderDevice;	// 0x006c0098

extern IDirect3DDevice9 *g_direct3DDevice;	// 0x006c00d8
extern HWND g_renderWindow;					// 0x006c00ec
extern RenderDevice *g_openDevice;			// 0x006c00e8
extern HINSTANCE g_renderInstance;			// 0x006bfda4
extern float g_counters[NUM_COUNTERS];		// 0x006bfd3c
extern int g_unk6C00F4;						// 0x006c00f4
extern D3DCAPS9 g_deviceCaps;				// 0x006bfda8
extern UINT g_adapter;						// 0x006c00e4
extern int g_unk6C0104;						// 0x006c0104
extern IDirect3DVertexDeclaration9 *g_vertexDeclaration;	// 0x006c0108
extern int g_unk6C010C;						// 0x006c010c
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
extern int g_unk6C5074;						// 0x006c5074
extern int g_worldIsIdentity;				// 0x006948fc
extern Vector4 g_light[2];					// 0x006c4980
extern Matrix g_identity;					// 0x006c50b0
extern Matrix g_worldMatrix;				// 0x006c50f0
extern Matrix g_unk6C5130;					// 0x006c5130
extern Matrix g_unk6C5170;					// 0x006c5170
extern Matrix g_projection;					// 0x006c51b0
extern ViewVolume g_viewVolume;				// 0x006c508c
// name: inferred - 0x507a00 stores them for nobody: one by the far distance twice, two elements of g_projection, far and near distance
extern float g_unk6BFD7C;					// 0x006bfd7c
extern float g_projection32;				// 0x006bfd80
extern float g_projection22;				// 0x006bfd84
extern float g_unk6BFD88;					// 0x006bfd88
extern float g_farDistance;					// 0x006bfd8c
extern float g_nearDistance;				// 0x006bfd90
extern int g_textureQuality;				// 0x006c49cc
extern unsigned int g_maxTextureWidth;		// 0x006c49d0
extern unsigned int g_maxTextureHeight;		// 0x006c49d4
extern Shader *g_shader;					// 0x006c4938
extern int g_unk6C493C;						// 0x006c493c
extern Shader *g_unk6C4964;					// 0x006c4964, shader of the lines
extern Material g_lineMaterial;				// 0x006950d0
extern Shader *g_unk6C4960;						// 0x006c4960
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
extern DeviceDisplayMode *g_displayMode;	// 0x006c00f0, given to Open
extern int g_openFlags;						// 0x006bfd38, OPEN_ values
extern int g_unk6C4900;						// 0x006c4900
extern Vector3 g_unk6C4968;					// 0x006c4968
extern Vector4 g_unk6C49B0;					// 0x006c49b0
extern Vector3 g_lightDirection;			// 0x006c49c0, set by 0x507460

#endif
