// File name: string, see Flares.h.
#include "Flares.h"

// FUNCTION: FLATOUT 0x004c73b0
// name: inferred - destructor
Flares::~Flares()
{
	if (m_unk1A4)
	{
		m_unk1A4->Release();
		m_unk1A4 = NULL;
	}
	if (m_unk590)
	{
		m_unk590->Release();
		m_unk590 = NULL;
	}
	if (m_unk4F0.m_texture)
	{
		m_unk4F0.m_texture->Release();
		m_unk4F0.m_texture = NULL;
	}
}
