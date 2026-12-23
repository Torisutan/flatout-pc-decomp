// Shape of a drawn object: parts with one material each.
// File name: string - "SkinModelCache: NO SKIN MODEL FOUND!" 0x664608 calls the shape in a skin a model (0x4bedb0).
#ifndef MODEL_H
#define MODEL_H

#include "Array.h"
#include "RefCounted.h"
#include "VectorMath.h"

class Material;

// name: inferred - 0x34 bytes, vertices and indices that are drawn with one material
class ModelPart
{
public:
	// name: inferred - expanded in 0x4beff0
	ModelPart()
	{
		m_material = NULL;
		m_unk4 = 0;
		m_unk8 = 0x300;
		m_unk18 = 0;
		m_unkC = 0;
		m_unk10 = 0;
		m_unk14 = 4;
		m_unk1A = 0;
		m_unk1C = 0;
		m_unk2C = 0;
		m_unk30 = 0;
		m_unk1E = 0;
		m_unk20 = 0;
		m_unk22 = 0;
		m_unk24 = 0;
		m_unk28 = 0;
	}
	void Copy(const ModelPart &part);	// 0x004f29c0

	Material *m_material;	// +0x00
	int m_unk4;				// +0x04
	int m_unk8;				// +0x08
	int m_unkC;				// +0x0C
	int m_unk10;			// +0x10
	int m_unk14;			// +0x14
	short m_unk18;			// +0x18
	short m_unk1A;			// +0x1A
	short m_unk1C;			// +0x1C
	short m_unk1E;			// +0x1E
	short m_unk20;			// +0x20
	short m_unk22;			// +0x22
	int m_unk24;			// +0x24
	int m_unk28;			// +0x28
	int m_unk2C;			// +0x2C
	int m_unk30;			// +0x30
};

// name: inferred - box and sphere around something
struct Bounds
{
	// name: inferred - a cube around the origin, expanded in 0x46ec70, 0x471170 and 0x479770
	void SetSize(float size)
	{
		m_min = Vector3(-size, -size, -size);
		m_max = Vector3(size, size, size);
		m_center = Vector3(0.0f, 0.0f, 0.0f);
		m_radius = (m_max - m_min).Length() * 0.5f;
	}

	Vector3 m_min;		// +0x00
	Vector3 m_max;		// +0x0C
	Vector3 m_center;	// +0x18
	float m_radius;		// +0x24
};

// INSTANCE: FLATOUT 0x00667014 ??_7Model@@6B@
// INSTANCE: FLATOUT 0x004c47c0 ??_EModel@@UAEPAXI@Z
// name: inferred - 0x40 bytes
class Model : public RefCounted
{
public:
	Model() : m_unk3C(NULL) {}
	virtual ~Model() { delete m_unk3C; }

	Bounds m_bounds;				// +0x08
	Array<ModelPart *> m_parts;		// +0x30
	RefCounted *m_unk3C;			// +0x3C, only its destructor is known
};

#endif
