// File name: inferred, see RenderDevice.h.
#include "RenderDevice.h"
#include "DeviceTexture.h"
#include "Application.h"
#include "File.h"
#include "Light.h"
#include "LuaTable.h"
#include "Setup.h"
#include "Shader.h"
#include "VectorTools.h"
#include <string.h>

RenderDevice *g_renderDevice;
IDirect3D9 *g_direct3D;
IDirect3DDevice9 *g_direct3DDevice;
HWND g_renderWindow;
RenderDevice *g_openDevice;
HINSTANCE g_renderInstance;
float g_counters[NUM_COUNTERS];
int g_unk6C00F4;
D3DCAPS9 g_deviceCaps;
D3DPRESENT_PARAMETERS g_presentParameters;
UINT g_adapter;
int g_unk6C0104;
IDirect3DVertexDeclaration9 *g_vertexDeclaration;
int g_unk6C010C;
DWORD g_viewportX;
DWORD g_viewportY;
DWORD g_viewportWidth;
DWORD g_viewportHeight;
int g_hasStencil;
int g_stencilActive;
D3DVIEWPORT9 g_savedViewport;
IDirect3DSurface9 *g_savedTarget;
IDirect3DSurface9 *g_savedDepth;
Material *g_spriteMaterial;
int g_numSprites;
SpriteVertex *g_nextSprite;
int g_spriteDepth;
IDirect3DVertexBuffer9 *g_streamSource;
int g_streamStride;
IDirect3DIndexBuffer9 *g_indices;
int g_transformChanged;
int g_lightChanged;
int g_unk6C5074;
int g_worldIsIdentity = 1;
Vector4 g_light[2];
Matrix g_identity;
Matrix g_worldMatrix;
Matrix g_unk6C5130;
Matrix g_unk6C5170;
Matrix g_projection;
float g_unk6BFD7C;
float g_projection32;
float g_projection22;
float g_unk6BFD88;
float g_farDistance;
float g_nearDistance;
ViewVolume g_viewVolume;
int g_textureQuality;
unsigned int g_maxTextureWidth;
unsigned int g_maxTextureHeight;
Shader *g_shader;
int g_unk6C493C;
Shader *g_unk6C4960;
Shader *g_unk6C4964;
int g_unk6C4954;
int g_unk6C4950;
int g_unk6C4958;
int g_unk6C495C;
int g_unk6C492C;
int g_unk6C4930;
int g_unk6C4934;
Array<VertexBuffer *> g_dynamicVertexBuffers;
IndexBuffer *g_dynamicIndices;
IndexBuffer *g_quadIndices;
DeviceDisplayMode *g_displayMode;
int g_openFlags;
int g_unk6C4900;
Vector3 g_unk6C4968;
Vector4 g_unk6C49B0;
Vector3 g_lightDirection;

// FUNCTION: FLATOUT 0x00504980
// name: inferred - no display is open yet
RenderDevice::RenderDevice()
{
	memset(g_counters, 0, sizeof(g_counters));
	m_sprites = NULL;
	m_adapterCaps.m_flags = 0;
	m_adapterCaps.m_unk4 = 0;
}

// FUNCTION: FLATOUT 0x00504a40
// name: inferred - closes the display and frees the modes
RenderDevice::~RenderDevice()
{
	Close();
	for (unsigned int i = 0; i < m_modes.GetCount(); i++)
		delete m_modes[i];
}

// FUNCTION: FLATOUT 0x00504b20
// name: inferred - the depth range is always 0 to 1, the last parameter is not used
void RenderDevice::SetViewport(int x, int y, int width, int height, int unused)
{
	g_viewportX = x;
	g_viewportY = y;
	g_viewportWidth = width;
	g_viewportHeight = height;
	D3DVIEWPORT9 viewport;
	viewport.X = x;
	viewport.Y = y;
	viewport.Width = width;
	viewport.Height = height;
	viewport.MinZ = 0.0f;
	viewport.MaxZ = 1.0f;
	g_direct3DDevice->SetViewport(&viewport);
}

// FUNCTION: FLATOUT 0x00504b90
// name: inferred - what 0x504b20 has stored
void RenderDevice::GetViewport(int *x, int *y, int *width, int *height)
{
	*x = g_viewportX;
	*y = g_viewportY;
	*width = g_viewportWidth;
	*height = g_viewportHeight;
}

// FUNCTION: FLATOUT 0x00504bd0
// name: inferred - calls IDirect3DDevice9::Clear, the stencil buffer goes with the depth buffer
void RenderDevice::Clear(Color color, float depth, int flags)
{
	DWORD clearFlags = 0;
	if (flags & CLEAR_COLOR)
		clearFlags = D3DCLEAR_TARGET;
	if (flags & CLEAR_DEPTH)
	{
		clearFlags |= D3DCLEAR_ZBUFFER;
		if (g_stencilActive)
			clearFlags |= D3DCLEAR_STENCIL;
	}
	if (clearFlags)
		g_direct3DDevice->Clear(0, NULL, clearFlags, color.m_value, depth, 0);
}

// FUNCTION: FLATOUT 0x00504c20
// name: inferred - the name of the adapter
const char *RenderDevice::GetName()
{
	return m_name.c_str();
}

// FUNCTION: FLATOUT 0x00504c30
// name: inferred - used by the start dialog
const AdapterCaps *RenderDevice::GetCaps()
{
	return &m_adapterCaps;
}

// FUNCTION: FLATOUT 0x00504c40
// name: inferred - one of the values that 0x504c50 clears
float RenderDevice::GetCounter(int counter)
{
	return g_counters[counter];
}

// FUNCTION: FLATOUT 0x00504c50
// name: inferred - all fifteen
void RenderDevice::ClearCounters()
{
	memset(g_counters, 0, sizeof(g_counters));
}

// FUNCTION: FLATOUT 0x00504c70
// name: inferred - one device for every adapter that Direct3D reports with hardware drawing
void RenderDeviceList::AddDevices()
{
	IDirect3D9 *direct3D = Direct3DCreate9(D3D_SDK_VERSION);
	if (direct3D)
	{
		g_direct3D = direct3D;
		unsigned int numAdapters = direct3D->GetAdapterCount();
		for (unsigned int i = 0; i < numAdapters; i++)
		{
			D3DCAPS9 caps;
			if (SUCCEEDED(direct3D->GetDeviceCaps(i, D3DDEVTYPE_HAL, &caps)))
			{
				RenderDevice *device = new RenderDevice;
				device->Init(i);
				Add(device);
			}
		}
		direct3D->Release();
		g_direct3D = NULL;
	}
}

// FUNCTION: FLATOUT 0x00504da0
// name: inferred - deletes the adapters, called by 0x438e40
void RenderDeviceList::RemoveDevices()
{
	for (ListNode<RenderDevice *> *node = m_next; node != this; node = node->m_next)
		delete node->m_item;
	Clear();
}

