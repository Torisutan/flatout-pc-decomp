// Drawing of a scene with its light and shadows.
// File name: inferred, see SceneRenderer.h.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "SceneRenderer.h"
#include "Settings.h"

int SceneRenderer::s_count;
float SceneRenderer::s_shadowEnd;
float SceneRenderer::s_shadowStart;
float SceneRenderer::s_shadowScale;
int SceneRenderer::s_unk68BDB8;
int SceneRenderer::s_unk68BDBC;
Vector2 SceneRenderer::s_circle[256];
DWORD SceneRenderer::s_vertexFormat;
int SceneRenderer::s_vertexSize;
int SceneRenderer::s_unk694CA0;

// FUNCTION: FLATOUT 0x0047bf60
// name: inferred - constructor
SceneRenderer::SceneRenderer()
{
	char *buffer = (char *)malloc(0x10000);
	char *end = buffer + 0x10000;
	m_buffer = buffer;
	m_bufferCurrent = buffer;
	m_bufferEnd = end;
	ShadowBuffers::SetDetail(g_settings.m_trackDetail);
	m_nodes = NULL;
	m_unk198 = 1;
	InitShadows();
	m_numViewports = 1;
	m_shadows = NULL;
	m_unk1B0 = 0;
}

// FUNCTION: FLATOUT 0x0047bff0
// name: inferred - destructor
SceneRenderer::~SceneRenderer()
{
	s_count--;
	delete[] m_shadows;
	free(m_buffer);
}

// FUNCTION: FLATOUT 0x0047c0b0
// name: inferred - makes the buffers for the shadows
void SceneRenderer::SetNumViewports(int count)
{
	m_numViewports = count;
	m_shadows = new ShadowBuffers[count];
}

// FUNCTION: FLATOUT 0x0047e5f0
// name: inferred - distances of the shadows by the track detail; the first object also fills the tables
void SceneRenderer::InitShadows()
{
	if (s_count == 0)
	{
		if (g_settings.m_trackDetail >= 0 && g_settings.m_trackDetail <= 1)
		{
			m_shadowEnd = 80.0f;
			m_shadowStart = 50.0f;
		}
		else
		{
			m_shadowEnd = 150.0f;
			m_shadowStart = 100.0f;
		}
		s_shadowEnd = m_shadowEnd;
		s_shadowStart = m_shadowStart;
		s_unk68BDB8 = 255;
		s_shadowScale = 1.0f / (s_shadowEnd - s_shadowStart);
		s_unk68BDBC = 1;
		for (int i = 0; i < 256; i++)
		{
			float angle = i * (6.2831855f / 256.0f);
			s_circle[i].x = cosf(angle);
			s_circle[i].y = sinf(angle);
		}
		s_vertexFormat = 0x142;
		s_vertexSize = 0x18;
		s_unk694CA0 = 4;
	}
	s_count++;
}
