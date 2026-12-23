// File name: inferred, see Water.h.
#include "Water.h"

// FUNCTION: FLATOUT 0x004c6930
// name: inferred - destructor, called by 0x4b9000
Water::~Water()
{
	m_unk0 = 0;
	free(m_unk8);
}

// FUNCTION: FLATOUT 0x004c6970
// name: inferred - puts it at the end of the list
void Water::AddMaterial(Material *material)
{
	m_materials.Add(material);
}
