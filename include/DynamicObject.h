// Movable object of the track.
// File name: inferred (class with vtable 0x65dc88, constructed by 0x426df0).
#ifndef DYNAMICOBJECT_H
#define DYNAMICOBJECT_H

#include <string>
#include "VectorMath.h"

class DynamicObject;

typedef void (*BodyCallback)(void *world, DynamicObject *object);

// name: inferred - simulated body, constructed by 0x4ab860. 0x4b3e20 clears the force and calls the callback with the object.
class RigidBody
{
public:
	RigidBody();	// 0x004ab860
	~RigidBody();	// 0x004ab9d0

	// name: inferred - inlined in 0x426f30, bit 0x20 belongs to the box
	void SetBox(const Vector3 &center, const Vector3 &halfSize)
	{
		m_boxCenter = center;
		m_boxHalfSize = halfSize;
		m_flags |= 0x20;
	}

	// name: inferred - inlined in 0x426f30, keeps matrix and quaternion equal
	void SetMatrix(const Matrix &matrix)
	{
		m_matrix = matrix;
		matrix.GetRotation(m_rotation);
		m_flags |= 0x10;
	}

	Matrix m_matrix;			// +0x000
	int m_unk40[24];			// +0x040
	int m_unkA0;				// +0x0A0
	int m_unkA4;				// +0x0A4
	int m_unkA8;				// +0x0A8
	int m_unkAC[2];				// +0x0AC
	unsigned int m_flags;		// +0x0B4
	Vector3 m_boxCenter;		// +0x0B8
	Vector3 m_boxHalfSize;		// +0x0C4
	int m_unkD0[8];				// +0x0D0
	Quaternion m_rotation;		// +0x0F0
	int m_unk100[12];			// +0x100
	Vector3 m_force;			// +0x130
	int m_unk13C[4];			// +0x13C
	float m_mass;				// +0x14C
	int m_unk150[16];			// +0x150
	DynamicObject *m_object;	// +0x190
	int m_unk194;				// +0x194
	BodyCallback m_applyForces;	// +0x198
	BodyCallback m_moved;		// +0x19C
	int m_unk1A0[16];			// +0x1A0
};

// name: inferred - inlined in 0x4288f0 and 0x428c00
inline void SetTranslation(Matrix &matrix, const Vector3 &position)
{
	matrix.m[3][0] = position.x;
	matrix.m[3][1] = position.y;
	matrix.m[3][2] = position.z;
}

// name: inferred - element of the tree of drawn things
class ObjectNode
{
public:
	void Detach();

	// name: inferred - inlined in 0x428c00 and 0x426db0
	void SetParent(ObjectNode *parent)
	{
		if (m_parent)
			Detach();
		m_next = parent->m_firstChild;
		m_parent = parent;
		parent->m_firstChild = this;
	}

	int m_unk0[5];				// +0x00
	Vector3 m_boxMin;			// +0x14
	Vector3 m_boxMax;			// +0x20
	int m_unk2C[5];				// +0x2C
	Matrix m_matrix;			// +0x40
	int m_unk80[16];			// +0x80
	ObjectNode *m_parent;		// +0xC0
	ObjectNode *m_firstChild;	// +0xC4
	ObjectNode *m_next;			// +0xC8
};

// name: inferred - owner of the objects, 0x41ed90 searches its list of them
class Track
{
public:
	int m_unk0[84];				// +0x000
	RigidBody m_body;			// +0x150
	int m_unk330[6];			// +0x330
	ObjectNode *m_rootNode;		// +0x348
};

// name: inferred - constructed as one part before the string behind it in 0x417180 and 0x426df0
struct ObjectState
{
	ObjectState()
	{
		m_unk1 = 255;
		m_unk2 = 255;
		m_unk0 = true;
		m_unk4 = 0;
		m_unk3 = 0;
		m_unk8.Clear();
	}

	bool m_unk0;				// +0x00
	unsigned char m_unk1;		// +0x01
	unsigned char m_unk2;		// +0x02
	unsigned char m_unk3;		// +0x03
	int m_unk4;					// +0x04
	Vector3 m_unk8;				// +0x08
};

// VTABLE: FLATOUT 0x0065dc88
// name: inferred - the aligned matrix makes the members start at +0x010
class DynamicObject
{
public:
	DynamicObject();
	DynamicObject(Track *track, ObjectNode *node, int a, int b, int c);
	void Init(Track *track, ObjectNode *node);
	virtual ~DynamicObject();							// 0x00426e80
	virtual void SetUnk34C(const Vector3 &value);
	virtual void Unk8();								// 0x00427900
	virtual void Reset();
	virtual void ShowAtStart();
	virtual void Unk14(int a);							// 0x00428c80
	virtual void Unk18(int a);							// 0x00417b10
	virtual void Unk1C();								// 0x00428d30
	virtual void Unk20();								// 0x00427e90
	virtual void Unk24();								// 0x004286a0
	virtual void Unk28();								// 0x00428980
	virtual void Unk2C();								// 0x00428a70
	virtual void Unk30(int a, int b, int c);			// 0x004270c0

	int m_unk10;				// +0x010
	ObjectNode *m_unk14;		// +0x014
	int m_unk18[5];				// +0x018
	int m_unk2C[15];			// +0x02C
	int m_unk68;				// +0x068
	int m_unk6C[15];			// +0x06C
	Vector3 m_unkA8;			// +0x0A8
	Vector3 m_unkB4;			// +0x0B4
	Vector3 m_unkC0;			// +0x0C0
	ObjectState m_state;		// +0x0CC
	std::string m_unkE0;		// +0x0E0
	ObjectNode *m_parentNode;	// +0x0FC
	Track *m_track;				// +0x100
	int m_unk104[3];			// +0x104
	RigidBody m_body;			// +0x110
	ObjectNode *m_node;			// +0x2F0
	int m_unk2F4[3];			// +0x2F4
	Matrix m_startMatrix;		// +0x300
	Vector3 m_startPosition;	// +0x340
	Vector3 m_unk34C;			// +0x34C
	int m_unk358;				// +0x358
	int m_unk35C[3];			// +0x35C
	int m_unk368;				// +0x368
};

void ApplyGravity(void *world, DynamicObject *object);
void UpdateNode(void *world, DynamicObject *object);	// 0x004287d0

#endif