// FUNCTION: FLATOUT 0x00504de0
// name: inferred - makes the window and the device, returns the window or NULL
HWND RenderDevice::Open(HWND parent, HINSTANCE instance, const char *title, HICON icon, HCURSOR cursor, DisplayMode *mode, int refreshRate, int multisample, int flags)
{
	memset(g_vertexConstants, 0, sizeof(g_vertexConstants));
	memset(g_pixelConstants, 0, sizeof(g_pixelConstants));
	if (!g_direct3D)
	{
		g_direct3D = Direct3DCreate9(D3D_SDK_VERSION);
		if (!g_direct3D)
			return NULL;
	}
	SetTextureQuality(4);
	g_renderInstance = instance;
	g_openFlags = flags;
	DeviceDisplayMode *deviceMode = (DeviceDisplayMode *)mode;
	D3DDISPLAYMODE displayMode = deviceMode->m_displayMode;
	g_identity.SetIdentity();
	g_hasPixelShaders = (flags & OPEN_PIXEL_SHADERS) != 0;
	g_transformChanged = 1;
	g_renderDevice = this;
	g_displayMode = deviceMode;
	g_openDevice = this;
	g_adapter = m_adapter;
	m_windowed = 0;
	DWORD style = WS_POPUP | WS_VISIBLE | WS_SYSMENU;
	int width;
	int height;
	if (flags & OPEN_WINDOWED)
	{
		style = (flags & OPEN_WITHOUT_FRAME) ? 0 : WS_OVERLAPPEDWINDOW;
		if (parent)
			style |= WS_CHILD;
		refreshRate = 0;
		m_windowed = 1;
		g_direct3D->GetAdapterDisplayMode(m_adapter, &displayMode);
		width = GetSystemMetrics(SM_CXEDGE) + GetSystemMetrics(SM_CXSIZEFRAME) + GetSystemMetrics(SM_CXBORDER);
		height = GetSystemMetrics(SM_CYEDGE) + GetSystemMetrics(SM_CYSIZEFRAME) + GetSystemMetrics(SM_CYBORDER);
		RECT frame;
		frame.left = 0;
		frame.top = 0;
		frame.right = mode->m_width + 2 * width;
		frame.bottom = GetSystemMetrics(SM_CYSIZE) + mode->m_height + 2 * height + 1;
		width = frame.right - frame.left;
		height = frame.bottom - frame.top;
	}
	else
	{
		width = mode->m_width;
		height = mode->m_height;
	}
	WNDCLASSA windowClass;
	windowClass.style = 0;
	windowClass.lpfnWndProc = WindowProc;
	windowClass.cbClsExtra = 0;
	windowClass.cbWndExtra = 0;
	windowClass.hInstance = instance;
	windowClass.hIcon = icon;
	windowClass.hCursor = cursor;
	windowClass.hbrBackground = (HBRUSH)GetStockObject(NULL_BRUSH);
	windowClass.lpszMenuName = NULL;
	windowClass.lpszClassName = "BDX9 Render Window";
	RegisterClassA(&windowClass);
	int withoutFrame = flags & OPEN_WITHOUT_FRAME;
	if (!withoutFrame)
		g_renderWindow = CreateWindowExA(0, "BDX9 Render Window", title, style, CW_USEDEFAULT, CW_USEDEFAULT, width, height, parent,
			NULL, instance, NULL);
	else
		g_renderWindow = CreateWindowExA(0, "BDX9 Render Window", title, style, 0, 0, width, height, parent, NULL, instance, NULL);
	if (!g_renderWindow)
		return NULL;
	m_unk1A0 = ShowCursor(m_windowed);
	ShowWindow(g_renderWindow, SW_SHOWNORMAL);
	EnableWindow(g_renderWindow, TRUE);
	UpdateWindow(g_renderWindow);
	SetFocus(g_renderWindow);
	if (!withoutFrame)
	{
		g_presentParameters.BackBufferWidth = g_displayMode->m_displayMode.Width;
		g_presentParameters.BackBufferHeight = g_displayMode->m_displayMode.Height;
	}
	else
	{
		g_presentParameters.BackBufferWidth = displayMode.Width;
		g_presentParameters.BackBufferHeight = displayMode.Height;
	}
	g_presentParameters.BackBufferFormat = displayMode.Format;
	g_presentParameters.BackBufferCount = (flags & OPEN_TRIPLE_BUFFER) ? 2 : 1;
	g_presentParameters.MultiSampleType = (D3DMULTISAMPLE_TYPE)multisample;
	g_presentParameters.SwapEffect = D3DSWAPEFFECT_DISCARD;
	g_presentParameters.hDeviceWindow = g_renderWindow;
	g_presentParameters.Windowed = m_windowed;
	g_presentParameters.EnableAutoDepthStencil = TRUE;
	if (refreshRate == 0)
		refreshRate = D3DPRESENT_RATE_DEFAULT;
	g_presentParameters.FullScreen_RefreshRateInHz = refreshRate;
	g_presentParameters.PresentationInterval = D3DPRESENT_INTERVAL_DEFAULT;
	g_presentParameters.Flags = 0;
	FindDepthFormat(g_displayMode->m_colorDepth > 16);
	g_worldMatrix.SetIdentity();
	g_unk6C5130.SetIdentity();
	g_unk6C5170.SetIdentity();
	g_projection.SetIdentity();
	g_projection.m[2][2] = 1.0f / 99.0f;
	g_projection.m[2][3] = 1.0f;
	g_projection.m[3][2] = 100.0f / 99.0f;
	g_projection.m[3][3] = 0.0f;
	AllocateSprites();
	if (FAILED(CreateDevice()))
		return NULL;
	m_unk1C[1] = 1;
	m_unk1C[0] = 1;
	m_width = width = mode->m_width;
	m_height = height = mode->m_height;
	m_unk10[0] = mode->m_colorDepth;
	g_direct3DDevice->SetTransform(D3DTS_WORLD, (const D3DMATRIX *)&g_worldMatrix);
	g_direct3DDevice->SetTransform(D3DTS_VIEW, (const D3DMATRIX *)&g_worldMatrix);
	g_direct3DDevice->SetTransform(D3DTS_TEXTURE0, (const D3DMATRIX *)&g_worldMatrix);
	g_direct3DDevice->SetTransform(D3DTS_TEXTURE1, (const D3DMATRIX *)&g_worldMatrix);
	SetViewport(0, 0, width, height, -1);
	CheckTextureFormats();
	SetLight(Vector4(0.0f, 0.0f, 0.0f, 0.0f), Vector4(1.0f, 1.0f, 1.0f, 1.0f));
	Clear(0, 1.0f, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER);
	g_direct3DDevice->SetRenderState(D3DRS_AMBIENT, 0);
	return g_renderWindow;
}

// FUNCTION: FLATOUT 0x00505440
// name: inferred - frees everything made with Direct3D and closes the window
void RenderDevice::Close()
{
	m_unk1C[0] = 0;
	m_unk1C[1] = 0;
	DeleteShaders();
	ReleaseTextures();
	FreeBuffers();
	delete[] m_sprites;
	m_sprites = NULL;
	if (g_direct3DDevice)
		g_direct3DDevice->Release();
	if (g_direct3D)
		g_direct3D->Release();
	HWND window = g_renderWindow;
	if (window)
	{
		char className[64];
		g_renderWindow = NULL;
		g_openDevice = NULL;
		GetClassName(window, className, 63);
		DestroyWindow(window);
		UnregisterClass(className, g_renderInstance);
		ShowCursor(TRUE);
	}
	g_direct3DDevice = NULL;
	g_direct3D = NULL;
	g_renderDevice = NULL;
}

// FUNCTION: FLATOUT 0x00505500
// name: inferred - shows the picture, a lost device is reset
int RenderDevice::Present()
{
	HRESULT result = g_direct3DDevice->Present(NULL, NULL, NULL, NULL);
	if (FAILED(result))
	{
		if (g_direct3DDevice->TestCooperativeLevel() == D3DERR_DEVICENOTRESET)
			result = ResetDevice();
		if (FAILED(result))
			return 0;
	}
	if (g_dynamicIndices)
		g_dynamicIndices->Reset();
	for (unsigned int i = 0; i < g_dynamicVertexBuffers.GetCount(); i++)
		g_dynamicVertexBuffers[i]->Reset();
	m_numFrames++;
	return 1;
}

// FUNCTION: FLATOUT 0x005055a0
// name: inferred - IDirect3DDevice9::Reset with all that has to be freed before and made again after it
HRESULT RenderDevice::ResetDevice()
{
	FreeLostObjects();
	LoseShaders();
	FreeLostTextures();
	if (SUCCEEDED(g_direct3DDevice->Reset(&g_presentParameters)))
	{
		g_direct3DDevice->EvictManagedResources();
		RestoreBuffers();
		InitStates();
		ResetShaders();
		RestoreTextures();
		return D3D_OK;
	}
	return D3DERR_DEVICENOTRESET;
}

// FUNCTION: FLATOUT 0x00505600
// name: inferred - procedure of the window class, the application handles the messages
LRESULT CALLBACK RenderDevice::WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
	return g_application->HandleMessage(window, message, wParam, lParam);
}

