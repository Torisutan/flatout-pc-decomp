// Parts of an object that can be dented.
// File name: inferred (0x42f3c0..0x430140 work on this one type).
#ifndef OBJECTPARTS_H
#define OBJECTPARTS_H

#include "Array.h"
#include "Memory.h"
#include "Model.h"
#include "VectorMath.h"

class File;
class ObjectNode;
class RigidBody;

// name: inferred - point where two bodies touch, 0x428dd0 grows an array of them
struct Contact
{
	Contact() {}
	// INSTANCE: FLATOUT 0x00428d70 ??0Contact@@QAE@ABU0@@Z
	// evidence: 0x428d70 copies the members one by one, not as a block
	Contact(const Contact &contact)
	{
		m_position = contact.m_position;
		m_normal = contact.m_normal;
		m_unk18 = contact.m_unk18;
		m_strength = contact.m_strength;
		m_unk28 = contact.m_unk28;
		m_unk2C = contact.m_unk2C;
		m_unk2E = contact.m_unk2E;
		m_body = contact.m_body;
		m_otherBody = contact.m_otherBody;
	}


	Vector3 m_position;	// +0x00, moved with a matrix in 0x427b60
	Vector3 m_normal;	// +0x0C
	Vector3 m_unk18;	// +0x18
	float m_strength;	// +0x24
	float m_unk28;		// +0x28
	short m_unk2C;		// +0x2C
	short m_unk2E;		// +0x2E
	RigidBody *m_body;		// +0x30
	RigidBody *m_otherBody;	// +0x34
};

// name: inferred - vertex of a model that 0x42ffa0 and 0x430140 write; the colour is there when the format has the flag 0x40 (D3DFVF_DIFFUSE)
struct PartVertex
{
	Vector3 m_position;		// +0x00
	Vector3 m_normal;		// +0x0C
	unsigned int m_color;	// +0x18
};

// name: inferred - what the file of the car holds for each vertex, read in 0x42fc10
struct PartPointData
{
	Vector3 m_position;			// +0x00
	Vector3 m_crushedPosition;	// +0x0C
	Vector3 m_normal;			// +0x18
	Vector3 m_crushedNormal;	// +0x24
};

// name: inferred - direction in four bytes, unpacked in 0x42ffa0 and 0x430140
struct PackedNormal
{
	void Pack(const Vector3 &normal)
	{
		m_x = (int)(normal.x * 1023.0f);
		m_y = (int)(normal.y * 1023.0f);
		m_z = (int)(normal.z * 511.0f);
	}
	Vector3 Unpack() const { return Vector3(m_x * (1.0f / 1023.0f), m_y * (1.0f / 1023.0f), m_z * (1.0f / 511.0f)); }
	void Unpack(Vector3 &normal) const
	{
		normal.x = m_x * (1.0f / 1023.0f);
		normal.y = m_y * (1.0f / 1023.0f);
		normal.z = m_z * (1.0f / 511.0f);
	}

	// one int
	int m_x : 11;
	int m_y : 11;
	int m_z : 10;
};

// name: inferred - place of a vertex when the part is whole, and the way it goes until the part is crushed
struct PartPoint
{
	Vector3 GetPosition() const { return Vector3(m_x * (1.0f / 1024.0f), m_y * (1.0f / 1024.0f), m_z * (1.0f / 1024.0f)); }
	void GetPosition(Vector3 &position) const
	{
		position.x = m_x * (1.0f / 1024.0f);
		position.y = m_y * (1.0f / 1024.0f);
		position.z = m_z * (1.0f / 1024.0f);
	}
	Vector3 GetWay() const { return Vector3(m_wayX * (1.0f / 1024.0f), m_wayY * (1.0f / 1024.0f), m_wayZ * (1.0f / 1024.0f)); }

	short m_damage;				// +0x00, 256 at the end of the way
	unsigned short m_scale;		// +0x02, 64 divided by the length of the way
	int m_wayX : 11;			// this and the next two are the int at +4
	int m_wayY : 10;
	int m_wayZ : 11;
	short m_x;					// +0x08
	short m_y;					// +0x0A
	short m_z;					// +0x0C
	short m_padE;				// +0x0E
	PackedNormal m_normal;			// +0x10
	PackedNormal m_crushedNormal;	// +0x14
};

// name: inferred - a part of an object that can be damaged
class ObjectPart
{
public:
	ObjectPart() : m_damaged(0), m_numPoints(0), m_points(NULL), m_shape(NULL), m_unk24(0.5f) {}
	~ObjectPart()
	{
		free(m_shape->m_memory);
		free(m_points);
	}
	void Read(File &file, DrawCall *shape);	// 0x0042fc10
	void Reset();	// 0x0042ffa0
	void FindNearestPoint(const Vector3 &point, const PartPoint **result, float *distance) const;	// 0x0042f910
	void ExtendBox(Vector3 &min, Vector3 &max) const;	// 0x0042fe90
	int Damage(const Array<Contact> &contacts);	// 0x00430140

	int m_damaged;			// +0x00
	int m_numPoints;		// +0x04
	PartPoint *m_points;	// +0x08
	DrawCall *m_shape;		// +0x0C
	float m_minRadius;		// +0x10
	float m_maxRadius;		// +0x14
	float m_radiusScale;	// +0x18
	float m_minStrength;	// +0x1C
	float m_strengthScale;	// +0x20
	float m_unk24;			// +0x24
};

// name: inferred - 0x42f3c0 deletes the parts
class ObjectParts
{
public:
	// name: inferred - expanded twice in 0x424490
	ObjectParts() : m_model(NULL), m_numVertices(0) {}
	~ObjectParts();
	void Read(Model *model, ObjectNode *node, int count, File &file);	// 0x0042f410
	void Reset();	// 0x0042f560
	int Damage(const Array<Contact> &contacts, const Vector3 &offset);	// 0x0042f590
	int Damage(const Array<Contact> &contacts, int onlyStrong);	// 0x0042f740
	void GetBox(Vector3 &min, Vector3 &max) const;	// 0x0042f830
	const PartPoint *FindNearestPoint(const Vector3 &point) const;	// 0x0042f8c0

	PointerList<ObjectPart *> m_parts;	// +0x00
	Model *m_model;				// +0x0C
	ObjectNode *m_node;			// +0x10
	int m_numVertices;			// +0x14
	float m_minStrength;		// +0x18, first number of "CrashMomentum" in the file of the car
	float m_maxStrength;		// +0x1C, the second one
	float m_unk20;				// +0x20
	float m_minRadius;			// +0x24
	float m_maxRadius;			// +0x28
};

extern Array<Contact> g_contacts;	// 0x006c01fc

#endif
