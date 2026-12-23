// The same model with less detail for greater distances.
// File name: inferred (0x4f03a0 adds a model, 0x4f03c0 selects one).
#ifndef LODSET_H
#define LODSET_H

class Model;

enum
{
	MAX_LODS = 3
};

// name: inferred - a model and the distance from which it is used
struct Lod
{
	Model *m_model;		// +0x00
	float m_distance;	// +0x04
};

// name: inferred - up to three models, sorted by distance
class LodSet
{
public:
	// name: inferred - expanded in 0x4beff0
	LodSet()
	{
		m_fixedLod = -1;
		m_numLods = 0;
	}
	// name: inferred - expanded in 0x460be0
	void Clear()
	{
		m_numLods = 0;
		m_fixedLod = -1;
	}
	void Add(Model *model, float distance);
	Model *Select(float distanceSquared) const;
	void SetFixedLod(int lod) { m_fixedLod = lod < m_numLods ? lod : m_numLods - 1; }	// expanded in 0x4beff0

	Lod m_lods[MAX_LODS];	// +0x00
	int m_numLods;			// +0x18
	int m_fixedLod;			// +0x1C, -1 to select by distance
};

#endif
