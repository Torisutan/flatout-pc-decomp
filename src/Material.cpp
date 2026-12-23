// Drawing state with a texture and colours.
// File name: inferred (see Material.h).
#include "Material.h"

// FUNCTION: FLATOUT 0x004efab0
// name: inferred - constructor, start values and a name
Material::Material(const char *name) : m_name(name)
{
	Reset();
}

// FUNCTION: FLATOUT 0x004efaf0
// name: inferred - copy constructor, the name is made empty before the first member is copied. It lies between the functions of this file, not at
// its first caller like the generated destructor 0x41d650, so it was written out
Material::Material(const Material &material)
{
	m_texture = material.m_texture;
	m_unk4 = material.m_unk4;
	m_unk8 = material.m_unk8;
	m_unkC = material.m_unkC;
	m_shader = material.m_shader;
	m_unk14 = material.m_unk14;
	m_unk18 = material.m_unk18;
	m_unk20 = material.m_unk20;
	m_unk30 = material.m_unk30;
	m_unk40 = material.m_unk40;
	m_unk50 = material.m_unk50;
	m_unk60 = material.m_unk60;
	m_unk64 = material.m_unk64;
	m_flags = material.m_flags;
	m_name = material.m_name;
	m_unk88 = material.m_unk88;
	m_unk8C = material.m_unk8C;
	m_unk90 = material.m_unk90;
	m_sortKey = material.m_sortKey;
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
	m_sortKey = 0;
	m_unk88 = 0;
	m_unk8C = 15;
	m_unk90 = 0;
}
