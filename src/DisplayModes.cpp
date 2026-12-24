// File name: inferred (0x50cb00, 0x50cb60 and 0x50cdb0 fill the list of display modes of an adapter).
#include "RenderDevice.h"
#include <stdlib.h>

// FUNCTION: FLATOUT 0x0050cb00
// name: inferred - for qsort: format downwards, then width and height upwards
int __cdecl CompareModes(const void *a, const void *b)
{
	const DeviceDisplayMode *first = *(DeviceDisplayMode **)a;
	const DeviceDisplayMode *second = *(DeviceDisplayMode **)b;
	if (first->m_displayMode.Format > second->m_displayMode.Format)
		return -1;
	if (first->m_displayMode.Format < second->m_displayMode.Format)
		return 1;
	if (first->m_displayMode.Width < second->m_displayMode.Width)
		return -1;
	if (first->m_displayMode.Width > second->m_displayMode.Width)
		return 1;
	if (first->m_displayMode.Height < second->m_displayMode.Height)
		return -1;
	if (first->m_displayMode.Height > second->m_displayMode.Height)
		return 1;
	return 0;
}

// FUNCTION: FLATOUT 0x0050cb60
// name: inferred - adds the modes of one format and returns their number, the same size with another refresh rate counts once
int RenderDevice::AddModes(D3DFORMAT format)
{
	unsigned int count = g_direct3D->GetAdapterModeCount(m_adapter, format);
	int numAdded = 0;
	for (unsigned int i = 0; i < count; i++)
	{
		D3DDISPLAYMODE displayMode;
		g_direct3D->EnumAdapterModes(m_adapter, format, i, &displayMode);
		if (displayMode.Width < 512 || displayMode.Height < 384)
			continue;
		unsigned int j;
		for (j = 0; j < m_modes.GetCount(); j++)
		{
			DeviceDisplayMode *other = (DeviceDisplayMode *)m_modes[j];
			if (other->m_displayMode.Width == displayMode.Width && other->m_displayMode.Height == displayMode.Height && other->m_displayMode.Format == displayMode.Format)
				break;
		}
		if (j == m_modes.GetCount())
		{
			if (FAILED(g_direct3D->CheckDeviceType(m_adapter, D3DDEVTYPE_HAL, displayMode.Format, displayMode.Format, FALSE)))
				continue;
			int colorDepth;
			switch (displayMode.Format)
			{
			case D3DFMT_X8R8G8B8:
				colorDepth = 32;
				break;
			case D3DFMT_R8G8B8:
				colorDepth = 24;
				break;
			case D3DFMT_R5G6B5:
				colorDepth = 16;
				break;
			case D3DFMT_X1R5G5B5:
				colorDepth = 15;
				break;
			case D3DFMT_R3G3B2:
				colorDepth = 8;
				break;
			default:
				continue;
			}
			DeviceDisplayMode *mode = new DeviceDisplayMode;
			mode->m_displayMode = displayMode;
			mode->m_width = displayMode.Width;
			mode->m_height = displayMode.Height;
			mode->m_colorDepth = colorDepth;
			mode->m_numRefreshRates = 1;
			mode->m_refreshRates[0] = 0;
			mode->m_multisampleTypes = 0;
			m_modes.Add(mode);
			numAdded++;
			if (displayMode.RefreshRate)
			{
				mode->m_numRefreshRates = 2;
				mode->m_refreshRates[1] = displayMode.RefreshRate;
			}
		}
		else if (displayMode.RefreshRate)
		{
			DisplayMode *&mode = m_modes[j];
			mode->m_refreshRates[mode->m_numRefreshRates++] = displayMode.RefreshRate;
		}
	}
	return numAdded;
}

// FUNCTION: FLATOUT 0x0050cdb0
// name: inferred - display modes, caps and name of an adapter
void RenderDevice::Init(unsigned int adapter)
{
	D3DFORMAT formats[4];
	int multisampleTypes[4];
	unsigned int numFormats = 0;
	int compressed = 0;
	unsigned int i;
	unsigned int j;
	m_adapter = adapter;
	if (AddModes(D3DFMT_X8R8G8B8) > 0)
		formats[numFormats++] = D3DFMT_X8R8G8B8;
	if (AddModes(D3DFMT_R5G6B5) > 0)
		formats[numFormats++] = D3DFMT_R5G6B5;
	for (i = 0; i < numFormats; i++)
	{
		if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, formats[i], 0, D3DRTYPE_TEXTURE, D3DFMT_DXT1))
			&& SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, formats[i], 0, D3DRTYPE_TEXTURE, D3DFMT_DXT3))
			&& SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, formats[i], 0, D3DRTYPE_TEXTURE, D3DFMT_DXT5)))
			compressed = 1;
	}
	for (i = 0; i < numFormats; i++)
	{
		multisampleTypes[i] = 0;
		for (j = D3DMULTISAMPLE_2_SAMPLES; j <= D3DMULTISAMPLE_16_SAMPLES; j++)
		{
			if (SUCCEEDED(g_direct3D->CheckDeviceMultiSampleType(m_adapter, D3DDEVTYPE_HAL, formats[i], FALSE, (D3DMULTISAMPLE_TYPE)j, NULL)))
				multisampleTypes[i] |= 1 << j;
		}
	}
	for (i = 0; i < m_modes.GetCount(); i++)
	{
		for (j = 0; j < numFormats; j++)
		{
			DisplayMode *&mode = m_modes[i];
			if (formats[j] == ((DeviceDisplayMode *)mode)->m_displayMode.Format)
			{
				m_modes[i]->m_multisampleTypes = multisampleTypes[j];
				break;
			}
		}
	}
	if (m_modes.GetCount())
		qsort(m_modes.m_begin, m_modes.GetCount(), sizeof(DisplayMode *), CompareModes);
	g_direct3D->GetDeviceCaps(m_adapter, D3DDEVTYPE_HAL, &m_caps);
	if (m_caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT)
		m_adapterCaps.m_flags |= ADAPTER_HARDWARE_TRANSFORM;
	if (m_caps.PixelShaderVersion >= D3DPS_VERSION(1, 1))
		m_adapterCaps.m_flags |= ADAPTER_PIXEL_SHADER;
	if (compressed)
		m_adapterCaps.m_flags |= ADAPTER_COMPRESSED_TEXTURES;
	m_adapterCaps.m_maxAnisotropy = m_caps.MaxAnisotropy;
	D3DADAPTER_IDENTIFIER9 identifier;
	g_direct3D->GetAdapterIdentifier(m_adapter, 0, &identifier);
	m_name = identifier.Description;
	m_identifier = identifier.DeviceIdentifier;
}