// FUNCTION: FLATOUT 0x005056b0
// name: inferred - all states of a new device or after a reset
HRESULT RenderDevice::InitStates()
{
	float constants[4];
	constants[0] = 0.0f;
	constants[1] = 0.5f;
	constants[2] = 1.0f;
	constants[3] = 2.0f;
	g_direct3DDevice->SetVertexShaderConstantF(15, constants, 1);
	constants[0] = constants[1] = constants[2] = 0.5f;
	constants[3] = 0.0f;
	if (g_hasPixelShaders)
		g_direct3DDevice->SetPixelShaderConstantF(0, constants, 1);
	CreateDynamicBuffers();
	g_direct3D->GetDeviceCaps(m_adapter, D3DDEVTYPE_HAL, &g_deviceCaps);
	g_unk6C4900 = 0;
	g_sourceBlend = D3DBLEND_ONE;
	g_destinationBlend = D3DBLEND_ZERO;
	g_depthWrite = g_unk6C4950;
	g_cullMode = g_unk6C4954;
	g_depthFunction = g_unk6C4958;
	g_alphaFunction = g_unk6C495C;
	g_materialFlags = 0;
	g_shader = NULL;
	g_unk6C493C = 0;
	g_spriteDepth = 0;
	g_unk6C5074 = 0;
	g_transformChanged = 1;
	g_lightChanged = 1;
	g_direct3DDevice->SetRenderState(D3DRS_ALPHATESTENABLE, g_alphaTest);
	g_direct3DDevice->SetRenderState(D3DRS_ALPHAREF, g_alphaReference);
	g_direct3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, g_alphaBlend);
	g_direct3DDevice->SetRenderState(D3DRS_SRCBLEND, g_sourceBlend);
	g_direct3DDevice->SetRenderState(D3DRS_DESTBLEND, g_destinationBlend);
	g_direct3DDevice->SetRenderState(D3DRS_DEPTHBIAS, 0);
	g_direct3DDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, 0);
	g_direct3DDevice->SetRenderState(D3DRS_ZWRITEENABLE, g_depthWrite);
	g_direct3DDevice->SetRenderState(D3DRS_CULLMODE, g_cullMode);
	g_direct3DDevice->SetRenderState(D3DRS_ALPHAFUNC, g_alphaFunction);
	g_direct3DDevice->SetRenderState(D3DRS_ZFUNC, g_depthFunction);
	g_direct3DDevice->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);
	g_direct3DDevice->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_COLOR1);
	g_direct3DDevice->SetRenderState(D3DRS_SPECULARMATERIALSOURCE, D3DMCS_MATERIAL);
	g_direct3DDevice->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);
	g_direct3DDevice->SetRenderState(D3DRS_TEXTUREFACTOR, g_textureFactor);
	D3DMATERIAL9 material;
	material.Diffuse.r = 1.0f;
	material.Diffuse.g = 1.0f;
	material.Diffuse.b = 1.0f;
	material.Diffuse.a = 1.0f;
	material.Ambient.r = 1.0f;
	material.Ambient.g = 1.0f;
	material.Ambient.b = 1.0f;
	material.Ambient.a = 1.0f;
	material.Emissive.r = 0.0f;
	material.Emissive.g = 0.0f;
	material.Emissive.b = 0.0f;
	material.Emissive.a = 0.0f;
	material.Specular.r = 0.0f;
	material.Specular.g = 0.0f;
	material.Specular.b = 0.0f;
	material.Specular.a = 0.0f;
	material.Power = 0.0f;
	g_direct3DDevice->SetMaterial(&material);
	g_direct3DDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
	g_lightChanged = 1;
	g_shaderLight = 0xFFFF0000;
	unsigned int flags = g_materialFlags;
	g_direct3DDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, ((flags & 4) | 2) >> 1);
	g_direct3DDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, ((flags & 8) | 4) >> 2);
	g_direct3DDevice->SetSamplerState(1, D3DSAMP_ADDRESSU, ((flags & 4) | 2) >> 1);
	g_direct3DDevice->SetSamplerState(1, D3DSAMP_ADDRESSV, ((flags & 8) | 4) >> 2);
	g_direct3DDevice->SetSamplerState(0, D3DSAMP_ADDRESSW, D3DTADDRESS_CLAMP);
	g_direct3DDevice->SetSamplerState(1, D3DSAMP_ADDRESSW, D3DTADDRESS_CLAMP);
	g_direct3DDevice->SetSamplerState(2, D3DSAMP_ADDRESSW, D3DTADDRESS_CLAMP);
	g_direct3DDevice->SetSamplerState(3, D3DSAMP_ADDRESSW, D3DTADDRESS_CLAMP);
	g_direct3DDevice->SetRenderState(D3DRS_CLIPPING, TRUE);
	g_direct3DDevice->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
	g_direct3DDevice->SetRenderState(D3DRS_DITHERENABLE, TRUE);
	g_direct3DDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
	g_direct3DDevice->SetRenderState(D3DRS_LOCALVIEWER, FALSE);
	g_direct3DDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
	g_direct3DDevice->SetRenderState(D3DRS_NORMALIZENORMALS, FALSE);
	g_direct3DDevice->SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0);
	g_direct3DDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
	g_direct3DDevice->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	g_direct3DDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
	g_direct3DDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
	g_direct3DDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	g_direct3DDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
	g_direct3DDevice->SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, 1);
	g_direct3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	g_direct3DDevice->SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	g_direct3DDevice->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
	g_direct3DDevice->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	g_direct3DDevice->SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	g_direct3DDevice->SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
	g_direct3DDevice->SetTextureStageState(2, D3DTSS_TEXCOORDINDEX, 2);
	g_direct3DDevice->SetTextureStageState(2, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	g_direct3DDevice->SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);
	g_direct3DDevice->SetTextureStageState(2, D3DTSS_COLORARG2, D3DTA_CURRENT);
	g_direct3DDevice->SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	g_direct3DDevice->SetTextureStageState(2, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	g_direct3DDevice->SetTextureStageState(2, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
	g_direct3DDevice->SetTextureStageState(3, D3DTSS_TEXCOORDINDEX, 3);
	g_direct3DDevice->SetTextureStageState(3, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	g_direct3DDevice->SetTextureStageState(3, D3DTSS_COLOROP, D3DTOP_DISABLE);
	g_direct3DDevice->SetTextureStageState(3, D3DTSS_COLORARG2, D3DTA_CURRENT);
	g_direct3DDevice->SetTextureStageState(3, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	g_direct3DDevice->SetTextureStageState(3, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	g_direct3DDevice->SetTextureStageState(3, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
	g_direct3DDevice->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE);
	SetState(5, g_unk6C492C);
	SetState(6, g_unk6C4930);
	SetState(7, g_unk6C4934);
	g_streamSource = NULL;
	g_streamStride = 0;
	g_unk6C0104 = 0;
	g_indices = NULL;
	if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, g_presentParameters.BackBufferFormat, D3DUSAGE_RENDERTARGET,
		D3DRTYPE_TEXTURE, g_presentParameters.BackBufferFormat)))
		m_adapterCaps.m_flags |= ADAPTER_UNK4;
	g_stencilActive = g_hasStencil;
	return D3D_OK;
}

// FUNCTION: FLATOUT 0x00505de0
// name: inferred - start values of the states, then IDirect3D9::CreateDevice
HRESULT RenderDevice::CreateDevice()
{
	g_unk6C4950 = 1;
	g_unk6C4954 = D3DCULL_NONE;
	g_unk6C4958 = D3DCMP_LESSEQUAL;
	g_unk6C495C = D3DCMP_GREATER;
	g_unk6C4960 = NULL;
	g_unk6C4968 = Vector3(1.0f, 0.0f, 0.0f);
	g_light[0].Set(0.0f, 0.0f, 0.0f, 0.0f);
	g_light[1].Set(0.0f, 0.0f, 0.0f, 0.0f);
	g_unk6C49A0.Set(0.0f, 0.0f, 0.0f, 0.0f);
	g_unk6C49B0.Set(0.0f, 0.0f, 0.0f, 0.0f);
	g_lightDirection = Vector3(1.0f, 0.0f, 0.0f);
	g_alphaTest = 0;
	g_alphaReference = 0;
	g_alphaBlend = 0;
	g_textureFactor = 0xFFFFFFFF;
	g_unk6C4934 = 1;
	g_unk6C492C = 1;
	g_unk6C4930 = 1;
	g_bufferUsage = 0;
	DWORD behavior;
	if (m_caps.VertexShaderVersion < D3DVS_VERSION(1, 1))
	{
		behavior = D3DCREATE_SOFTWARE_VERTEXPROCESSING;
		g_bufferUsage = D3DUSAGE_SOFTWAREPROCESSING;
	}
	else
	{
		behavior = D3DCREATE_HARDWARE_VERTEXPROCESSING;
		if (m_caps.DevCaps & D3DDEVCAPS_PUREDEVICE)
			behavior |= D3DCREATE_PUREDEVICE;
	}
	HRESULT result = g_direct3D->CreateDevice(m_adapter, D3DDEVTYPE_HAL, g_renderWindow, behavior, &g_presentParameters, &g_direct3DDevice);
	if (FAILED(result))
		return result;
	m_device = g_direct3DDevice;
	m_unk10[1] = g_direct3DDevice->GetAvailableTextureMem() >> 20;
	return InitStates();
}

// FUNCTION: FLATOUT 0x00505f50
// name: inferred - the first format for depth and stencil that the adapter can do, 16 bits first with a display of 16 bits
void RenderDevice::FindDepthFormat(int trueColor)
{
	D3DFORMAT displayFormat = g_presentParameters.BackBufferFormat;
	g_hasStencil = 0;
	if (!trueColor)
	{
		if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, displayFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D16)))
		{
			g_presentParameters.AutoDepthStencilFormat = D3DFMT_D16;
			return;
		}
		if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, displayFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D15S1)))
		{
			g_presentParameters.AutoDepthStencilFormat = D3DFMT_D15S1;
			g_hasStencil = 1;
			return;
		}
	}
	if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, displayFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D32)))
	{
		g_presentParameters.AutoDepthStencilFormat = D3DFMT_D32;
		return;
	}
	if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, displayFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D24X8)))
	{
		g_presentParameters.AutoDepthStencilFormat = D3DFMT_D24X8;
		return;
	}
	if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, displayFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D24S8)))
	{
		g_presentParameters.AutoDepthStencilFormat = D3DFMT_D24S8;
		g_hasStencil = 1;
		return;
	}
	if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, displayFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D24X4S4)))
	{
		g_presentParameters.AutoDepthStencilFormat = D3DFMT_D24X4S4;
		g_hasStencil = 1;
		return;
	}
	if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, displayFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D16)))
	{
		g_presentParameters.AutoDepthStencilFormat = D3DFMT_D16;
		return;
	}
	if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, displayFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D15S1)))
	{
		g_presentParameters.AutoDepthStencilFormat = D3DFMT_D15S1;
		g_hasStencil = 1;
	}
}

// FUNCTION: FLATOUT 0x00505610
// name: inferred - frees the buffers and takes everything off the device
void RenderDevice::FreeLostObjects()
{
	FreeLostBuffers();
	if (g_direct3DDevice)
	{
		if (g_streamSource || g_streamStride)
			g_direct3DDevice->SetStreamSource(0, NULL, 0, 0);
		g_streamSource = NULL;
		g_streamStride = 0;
		if (g_indices)
			g_direct3DDevice->SetIndices(NULL);
		g_indices = NULL;
		if (g_vertexDeclaration)
		{
			g_direct3DDevice->SetVertexDeclaration(NULL);
			g_vertexDeclaration = NULL;
			g_unk6C010C = 0;
		}
		g_streamSource = NULL;
		g_streamStride = 0;
		g_unk6C0104 = 0;
		g_indices = NULL;
	}
}

