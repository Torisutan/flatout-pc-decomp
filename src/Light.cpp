// Lights and the buffers for the shadows that they make.
// File name: inferred, see Light.h.
#include "Light.h"

float ShadowBuffers::s_unk694660[2];
float ShadowBuffers::s_fadeEnd[2];
float ShadowBuffers::s_fadeStart[2];
float ShadowBuffers::s_fadeScale[2];

// FUNCTION: FLATOUT 0x004f3320
// name: inferred - a white light with the range 1000 at the origin
void Light::SetDefaults()
{
	m_unkC = 1;
	m_diffuse.x = 1.0f;
	m_diffuse.y = 1.0f;
	m_diffuse.z = 1.0f;
	m_diffuse.w = 1.0f;
	m_specular.x = 0.0f;
	m_specular.y = 0.0f;
	m_specular.z = 0.0f;
	m_specular.w = 0.0f;
	m_ambient.x = 0.0f;
	m_ambient.y = 0.0f;
	m_ambient.z = 0.0f;
	m_ambient.w = 0.0f;
	m_range = 1000.0f;
	m_falloff = 1.0f;
	m_attenuation0 = 0.0f;
	m_attenuation1 = 1.0f;
	m_attenuation2 = 0.0f;
	m_theta = 3.1415927f;
	m_phi = 3.1415927f;
	m_unk14C = 1.0f;
	m_worldMatrix.SetIdentity();
}

// FUNCTION: FLATOUT 0x004f3460
// name: inferred - the argument is the track detail of the settings
void ShadowBuffers::SetDetail(int detail)
{
	switch (detail)
	{
	case 0:
		s_fadeEnd[0] = 1.0f;
		s_fadeEnd[1] = 1.0f;
		s_fadeStart[0] = 0.0f;
		s_fadeStart[1] = 0.0f;
		s_fadeScale[0] = 255.0f;
		s_fadeScale[1] = 255.0f;
		s_unk694660[0] = 400.0f;
		s_unk694660[1] = 200.0f;
		break;
	case 1:
		s_fadeEnd[0] = 85.0f;
		s_fadeEnd[1] = 60.0f;
		s_fadeStart[0] = 45.0f;
		s_fadeStart[1] = 30.0f;
		s_fadeScale[0] = 6.375f;
		s_fadeScale[1] = 8.5f;
		s_unk694660[0] = 400.0f;
		s_unk694660[1] = 200.0f;
		break;
	default:
		s_unk694660[0] = 1024.0f;
		s_unk694660[1] = 256.0f;
		s_fadeEnd[0] = 180.0f;
		s_fadeEnd[1] = 100.0f;
		s_fadeStart[0] = 120.0f;
		s_fadeStart[1] = 60.0f;
		s_fadeScale[0] = 4.25f;
		s_fadeScale[1] = 6.375f;
		break;
	}
}

// FUNCTION: FLATOUT 0x004f37f0
// name: inferred - constructor
ShadowBuffers::ShadowBuffers()
{
	for (int i = 0; i < 20; i++)
		m_buffers[i].Allocate(0x20000);
	m_unk140.Reserve(512);
}
