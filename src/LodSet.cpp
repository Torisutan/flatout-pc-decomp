// File name: inferred, see LodSet.h.
#include "LodSet.h"

// FUNCTION: FLATOUT 0x004f03a0
// name: inferred - appends a model
void LodSet::Add(Model *model, float distance)
{
	Lod &lod = m_lods[m_numLods];
	lod.m_distance = distance;
	lod.m_model = model;
	m_numLods++;
}

// FUNCTION: FLATOUT 0x004f03c0
// name: inferred - the last model whose distance is reached, compared as squares
Model *LodSet::Select(float distanceSquared) const
{
	if (m_fixedLod != -1)
		return m_lods[m_fixedLod].m_model;
	Model *model = m_lods[0].m_model;
	for (int i = 1; i < m_numLods; i++)
	{
		float distance = m_lods[i].m_distance;
		if (distanceSquared > distance * distance)
			model = m_lods[i].m_model;
		else
			break;
	}
	return model;
}
