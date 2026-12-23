// File name: string, see SkyDome.h.
#include "RenderDevice.h"
#include "SkyDome.h"

// FUNCTION: FLATOUT 0x004d3480
// name: string - see SkyDome.h, nothing is built yet
SkyDome::SkyDome()
{
	m_unk1848 = 0;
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
