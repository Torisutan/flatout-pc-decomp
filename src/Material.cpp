// Drawing state with a texture and colours.
// File name: inferred (see Material.h).
#include "Material.h"

// FUNCTION: FLATOUT 0x004efab0
// name: inferred - constructor, start values and a name
Material::Material(const char *name) : m_name(name)
{
	Reset();
}

// FUNCTION: FLATOUT 0x004efbf0
// name: inferred - start values
void Material::Reset()
{
	m_texture = NULL;
	m_unk4 = 0;
	m_unk8 = 0;
	m_unkC = 0;
	m_shader = NULL;
	m_unk14 = 0;
	m_unk18 = 8;
	m_unk20.Set(1.0f, 1.0f, 1.0f, 1.0f);
	m_unk30.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_unk50.Set(1.0f, 1.0f, 1.0f, 1.0f);
	m_unk40.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_unk60 = 0.0f;
	m_unk64 = -1;
	m_flags = 0;
	m_unk94 = 0;
	m_unk88 = 0;
	m_unk8C = 15;
	m_unk90 = 0;
}