// FUNCTION: FLATOUT 0x00506410
// name: inferred - the value of a state, 0 for an unknown one
int RenderDevice::GetState(int state)
{
	int value = 0;
	switch (state)
	{
	case 1:
		value = g_unk6C4954;
		break;
	case 2:
		value = g_unk6C4950;
		break;
	case 3:
		value = g_unk6C4958;
		break;
	case 4:
		value = g_unk6C495C;
		break;
	case 5:
		value = g_unk6C492C;
		break;
	case 6:
		value = g_unk6C4930;
		break;
	case 7:
		value = g_unk6C4934;
		break;
	}
	return value;
}

// FUNCTION: FLATOUT 0x00506480
// name: inferred - stores the value, states 5 to 7 set the filters of the four textures
void RenderDevice::SetState(int state, int value)
{
	switch (state)
	{
	case 1:
		g_unk6C4954 = value;
		break;
	case 2:
		g_unk6C4950 = value;
		break;
	case 3:
		g_unk6C4958 = value;
		break;
	case 4:
		g_unk6C495C = value;
		break;
	case 5:
		g_unk6C492C = value;
		if (value == 1)
		{
			g_direct3DDevice->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
			g_direct3DDevice->SetSamplerState(1, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
			g_direct3DDevice->SetSamplerState(2, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
			g_direct3DDevice->SetSamplerState(3, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
			g_direct3DDevice->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
			g_direct3DDevice->SetSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
			g_direct3DDevice->SetSamplerState(2, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
			g_direct3DDevice->SetSamplerState(3, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
			g_direct3DDevice->SetSamplerState(0, D3DSAMP_MAXANISOTROPY, 1);
			g_direct3DDevice->SetSamplerState(1, D3DSAMP_MAXANISOTROPY, 1);
			g_direct3DDevice->SetSamplerState(2, D3DSAMP_MAXANISOTROPY, 1);
			g_direct3DDevice->SetSamplerState(3, D3DSAMP_MAXANISOTROPY, 1);
			g_unk6C4934 = 1;
		}
		else if (value == 2)
		{
			g_direct3DDevice->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_ANISOTROPIC);
			g_direct3DDevice->SetSamplerState(1, D3DSAMP_MINFILTER, D3DTEXF_ANISOTROPIC);
			g_direct3DDevice->SetSamplerState(2, D3DSAMP_MINFILTER, D3DTEXF_ANISOTROPIC);
			g_direct3DDevice->SetSamplerState(3, D3DSAMP_MINFILTER, D3DTEXF_ANISOTROPIC);
			g_direct3DDevice->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
			g_direct3DDevice->SetSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
			g_direct3DDevice->SetSamplerState(2, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
			g_direct3DDevice->SetSamplerState(3, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
			g_direct3DDevice->SetSamplerState(0, D3DSAMP_MAXANISOTROPY, g_unk6C4934);
			g_direct3DDevice->SetSamplerState(1, D3DSAMP_MAXANISOTROPY, g_unk6C4934);
			g_direct3DDevice->SetSamplerState(2, D3DSAMP_MAXANISOTROPY, g_unk6C4934);
			g_direct3DDevice->SetSamplerState(3, D3DSAMP_MAXANISOTROPY, g_unk6C4934);
		}
		else
		{
			g_direct3DDevice->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_POINT);
			g_direct3DDevice->SetSamplerState(1, D3DSAMP_MINFILTER, D3DTEXF_POINT);
			g_direct3DDevice->SetSamplerState(2, D3DSAMP_MINFILTER, D3DTEXF_POINT);
			g_direct3DDevice->SetSamplerState(3, D3DSAMP_MINFILTER, D3DTEXF_POINT);
			g_direct3DDevice->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
			g_direct3DDevice->SetSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
			g_direct3DDevice->SetSamplerState(2, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
			g_direct3DDevice->SetSamplerState(3, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
			g_direct3DDevice->SetSamplerState(0, D3DSAMP_MAXANISOTROPY, 1);
			g_direct3DDevice->SetSamplerState(1, D3DSAMP_MAXANISOTROPY, 1);
			g_direct3DDevice->SetSamplerState(2, D3DSAMP_MAXANISOTROPY, 1);
			g_direct3DDevice->SetSamplerState(3, D3DSAMP_MAXANISOTROPY, 1);
			g_unk6C4934 = 1;
		}
		break;
	case 6:
	{
		g_unk6C4930 = value;
		DWORD filter;
		if (value == 2)
			filter = D3DTEXF_LINEAR;
		else
			filter = value == 1 ? D3DTEXF_POINT : D3DTEXF_NONE;
		g_direct3DDevice->SetSamplerState(0, D3DSAMP_MIPFILTER, filter);
		g_direct3DDevice->SetSamplerState(1, D3DSAMP_MIPFILTER, filter);
		g_direct3DDevice->SetSamplerState(2, D3DSAMP_MIPFILTER, filter);
		break;
	}
	case 7:
		if ((DWORD)value > m_caps.MaxAnisotropy)
			value = m_caps.MaxAnisotropy;
		g_unk6C4934 = value;
		g_direct3DDevice->SetSamplerState(0, D3DSAMP_MAXANISOTROPY, g_unk6C4934);
		g_direct3DDevice->SetSamplerState(1, D3DSAMP_MAXANISOTROPY, g_unk6C4934);
		g_direct3DDevice->SetSamplerState(2, D3DSAMP_MAXANISOTROPY, g_unk6C4934);
		g_direct3DDevice->SetSamplerState(3, D3DSAMP_MAXANISOTROPY, g_unk6C4934);
		break;
	}
}

// FUNCTION: FLATOUT 0x00506880
// name: inferred - limits the size of the textures, Setup.cpp passes the setting m_textureQuality
void RenderDevice::SetTextureQuality(int quality)
{
	g_textureQuality = quality;
	int size = m_caps.MaxTextureWidth;
	switch (quality)
	{
	case 0:
	case 1:
		size = min(size, 512);
		break;
	case 2:
	case 3:
		size = min(size, 1024);
		break;
	}
	g_maxTextureWidth = min(size, m_caps.MaxTextureWidth);
	g_maxTextureHeight = min(size, m_caps.MaxTextureHeight);
}

// FUNCTION: FLATOUT 0x00506900
// name: inferred - BeginScene, the time goes to a constant of the vertex shaders
int RenderDevice::BeginFrame(float time)
{
	HRESULT result = g_direct3DDevice->BeginScene();
	m_time = time;
	g_vertexConstants[14].x = time;
	g_vertexConstants[14].y = time;
	g_vertexConstants[14].z = time;
	g_vertexConstants[14].w = time;
	g_direct3DDevice->SetVertexShaderConstantF(14, &g_vertexConstants[14].x, 1);
	g_spriteMaterial = NULL;
	g_streamSource = NULL;
	g_streamStride = 0;
	g_indices = NULL;
	g_nextSprite = m_sprites;
	g_transformChanged = 1;
	return result >= 0;
}

// FUNCTION: FLATOUT 0x00506990
// name: inferred - EndScene after the last sprites
void RenderDevice::EndFrame()
{
	Flush(3);
	g_direct3DDevice->EndScene();
}

// FUNCTION: FLATOUT 0x005069b0
// name: inferred - draws the collected sprites
void RenderDevice::Flush(int unused)
{
	DrawSprites();
}

// FUNCTION: FLATOUT 0x005069c0
// name: inferred - draws the collected lines
void RenderDevice::DrawLines()
{
	m_lines.Draw();
}

// FUNCTION: FLATOUT 0x005069d0
// name: inferred - always 4 to 3
void RenderDevice::GetAspectRatio(float *width, float *height)
{
	*width = 4.0f;
	*height = 3.0f;
}

// FUNCTION: FLATOUT 0x005069f0
// name: inferred - keeps render target, depth buffer and viewport for 0x506a60
void RenderDevice::SaveRenderTarget()
{
	g_direct3DDevice->GetRenderTarget(0, &g_savedTarget);
	g_direct3DDevice->GetDepthStencilSurface(&g_savedDepth);
	g_savedViewport.X = g_viewportX;
	g_savedViewport.Y = g_viewportY;
	g_savedViewport.Width = g_viewportWidth;
	g_savedViewport.Height = g_viewportHeight;
	g_savedViewport.MinZ = 0.0f;
	g_savedViewport.MaxZ = 1.0f;
}

// FUNCTION: FLATOUT 0x00506a60
// name: inferred - goes back to what 0x5069f0 has kept
void RenderDevice::RestoreRenderTarget()
{
	g_direct3DDevice->SetRenderTarget(0, g_savedTarget);
	g_direct3DDevice->SetDepthStencilSurface(g_savedDepth);
	if (g_savedTarget)
		g_savedTarget->Release();
	if (g_savedDepth)
	{
		g_savedDepth->Release();
		g_stencilActive = g_hasStencil;
		g_direct3DDevice->SetRenderState(D3DRS_ZENABLE, TRUE);
	}
	else
	{
		g_stencilActive = 0;
		g_direct3DDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
	}
	SetViewport(g_savedViewport.X, g_savedViewport.Y, g_savedViewport.Width, g_savedViewport.Height, -1);
}

// FUNCTION: FLATOUT 0x00506b10
// name: inferred - draws into a texture, for a cube into one of its faces
void RenderDevice::SetRenderTarget(Texture *target, Texture *depth, int face, int depthTest, int unused)
{
	IDirect3DSurface9 *surface = NULL;
	IDirect3DSurface9 *depthSurface = NULL;
	g_stencilActive = 0;
	if (target->m_unk8 == TEXTURE_CUBE)
		((IDirect3DCubeTexture9 *)((DeviceTexture *)target)->m_texture)->GetCubeMapSurface((D3DCUBEMAP_FACES)face, 0, &surface);
	else
		((IDirect3DTexture9 *)((DeviceTexture *)target)->m_texture)->GetSurfaceLevel(0, &surface);
	if (depth)
		depthSurface = (IDirect3DSurface9 *)((DeviceTexture *)depth)->m_texture;
	g_direct3DDevice->SetRenderTarget(0, surface);
	g_direct3DDevice->SetDepthStencilSurface(depthSurface);
	if (!depthTest)
		g_direct3DDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
	if (surface)
		surface->Release();
}

// FUNCTION: FLATOUT 0x00506bb0
// name: inferred - returns the variable, nothing that sets it is known
int RenderDevice::GetUnk6C00F4()
{
	return g_unk6C00F4;
}

// FUNCTION: FLATOUT 0x00506bc0
// name: inferred - bytes in all vertex and index buffers
int RenderDevice::GetBufferMemory()
{
	return g_bufferMemory;
}

// FUNCTION: FLATOUT 0x00506bd0
// name: inferred - writes the screen to a bitmap, in a window only what is inside the frame
void RenderDevice::SaveScreen(const char *fileName)
{
	D3DDISPLAYMODE mode;
	if (SUCCEEDED(g_direct3DDevice->GetDisplayMode(0, &mode)))
	{
		IDirect3DSurface9 *surface;
		if (SUCCEEDED(g_direct3DDevice->CreateOffscreenPlainSurface(mode.Width, mode.Height, D3DFMT_A8R8G8B8, D3DPOOL_SYSTEMMEM,
			&surface, NULL)))
		{
			if (SUCCEEDED(g_direct3DDevice->GetFrontBufferData(0, surface)))
			{
				if (m_windowed)
				{
					RECT rect;
					GetWindowRect(g_renderWindow, &rect);
					TITLEBARINFO titleBar;
					titleBar.cbSize = sizeof(titleBar);
					GetTitleBarInfo(g_renderWindow, &titleBar);
					int titleHeight = titleBar.rcTitleBar.bottom - titleBar.rcTitleBar.top;
					rect.top += titleHeight;
					int frameWidth = GetSystemMetrics(SM_CXEDGE) + GetSystemMetrics(SM_CXSIZEFRAME) + GetSystemMetrics(SM_CXBORDER);
					int frameHeight = GetSystemMetrics(SM_CYEDGE) + GetSystemMetrics(SM_CYSIZEFRAME) + GetSystemMetrics(SM_CYBORDER);
					rect.left += frameWidth;
					rect.top += frameHeight;
					rect.right -= frameWidth;
					rect.bottom -= frameHeight;
					D3DXSaveSurfaceToFileA(fileName, D3DXIFF_BMP, surface, NULL, &rect);
				}
				else
					D3DXSaveSurfaceToFileA(fileName, D3DXIFF_BMP, surface, NULL, NULL);
			}
			surface->Release();
		}
	}
}

// FUNCTION: FLATOUT 0x00506f50
// name: inferred - room for the vertices of 256 sprites, called when the display is opened
void RenderDevice::AllocateSprites()
{
	delete[] m_sprites;
	m_sprites = new SpriteVertex[MAX_SPRITES * 4];
}

// EXPANDED: FLATOUT 0x00506d30 0x005075f0
// name: inferred - rows become columns for a vertex shader. The elements are exchanged as integers: the exe moves both halves with integer registers
inline void Transpose(Matrix &matrix)
{
	std::swap(matrix.bits[0][1], matrix.bits[1][0]);
	std::swap(matrix.bits[0][2], matrix.bits[2][0]);
	std::swap(matrix.bits[0][3], matrix.bits[3][0]);
	std::swap(matrix.bits[1][2], matrix.bits[2][1]);
	std::swap(matrix.bits[1][3], matrix.bits[3][1]);
	std::swap(matrix.bits[2][3], matrix.bits[3][2]);
}

enum
{
	MAX_BONES = 32	// 0x506d30 has room for so many
};

// name: inferred - matrix of a bone as a vertex shader takes it, a column in every register. Has a destructor: 0x506d30 passes 0x6306d0 to atexit
struct BoneConstants
{
	~BoneConstants() {}

	float m[4][4];	// +0x00
};

// FUNCTION: FLATOUT 0x00506d30
// name: inferred - constants 32 to 36: a scale and the matrix from the camera to the screen. From 37 on four rows for every matrix of a skin
void RenderDevice::SetBones(unsigned int count, const Matrix *matrices)
{
	static BoneConstants bones[MAX_BONES];	// 0x006c5840
	Matrix screen = g_unk6C5170;
	Vector4 scale(1021.8f, 1.0f, 1021.8f, 1.0f);
	screen *= g_projection;
	Transpose(screen);
	for (unsigned int i = 0; i < count; i++)
	{
		bones[i].m[0][0] = matrices[i].m[0][0];
		bones[i].m[0][1] = matrices[i].m[1][0];
		bones[i].m[0][2] = matrices[i].m[2][0];
		bones[i].m[0][3] = matrices[i].m[3][0];
		bones[i].m[1][0] = matrices[i].m[0][1];
		bones[i].m[1][1] = matrices[i].m[1][1];
		bones[i].m[1][2] = matrices[i].m[2][1];
		bones[i].m[1][3] = matrices[i].m[3][1];
		bones[i].m[2][0] = matrices[i].m[0][2];
		bones[i].m[2][1] = matrices[i].m[1][2];
		bones[i].m[2][2] = matrices[i].m[2][2];
		bones[i].m[2][3] = matrices[i].m[3][2];
		bones[i].m[3][0] = matrices[i].m[0][3];
		bones[i].m[3][1] = matrices[i].m[1][3];
		bones[i].m[3][2] = matrices[i].m[2][3];
		bones[i].m[3][3] = matrices[i].m[3][3];
	}
	g_direct3DDevice->SetVertexShaderConstantF(32, &scale.x, 1);
	g_direct3DDevice->SetVertexShaderConstantF(33, &screen.m[0][0], 4);
	g_direct3DDevice->SetVertexShaderConstantF(37, &bones[0].m[0][0], count * 4);
}

// FUNCTION: FLATOUT 0x00506f90
// name: inferred - begins drawing in pixels of the screen: the projection of a volume from 0 to the size of the screen, depth 0.5 to 10
void RenderDevice::Unk40()
{
	if (!g_spriteDepth)
	{
		float bottom = (float)g_displayMode->m_height;
		float right = (float)g_displayMode->m_width;
		float left = 0.0f;
		float top = 0.0f;
		Matrix projection;
		projection.m[0][0] = 2.0f / (right - left);
		projection.m[0][1] = 0.0f;
		projection.m[0][2] = 0.0f;
		projection.m[0][3] = 0.0f;
		projection.m[1][0] = 0.0f;
		projection.m[1][1] = 2.0f / (top - bottom);
		projection.m[1][2] = 0.0f;
		projection.m[1][3] = 0.0f;
		projection.m[2][0] = 0.0f;
		projection.m[2][1] = 0.0f;
		projection.m[2][2] = 1.0f / (10.0f - 0.5f);
		projection.m[2][3] = 0.0f;
		projection.m[3][0] = (left + right) / (left - right);
		projection.m[3][1] = (bottom + top) / (bottom - top);
		projection.m[3][2] = 0.5f / (0.5f - 10.0f);
		projection.m[3][3] = 1.0f;
		g_transformChanged = 0;
		Matrix constants;
		const DWORD *from = (const DWORD *)&projection;
		DWORD *to = (DWORD *)&constants;
		for (int i = 0; i < 4; i++)
		{
			to[i * 4] = from[i];
			to[i * 4 + 1] = from[i + 4];
			to[i * 4 + 2] = from[i + 8];
			to[i * 4 + 3] = from[i + 12];
		}
		g_direct3DDevice->SetVertexShaderConstantF(0, &constants.m[0][0], 4);
		g_direct3DDevice->SetVertexShaderConstantF(4, &g_identity.m[0][0], 4);
		g_direct3DDevice->SetTransform(D3DTS_PROJECTION, (const D3DMATRIX *)&projection);
	}
	g_spriteDepth++;
}

// FUNCTION: FLATOUT 0x00507120
// name: inferred - ends what 0x506f90 begins, the last end restores the projection
void RenderDevice::Unk44()
{
	if (g_numSprites)
		DrawSprites();
	if (!--g_spriteDepth)
	{
		g_transformChanged = 1;
		g_direct3DDevice->SetTransform(D3DTS_PROJECTION, (const D3DMATRIX *)&g_projection);
	}
}

// FUNCTION: FLATOUT 0x00507160
// name: inferred - four vertices as they are
void RenderDevice::DrawVertices(const SpriteVertex *vertices)
{
	if (g_numSprites >= MAX_SPRITES)
		DrawSprites();
	g_copyMemory(g_nextSprite, vertices, 4 * sizeof(SpriteVertex));
	g_nextSprite += 4;
	g_numSprites++;
}

// FUNCTION: FLATOUT 0x005071b0
// name: inferred - a rectangle parallel to the edges of the screen
void RenderDevice::DrawQuad(const Quad &quad)
{
	if (g_numSprites >= MAX_SPRITES)
		DrawSprites();
	SpriteVertex *vertex = g_nextSprite;
	vertex[0].m_position.x = quad.m_left;
	vertex[0].m_position.y = quad.m_top;
	vertex[0].m_position.z = 1.0f;
	vertex[0].m_color = quad.m_color.m_value;
	vertex[0].m_u = quad.m_sourceLeft;
	vertex[0].m_v = quad.m_sourceTop;
	vertex[1].m_position.x = quad.m_right;
	vertex[1].m_position.y = quad.m_top;
	vertex[1].m_position.z = 1.0f;
	vertex[1].m_color = quad.m_color.m_value;
	vertex[1].m_u = quad.m_sourceRight;
	vertex[1].m_v = quad.m_sourceTop;
	vertex[2].m_position.x = quad.m_right;
	vertex[2].m_position.y = quad.m_bottom;
	vertex[2].m_position.z = 1.0f;
	vertex[2].m_color = quad.m_color.m_value;
	vertex[2].m_u = quad.m_sourceRight;
	vertex[2].m_v = quad.m_sourceBottom;
	vertex[3].m_position.x = quad.m_left;
	vertex[3].m_position.y = quad.m_bottom;
	vertex[3].m_position.z = 1.0f;
	vertex[3].m_color = quad.m_color.m_value;
	vertex[3].m_u = quad.m_sourceLeft;
	vertex[3].m_v = quad.m_sourceBottom;
	g_nextSprite += 4;
	g_numSprites++;
}

// FUNCTION: FLATOUT 0x00507270
// name: inferred - copies the collected sprites to the dynamic vertex buffer and draws them with the current material
void RenderDevice::DrawSprites()
{
	if (g_numSprites)
	{
		VertexBuffer *buffer = GetDynamicVertexBuffer(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, sizeof(SpriteVertex));
		unsigned int numVertices = g_numSprites * 4;
		unsigned int size = numVertices * sizeof(SpriteVertex);
		void *vertices = buffer->Lock(size);
		if (vertices)
		{
			g_copyMemory(vertices, m_sprites, size);
			int firstVertex = buffer->m_firstVertex;
			buffer->Unlock();
			IDirect3DVertexBuffer9 *source = buffer->m_buffer;
			if (source != g_streamSource || g_streamStride != sizeof(SpriteVertex))
				g_direct3DDevice->SetStreamSource(0, source, 0, sizeof(SpriteVertex));
			g_streamSource = source;
			g_streamStride = sizeof(SpriteVertex);
			IDirect3DIndexBuffer9 *indices = g_quadIndices->m_buffer;
			if (g_indices != indices)
				g_direct3DDevice->SetIndices(indices);
			g_indices = indices;
			Unk84(0);
			unsigned int numPasses = BeginMaterial(g_spriteMaterial);
			for (unsigned int i = 0; i < numPasses; i++)
			{
				BeginPass(i);
				g_direct3DDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, firstVertex, 0, numVertices, 0, numVertices / 2);
			}
			EndMaterial();
		}
		g_nextSprite = m_sprites;
		g_numSprites = 0;
	}
}

// FUNCTION: FLATOUT 0x005073b0
// name: inferred - starts the shader of the material, returns the number of passes
int RenderDevice::BeginMaterial(Material *material)
{
	Shader *shader = material->m_shader;
	if (!shader)
		shader = GetShader(SHADER_SPRITE);
	return shader->Begin(material);
}

// FUNCTION: FLATOUT 0x005073e0
// name: inferred - ends the current shader
void RenderDevice::EndMaterial()
{
	if (g_shader)
		g_shader->End();
	g_shader = NULL;
	g_unk6C493C = 0;
}

// FUNCTION: FLATOUT 0x00507400
// name: inferred - passes the call on to the current shader
void RenderDevice::BeginPass(int pass)
{
	if (g_shader)
		g_shader->BeginPass(pass);
}

// FUNCTION: FLATOUT 0x00507420
// name: inferred - draws the sprites that still belong to the old material
void RenderDevice::SetMaterial(Material *material)
{
	if (g_numSprites)
		DrawSprites();
	g_spriteMaterial = material;
}

// FUNCTION: FLATOUT 0x00507450
// name: inferred - stores the value
void RenderDevice::SetUnk6C4960(Shader *value)
{
	g_unk6C4960 = value;
}

// FUNCTION: FLATOUT 0x00507460
// name: inferred - colour and direction of the light for the shaders
void RenderDevice::SetSun(const Light *light, int unused)
{
	D3DLIGHT9 values;
	values.Diffuse.r = light->m_diffuse.x * light->m_unk14C;
	values.Diffuse.g = light->m_diffuse.y * light->m_unk14C;
	values.Diffuse.b = light->m_diffuse.z * light->m_unk14C;
	g_unk6C49A0.Set(values.Diffuse.r, values.Diffuse.g, values.Diffuse.b, 1.0f);
	values.Direction.x = light->m_worldMatrix.m[2][0];
	values.Direction.y = light->m_worldMatrix.m[2][1];
	values.Direction.z = light->m_worldMatrix.m[2][2];
	g_lightDirection = Vector3(values.Direction.x, values.Direction.y, values.Direction.z);
	g_vertexConstants[20].x = -g_lightDirection.x;
	g_vertexConstants[20].y = -g_lightDirection.y;
	g_vertexConstants[20].z = -g_lightDirection.z;
	g_pixelConstants[1].x = -g_lightDirection.x;
	g_pixelConstants[1].y = -g_lightDirection.y;
	g_pixelConstants[1].z = -g_lightDirection.z;
	g_lightChanged = 1;
}

// FUNCTION: FLATOUT 0x00507530
// name: inferred - calls slot 33 with 0
void RenderDevice::Unk80()
{
	Unk84(0);
}

// FUNCTION: FLATOUT 0x00507540
// name: inferred - two vectors, the shaders 0x50d9a0 read them again when the flag is set
void RenderDevice::SetLight(const Vector4 &a, const Vector4 &b)
{
	g_light[0] = b;
	g_light[1] = a;
	g_lightChanged = 1;
}

// FUNCTION: FLATOUT 0x005075a0
// name: inferred - constant 22 of the vertex shaders
void RenderDevice::SetUnk6C4B40(const Vector4 &value)
{
	g_vertexConstants[22] = value;
	g_direct3DDevice->SetVertexShaderConstantF(22, &g_vertexConstants[22].x, 1);
}

// FUNCTION: FLATOUT 0x005075f0
// name: inferred - constants 0 to 9 of the vertex shaders: the matrix to the screen, the world matrix, position and direction of the camera
void Shader::SetTransform()
{
	if (g_transformChanged)
	{
		g_transformChanged = 0;
		g_unk6C5074 = 0;
		float constants[10][4];
		Matrix &screen = *(Matrix *)constants;
		screen.SetProduct(g_worldMatrix, g_unk6C5170);
		screen *= g_projection;
		Transpose(screen);
		constants[4][0] = g_worldMatrix.m[0][0];
		constants[4][1] = g_worldMatrix.m[1][0];
		constants[4][2] = g_worldMatrix.m[2][0];
		constants[4][3] = g_worldMatrix.m[3][0];
		constants[5][0] = g_worldMatrix.m[0][1];
		constants[5][1] = g_worldMatrix.m[1][1];
		constants[5][2] = g_worldMatrix.m[2][1];
		constants[5][3] = g_worldMatrix.m[3][1];
		constants[6][0] = g_worldMatrix.m[0][2];
		constants[6][1] = g_worldMatrix.m[1][2];
		constants[6][2] = g_worldMatrix.m[2][2];
		constants[6][3] = g_worldMatrix.m[3][2];
		constants[7][0] = g_worldMatrix.m[0][3];
		constants[7][1] = g_worldMatrix.m[1][3];
		constants[7][2] = g_worldMatrix.m[2][3];
		constants[7][3] = g_worldMatrix.m[3][3];
		constants[8][0] = g_unk6C5130.m[3][0];
		constants[8][1] = g_unk6C5130.m[3][1];
		constants[8][2] = g_unk6C5130.m[3][2];
		constants[8][3] = 0.0f;
		constants[9][0] = g_unk6C5130.m[2][0];
		constants[9][1] = g_unk6C5130.m[2][1];
		constants[9][2] = g_unk6C5130.m[2][2];
		constants[9][3] = 0.0f;
		g_direct3DDevice->SetVertexShaderConstantF(0, constants[0], 10);
	}
}

// FUNCTION: FLATOUT 0x005077c0
// name: inferred - identity, set only once
void RenderDevice::ResetWorldMatrix()
{
	if (!g_worldIsIdentity)
	{
		g_worldMatrix = g_identity;
		g_worldIsIdentity = 1;
		g_transformChanged = 1;
	}
}

// FUNCTION: FLATOUT 0x005077f0
// name: inferred - stores the matrix
void RenderDevice::SetWorldMatrix(const Matrix &matrix)
{
	g_worldMatrix = matrix;
	g_worldIsIdentity = 0;
	g_transformChanged = 1;
}

// FUNCTION: FLATOUT 0x00507820
// name: inferred - keeps the place of the camera, its inverse for the drawing and a level direction to its side.
// The original has inline assembly for the cross product, written in C++, stays OPEN
void RenderDevice::SetCameraMatrix(const Matrix &camera)
{
	Vector3 up(0.0f, 1.0f, 0.0f);
	SetCross(g_unk6C4968, up, *(const Vector3 *)camera.m[2]);
	float square = g_unk6C4968.LengthSquared();
	if (square > 0.000001f)
		g_unk6C4968 *= 1.0f / sqrtf(square);
	else
		g_unk6C4968 = Vector3(1.0f, 0.0f, 0.0f);
	g_unk6C5130 = camera;
	g_unk6C5170.SetInverseColumn(0, camera);
	g_unk6C5170.SetInverseColumn(1, camera);
	g_unk6C5170.SetInverseColumn(2, camera);
	g_unk6C5170.SetLastColumn();
	g_transformChanged = 1;
}

// FUNCTION: FLATOUT 0x00507a00
// name: inferred - keeps the volume and makes the projection from it, the same matrices as ViewVolume::GetProjection
void RenderDevice::SetProjection(const ViewVolume &volume)
{
	g_viewVolume = volume;
	g_transformChanged = 1;
	g_nearDistance = volume.m_near;
	g_farDistance = volume.m_far;
	g_unk6BFD7C = g_unk6BFD88 = 1.0f / volume.m_far;
	if (!volume.m_orthographic)
	{
		float size = 2.0f * g_viewVolume.m_near;
		g_projection.m[0][0] = size / (g_viewVolume.m_right - g_viewVolume.m_left);
		g_projection.m[0][1] = 0.0f;
		g_projection.m[0][2] = 0.0f;
		g_projection.m[0][3] = 0.0f;
		g_projection.m[1][0] = 0.0f;
		g_projection.m[1][1] = size / (g_viewVolume.m_top - g_viewVolume.m_bottom);
		g_projection.m[1][2] = 0.0f;
		g_projection.m[1][3] = 0.0f;
		g_projection.m[2][0] = (g_viewVolume.m_left + g_viewVolume.m_right) / (g_viewVolume.m_left - g_viewVolume.m_right);
		g_projection.m[2][1] = (g_viewVolume.m_bottom + g_viewVolume.m_top) / (g_viewVolume.m_bottom - g_viewVolume.m_top);
		g_projection.m[2][2] = g_viewVolume.m_far / (g_viewVolume.m_far - g_viewVolume.m_near);
		g_projection.m[2][3] = 1.0f;
		g_projection.m[3][0] = 0.0f;
		g_projection.m[3][1] = 0.0f;
		g_projection.m[3][2] = g_viewVolume.m_far * g_viewVolume.m_near / (g_viewVolume.m_near - g_viewVolume.m_far);
		g_projection.m[3][3] = 0.0f;
	}
	else
	{
		g_projection.m[0][0] = 2.0f / (g_viewVolume.m_right - g_viewVolume.m_left);
		g_projection.m[0][1] = 0.0f;
		g_projection.m[0][2] = 0.0f;
		g_projection.m[0][3] = 0.0f;
		g_projection.m[1][0] = 0.0f;
		g_projection.m[1][1] = 2.0f / (g_viewVolume.m_top - g_viewVolume.m_bottom);
		g_projection.m[1][2] = 0.0f;
		g_projection.m[1][3] = 0.0f;
		g_projection.m[2][0] = 0.0f;
		g_projection.m[2][1] = 0.0f;
		g_projection.m[2][2] = 1.0f / (g_viewVolume.m_far - g_viewVolume.m_near);
		g_projection.m[2][3] = 0.0f;
		g_projection.m[3][0] = (g_viewVolume.m_left + g_viewVolume.m_right) / (g_viewVolume.m_left - g_viewVolume.m_right);
		g_projection.m[3][1] = (g_viewVolume.m_bottom + g_viewVolume.m_top) / (g_viewVolume.m_bottom - g_viewVolume.m_top);
		g_projection.m[3][2] = g_viewVolume.m_near / (g_viewVolume.m_near - g_viewVolume.m_far);
		g_projection.m[3][3] = 1.0f;
	}
	g_direct3DDevice->SetTransform(D3DTS_PROJECTION, (const D3DMATRIX *)&g_projection);
	g_projection22 = g_projection.m[2][2];
	g_projection32 = g_projection.m[3][2];
}

// FUNCTION: FLATOUT 0x00507c60
// name: inferred - address of the variable
const Matrix *RenderDevice::GetWorldMatrix()
{
	return &g_worldMatrix;
}

// FUNCTION: FLATOUT 0x00507c70
// name: inferred - address of the variable
const Matrix *RenderDevice::GetUnk6C5170()
{
	return &g_unk6C5170;
}

// FUNCTION: FLATOUT 0x00507c80
// name: inferred - address of the variable
const Matrix *RenderDevice::GetUnk6C5130()
{
	return &g_unk6C5130;
}

// FUNCTION: FLATOUT 0x00507c90
// name: inferred - address of the variable
const Matrix *RenderDevice::GetProjection()
{
	return &g_projection;
}

// FUNCTION: FLATOUT 0x00507ca0
// name: inferred - address of the variable
const ViewVolume *RenderDevice::GetViewVolume()
{
	return &g_viewVolume;
}

// FUNCTION: FLATOUT 0x00507cb0
// name: inferred - the current shader draws
void RenderDevice::Draw(DrawCall *call, int unused)
{
	g_shader->Draw(call, unused);
}

// FUNCTION: FLATOUT 0x00507cc0
// name: inferred - collected until DrawLines
void RenderDevice::AddLine(const Vector3 &from, const Vector3 &to, const DWORD &color)
{
	m_lines.Add(from, to, color);
}

// FUNCTION: FLATOUT 0x00507ce0
// name: inferred - collected until DrawLines
void RenderDevice::AddLine(const Vector3 &from, const DWORD &fromColor, const Vector3 &to, const DWORD &toColor)
{
	m_lines.Add(from, fromColor, to, toColor);
}

// FUNCTION: FLATOUT 0x00507d10
// name: inferred - the first of the dynamic buffers, prepared for the format
VertexBuffer *RenderDevice::GetDynamicVertexBuffer(DWORD format, int vertexSize)
{
	VertexBuffer *buffer = g_dynamicVertexBuffers[0];
	buffer->SetFormat(format, vertexSize);
	return buffer;
}

// FUNCTION: FLATOUT 0x00507d70
// name: inferred - returns the variable
IndexBuffer *RenderDevice::GetDynamicIndexBuffer()
{
	return g_dynamicIndices;
}

// FUNCTION: FLATOUT 0x00507d80
// name: inferred - 0x507270 draws its quads with these indices
IndexBuffer *RenderDevice::GetQuadIndices()
{
	return g_quadIndices;
}

// FUNCTION: FLATOUT 0x00507d90
// name: inferred - the buffer goes into the list of the device
VertexBuffer *RenderDevice::CreateVertexBuffer(DWORD format, int vertexSize, int numVertices, DWORD usage, D3DPOOL pool)
{
	VertexBuffer *buffer = new VertexBuffer(format, vertexSize, numVertices, usage, pool);
	m_vertexBuffers.Add(buffer);
	return buffer;
}

// FUNCTION: FLATOUT 0x00507e60
// name: inferred - the buffer goes into the list of the device
IndexBuffer *RenderDevice::CreateIndexBuffer(int numIndices, DWORD usage, D3DPOOL pool)
{
	IndexBuffer *buffer = new IndexBuffer(numIndices, usage, pool);
	m_indexBuffers.Add(buffer);
	return buffer;
}

// FUNCTION: FLATOUT 0x00507f20
// name: inferred - before IDirect3DDevice9::Reset
void RenderDevice::FreeLostBuffers()
{
	for (ListNode<VertexBuffer *> *vertexNode = m_vertexBuffers.m_next; vertexNode != &m_vertexBuffers; vertexNode = vertexNode->m_next)
	{
		VertexBuffer *vertexBuffer = vertexNode->m_item;
		if (vertexBuffer->m_pool == D3DPOOL_DEFAULT)
			vertexBuffer->Free();
	}
	for (ListNode<IndexBuffer *> *indexNode = m_indexBuffers.m_next; indexNode != &m_indexBuffers; indexNode = indexNode->m_next)
	{
		IndexBuffer *indexBuffer = indexNode->m_item;
		if (indexBuffer->m_pool == D3DPOOL_DEFAULT)
			indexBuffer->Free();
	}
	for (VertexBuffer **buffer = g_dynamicVertexBuffers.m_begin; buffer != g_dynamicVertexBuffers.m_end; buffer++)
	{
		if ((*buffer)->m_pool == D3DPOOL_DEFAULT)
			(*buffer)->Free();
	}
	if (g_dynamicIndices && g_dynamicIndices->m_pool == D3DPOOL_DEFAULT)
		g_dynamicIndices->Free();
}

// FUNCTION: FLATOUT 0x00508050
// name: inferred - after IDirect3DDevice9::Reset, without the contents
void RenderDevice::RestoreBuffers()
{
	for (ListNode<VertexBuffer *> *vertexNode = m_vertexBuffers.m_next; vertexNode != &m_vertexBuffers; vertexNode = vertexNode->m_next)
	{
		VertexBuffer *vertexBuffer = vertexNode->m_item;
		if (vertexBuffer->m_pool == D3DPOOL_DEFAULT)
			vertexBuffer->Create();
	}
	for (ListNode<IndexBuffer *> *indexNode = m_indexBuffers.m_next; indexNode != &m_indexBuffers; indexNode = indexNode->m_next)
	{
		IndexBuffer *indexBuffer = indexNode->m_item;
		if (indexBuffer->m_pool == D3DPOOL_DEFAULT)
			indexBuffer->Create();
	}
	if (g_dynamicVertexBuffers.GetCount())
	{
		for (unsigned int i = 0; i < g_dynamicVertexBuffers.GetCount(); i++)
			g_dynamicVertexBuffers[i]->Create();
	}
	if (g_dynamicIndices && g_dynamicIndices->m_pool == D3DPOOL_DEFAULT)
		g_dynamicIndices->Create();
}

// FUNCTION: FLATOUT 0x00508210
// name: inferred - the dynamic buffers and the indices of 4096 rectangles, two triangles each
void RenderDevice::CreateDynamicBuffers()
{
	if (!g_dynamicIndices)
		g_dynamicIndices = new IndexBuffer(0x10000, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DPOOL_DEFAULT);
	if (!g_dynamicVertexBuffers.GetCount())
		g_dynamicVertexBuffers.Add(new VertexBuffer(D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX1, 32, 0x8000, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DPOOL_DEFAULT));
	if (!g_quadIndices)
	{
		IndexBuffer *buffer = new IndexBuffer(4096 * 6, D3DUSAGE_WRITEONLY, D3DPOOL_MANAGED);
		unsigned short *indices = (unsigned short *)buffer->Lock(0, 0, 0);
		int vertex = 0;
		for (int i = 0; i < 4096; i++)
		{
			indices[0] = (unsigned short)vertex;
			indices[1] = (unsigned short)(vertex + 1);
			indices[2] = (unsigned short)(vertex + 2);
			indices[3] = (unsigned short)vertex;
			indices[4] = (unsigned short)(vertex + 2);
			indices[5] = (unsigned short)(vertex + 3);
			indices += 6;
			vertex += 4;
		}
		buffer->Unlock();
		g_quadIndices = buffer;
	}
}

// FUNCTION: FLATOUT 0x00508340
// name: inferred - releases all vertex and index buffers
void RenderDevice::FreeBuffers()
{
	if (m_vertexBuffers.m_count || m_indexBuffers.m_count)
	{
		for (ListNode<VertexBuffer *> *vertexNode = m_vertexBuffers.m_next; vertexNode != &m_vertexBuffers; vertexNode = vertexNode->m_next)
			vertexNode->m_item->Release();
		m_vertexBuffers.Clear();
		for (ListNode<IndexBuffer *> *indexNode = m_indexBuffers.m_next; indexNode != &m_indexBuffers; indexNode = indexNode->m_next)
			indexNode->m_item->Release();
		m_indexBuffers.Clear();
	}
	for (unsigned int i = 0; i < g_dynamicVertexBuffers.GetCount(); i++)
		g_dynamicVertexBuffers[i]->Release();
	if (g_dynamicIndices)
		g_dynamicIndices->Release();
	g_dynamicIndices = NULL;
	g_dynamicVertexBuffers.Clear();
	if (g_quadIndices)
		g_quadIndices->Release();
	g_quadIndices = NULL;
}

// FUNCTION: FLATOUT 0x00508490
// name: inferred - a shader that is there already is used again, otherwise the effect is compiled
Shader *RenderDevice::LoadShader(const char *type, const char *fileName, int priority)
{
	for (int i = 0; i < m_shaders.GetCount(); i++)
	{
		Shader *shader = m_shaders[i];
		if (!_stricmp(shader->m_type.c_str(), type) && !_stricmp(shader->m_name.c_str(), fileName))
			return shader;
	}

	ID3DXBuffer *errors = NULL;
	ID3DXEffect *effect = NULL;
	File file(fileName, STREAM_READ | FILE_UNK8);
	int size = file.GetSize();
	void *text = malloc(size);
	file.Read(text, size);
	file.Close();
	if (SUCCEEDED(D3DXCreateEffect(g_direct3DDevice, text, size, NULL, NULL, 0, NULL, &effect, &errors)))
	{
		D3DXHANDLE technique;
		if (FAILED(effect->FindNextValidTechnique(NULL, &technique)))
			effect->Release();
		else
		{
			effect->SetTechnique(technique);
			D3DXTECHNIQUE_DESC description;
			effect->GetTechniqueDesc(technique, &description);
		}
	}
	else
		FatalError("Failed to create effect: %s", fileName);
	if (errors)
		errors->Release();
	free(text);

	Shader *shader;
	if (!_stricmp(type, "Dynamic"))
		shader = new DynamicShader(effect, fileName, priority);
	else if (!_stricmp(type, "CustomColor"))
		shader = new CustomColorShader(effect, fileName, priority);
	else if (!_stricmp(type, "Skinned"))
		shader = new SkinnedShader(effect, fileName, priority);
	else if (!_stricmp(type, "Water"))
		shader = new WaterShader(effect, fileName, priority);
	else
	{
		_stricmp(type, "Default");	// evidence: 0x508919 calls it and drops the result
		shader = new Shader(effect, fileName, priority);
	}
	m_shaders.Add(shader);
	return shader;
}

// FUNCTION: FLATOUT 0x00508a60
// name: inferred - loads the list "Shaders" of a script, the effects lie in the directory
void RenderDevice::LoadShaders(const char *fileName, const char *directory)
{
	LuaState lua("unnamed");
	lua.RunFile(fileName, 0);
	String type;
	String path;
	LuaValue shaders = lua["Shaders"];
	int count = shaders.GetCount();
	for (int i = 0; i < count; i++)
	{
		LuaStackGuard guard(lua.m_state);
		LuaValue shader = shaders[i + 1];
		type = shader.GetString("ClassName");
		path = directory;
		path += shader.GetString("EffectFile");
		int priority = shader.GetInt("Priority");
		int opaqueLayer = shader.GetInt("OLayer");
		int transparentLayer = shader.GetInt("TLayer");
		m_shaderTable[i] = LoadShader(type.c_str(), path.c_str(), priority);
		m_unk2C8[i][0] = opaqueLayer;
		m_unk2C8[i][1] = transparentLayer;
	}
	g_unk6C4960 = m_shaderTable[SHADER_SPRITE];
	g_unk6C4964 = m_shaderTable[16];
}

// FUNCTION: FLATOUT 0x00508d50
// name: inferred - by number, 0x5073b0 asks for 15
Shader *RenderDevice::GetShader(int shader)
{
	return m_shaderTable[shader];
}

// FUNCTION: FLATOUT 0x00508d60
// name: inferred - first value of the pair
int RenderDevice::GetUnk2C8(int index)
{
	return m_unk2C8[index][0];
}

// FUNCTION: FLATOUT 0x00508d70
// name: inferred - second value of the pair
int RenderDevice::GetUnk2CC(int index)
{
	return m_unk2C8[index][1];
}

// FUNCTION: FLATOUT 0x00508d80
// name: inferred - ID3DXEffect::OnLostDevice for all shaders
void RenderDevice::LoseShaders()
{
	for (int i = 0; i < m_shaders.GetCount(); i++)
		m_shaders[i]->OnLostDevice();
}

// FUNCTION: FLATOUT 0x00508dd0
// name: inferred - ID3DXEffect::OnResetDevice for all shaders
void RenderDevice::ResetShaders()
{
	for (int i = 0; i < m_shaders.GetCount(); i++)
		m_shaders[i]->OnResetDevice();
}

// FUNCTION: FLATOUT 0x00508e20
// name: inferred - deletes all shaders of the array
void RenderDevice::DeleteShaders()
{
	for (int i = 0; i < m_shaders.GetCount(); i++)
		delete m_shaders[i];
	m_shaders.Clear();
}

// FOLDED: FLATOUT 0x005df660 ?Unk84@RenderDevice@@UAEXH@Z
// name: inferred - does nothing here, the vtable of RenderDevice has this address in the slot at 0x84
void RenderDevice::Unk84(int a)
{
}
