// Movable object of the track.
// File name: inferred (class with vtable 0x65dc88, constructed by 0x426df0).
#ifndef DYNAMICOBJECT_H
#define DYNAMICOBJECT_H

#include "Array.h"
#include "GameString.h"
#include "Joint.h"
#include "LinkedList.h"
#include "LodSet.h"
#include "Model.h"
#include "VectorMath.h"

class Car;
struct Contact;
class DynamicObject;
class Ragdoll;

typedef void (*BodyCallback)(void *world, void *object);

// name: inferred - inlined in 0x4ad610 and 0x4c1900
template <class T> inline void RemovePointer(Array<T *> &array, T **element)
{
	int count = array.m_end - element;
	if (count > 1)
		memmove(element, element + 1, (count - 1) * sizeof(T *));
	array.m_end--;
}

// name: inferred - a body knows its joints through such a list
class JointList : public LinkedList<JointLink *>
{
public:
	~JointList();
};

class RigidBody;

// name: inferred - bodies that belong together, 0x4c95e0 fills it
struct BodyGroup
{
	int m_count;			// +0x00
	RigidBody *m_bodies[31];	// +0x04
};

// name: inferred - simulated body, constructed by 0x4ab860. 0x4b3e20 clears the force and calls the callback with the object.
class RigidBody
{
public:
	RigidBody();	// 0x004ab860
	~RigidBody();
	void ClearMotion();
	void CollectLinks();
	void RemoveLink(JointLink *link);
	void Unk4ad720();	// 0x004ad720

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

	// name: inferred - inlined in 0x4c5240 and 0x4c59b0, where the address of the body is in a register of its own
	void SetFlags(unsigned int flags) { m_flags |= flags; }
	void ClearFlags(unsigned int flags) { m_flags &= ~flags; }

	// name: inferred - part of the speed along the third axis
	float GetForwardSpeed() const { return m_speed.x * m_matrix.m[2][0] + m_speed.y * m_matrix.m[2][1] + m_speed.z * m_matrix.m[2][2]; }

	Matrix m_matrix;			// +0x000
	int m_unk40[24];			// +0x040
	int m_unkA0;				// +0x0A0
	int m_unkA4;				// +0x0A4
	int m_unkA8;				// +0x0A8
	int m_unkAC;				// +0x0AC
	BodyGroup *m_group;	// +0x0B0
	unsigned int m_flags;		// +0x0B4
	Vector3 m_boxCenter;		// +0x0B8
	Vector3 m_boxHalfSize;		// +0x0C4
	int m_unkD0[8];				// +0x0D0
	Quaternion m_rotation;		// +0x0F0
	Quaternion m_previousRotation;	// +0x100
	Vector3 m_speed;			// +0x110, given to FMOD in 0x40d320
	int m_unk11C;				// +0x11C
	Vector3 m_unk120;			// +0x120
	int m_unk12C;				// +0x12C
	Vector3 m_force;			// +0x130
	JointLink *m_lastLink;		// +0x13C, see CollectLinks
	Vector3 m_unk140;			// +0x140
	float m_mass;				// +0x14C
	Vector3 m_previousPosition;	// +0x150
	float m_unk15C;				// +0x15C
	float m_restitution;		// +0x160
	int m_collisionSound;		// +0x164
	float m_wakeupVelocity;		// +0x168
	float m_reactivationVelocity;	// +0x16C
	int m_unk170;				// +0x170
	int m_bonusType;			// +0x174
	int m_unk178;				// +0x178
	Array<Contact> *m_contacts;	// +0x17C, list of the car
	JointList m_links;			// +0x180
	void *m_object;				// +0x190, DynamicObject or TrackObject, given to the callbacks
	Ragdoll *m_ragdoll;		// +0x194, used by the callback 0x4c01c0
	BodyCallback m_applyForces;	// +0x198
	BodyCallback m_moved;		// +0x19C
	int m_unk1A0;				// +0x1A0
	BodyCallback m_unk1A4;		// +0x1A4
	int m_unk1A8[11];			// +0x1A8
	ListNode<RigidBody *> *m_sleepingNode;	// +0x1D4
	float m_startWakeupVelocity;	// +0x1D8
	int m_unk1DC;				// +0x1DC
};

// name: inferred - inlined in 0x4288f0 and 0x428c00
inline void SetTranslation(Matrix &matrix, const Vector3 &position)
{
	matrix.m[3][0] = position.x;
	matrix.m[3][1] = position.y;
	matrix.m[3][2] = position.z;
}

struct ObjectState;
struct NodePlace;

class ObjectNode;

// name: inferred - base of everything that is drawn
// INSTANCE: FLATOUT 0x00666e90 ??_7DrawnObject@@6B@
class DrawnObject
{
public:
	virtual ~DrawnObject() {}
	virtual void Draw(int a, int b, int c) {}	// 0x00484c50
};

// INSTANCE: FLATOUT 0x00666fd4 ??_7Dummy@@6B@
// INSTANCE: FLATOUT 0x004c4910 ??_EDummy@@UAEPAXI@Z
// name: inferred - element of the tree of drawn things: named place in a model, "dummy_%s" is the text 0x4d4eb0 looks for.
// The members up to +0xCC belong to a base of their own (vtable 0x666e98, destructor 0x4ef4e0). With our aligned Matrix that base
// would end at +0xD0, so its members stand here until the type of the matrix is known.
class Dummy : public DrawnObject
{
public:
	Dummy();					// 0x004ef720
	virtual ~Dummy();			// 0x004ef820
	virtual void Unk8() {}		// 0x0044b5a0

	int m_unk4;					// +0x04, 1 for a node with models
	NodePlace *m_place;			// +0x08
	int m_unkC;					// +0x0C
	unsigned int m_flags;		// +0x10
	Vector3 m_boxMin;			// +0x14
	Vector3 m_boxMax;			// +0x20
	Vector3 m_center;			// +0x2C
	float m_radius;				// +0x38
	Matrix m_matrix;			// +0x40
	Matrix m_worldMatrix;		// +0x80
	ObjectNode *m_parent;		// +0xC0
	ObjectNode *m_firstChild;	// +0xC4
	ObjectNode *m_next;			// +0xC8
	String m_name;				// +0xCC, see 0x427900
};

// INSTANCE: FLATOUT 0x00666ea0 ??_7ObjectNode@@6B@
// INSTANCE: FLATOUT 0x004c4860 ??_EObjectNode@@UAEPAXI@Z
// name: inferred - node with models
class ObjectNode : public Dummy
{
public:
	// name: inferred - expanded in 0x4beff0
	ObjectNode()
	{
		m_unk4 = 1;
		m_state = NULL;
		m_numBones = 0;
		m_boneMatrices = NULL;
	}
	virtual void Draw(int a, int b, int c);	// 0x004ef570

	void Detach();

	// name: inferred - inlined in 0x428c00 and 0x426db0
	void SetParent(ObjectNode *parent)
	{
		if (m_parent)
			Detach();
		m_parent = parent;
		m_next = parent->m_firstChild;
		parent->m_firstChild = this;
	}

	// name: inferred - expanded in 0x4beff0
	void SetBounds(const Bounds &bounds)
	{
		m_boxMin = bounds.m_min;
		m_boxMax = bounds.m_max;
		m_center = bounds.m_center;
		m_radius = bounds.m_radius;
	}

	LodSet m_lods;				// +0xF0
	ObjectState *m_state;		// +0x110
	int m_numBones;				// +0x114, matrices, given to it by 0x4c0340
	Matrix *m_boneMatrices;		// +0x118
};

enum
{
	NO_LEAF = 0x7FFFFFFF	// name: inferred - number of the leaf while a place is not in the tree
};

// name: inferred - place of a node in the list of drawn nodes
struct NodePlace
{
	NodePlace *m_next;		// +0x00
	NodePlace *m_previous;	// +0x04
	ObjectNode *m_node;		// +0x08
	unsigned int m_index;	// +0x0C, leaf of the tree or NO_LEAF
	Vector3 m_center;		// +0x10
	float m_radius;			// +0x1C
	float m_maxDistance;	// +0x20, 0x4c1980 leaves out what is farther away
};

// name: inferred - the points with a distance of 0 to 0x4c11c0, the normals show to the outside
struct Plane
{
	// name: inferred - expanded in 0x4c11c0, 0x4c15a0 and 0x4c1980
	float GetDistance(const Vector3 &point) const { return m_normal.Dot(point) + m_distance; }

	Vector3 m_normal;	// +0x0
	float m_distance;	// +0xC
};

// name: inferred - box around the nodes of one place and those next to it, 0x4d1400 computes it
struct NodeBox
{
	~NodeBox() {}	// evidence: the array has its size in front of it (0x4c0e50), so there is a destructor

	unsigned int m_nodes;	// +0x00, address of the first NodePlace, the lowest bits are flags
	int m_unk4;				// +0x04
	Vector3 m_center;		// +0x08
	Vector3 m_halfSize;		// +0x14
};

// name: inferred - places of an object, 0x4d0e20 gives a node one of them
class NodeList
{
public:
	void Add(ObjectNode *node, float a);	// 0x004d0e20
	void Remove(NodePlace *place);
	void Unk4d1160(NodePlace *place);		// 0x004d1160
	void UpdateBoxes();

	// name: inferred - expanded in 0x4d0fa0, 0x4d10e0 and 0x4d1160
	void SetChanged(unsigned int index)
	{
		m_changed[index >> 5] |= 1 << (index & 31);
		m_hasChanged = 1;
	}

	// name: inferred - expanded in 0x4c0e50
	~NodeList()
	{
		delete[] m_changed;
		delete[] m_boxes;
		m_pool.FreeBlocks();
	}

	MemoryPool m_pool;			// +0x00, of NodePlace
	NodeBox *m_boxes;			// +0x18, a tree with four children for each box
	NodeBox *m_leaves;			// +0x1C, the last level of the tree
	unsigned int *m_changed;	// +0x20, one bit for each leaf
	int m_numLevels;			// +0x24
	int m_unk28;				// +0x28, leaves in a row
	int m_hasChanged;			// +0x2C
	Vector3 m_min;				// +0x30
	Vector3 m_unk3C;			// +0x3C
	Vector3 m_size;				// +0x48
};

// name: inferred - what a camera sees, 0x4f3170 computes the planes from a matrix
struct Frustum
{
	Plane m_planes[6];			// +0x00
	Plane m_absolutePlanes[6];	// +0x60, the same with positive numbers
};

// name: inferred - part of the track, the walks store the distance to the near plane in it
struct Sector
{
	float m_distance;	// +0x00, more members follow
};

// name: inferred - a sector that is drawn, the walks add them to a list for the caller
struct VisibleSector
{
	Sector *m_sector;		// +0x0
	unsigned int m_planes;	// +0x4, one bit for each plane that cuts it
};

// name: inferred - box of a sector
struct SectorBox
{
	~SectorBox() {}	// evidence: the array 0x134 has its size in front of it (0x4c0e50), so there is a destructor

	Vector3 m_center;		// +0x00
	Vector3 m_halfSize;		// +0x0C
	unsigned int m_index;	// +0x18, bit in m_visibleSectors
	Sector *m_sector;		// +0x1C
};

// name: inferred - box around two others or around some sectors
struct SectorGroup
{
	Vector3 m_center;		// +0x00
	Vector3 m_halfSize;		// +0x0C
	union
	{
		SectorGroup *m_groups;	// +0x18, two of them if m_numSectors is 0
		SectorBox *m_sectors;	// +0x18
	};
	int m_numSectors;		// +0x1C
};

// name: inferred - node of a binary tree, the lowest two bits are an axis or 3 for a sector
union TreeNode
{
	float m_cut;			// +0x0
	unsigned int m_bits;	// +0x0
};

extern VisibleSector **g_visibleSectors;	// 0x006bd954, end of the list that the walks add to

// VTABLE: FLATOUT 0x0066464c
// name: inferred - 0x4c1900 takes the place of a node back
class ActiveNodes
{
public:
	virtual ~ActiveNodes();

	void Remove(ObjectNode *node);
	void FreeFlaggedNodes();
	void FindVisibleSectors();
	void FindVisible(const Vector3 &min, const Vector3 &max, int index, unsigned int planes);

	// name: inferred - expanded in 0x4c11c0 and 0x4c15a0
	bool IsSectorOn(unsigned int index) const { return (m_visibleSectors[index >> 5] & (1 << (index & 31))) != 0; }

	int m_unk4[3];				// +0x004
	NodeList m_list;			// +0x010
	int m_unk64[3];				// +0x064
	Frustum m_frustum;			// +0x070
	TreeNode *m_tree;			// +0x130, the children of node n are 2 * n and 2 * n + 1, the first one is 1
	SectorBox *m_treeBoxes;		// +0x134
	int m_unk138;				// +0x138
	JointLink *m_lastLink;		// +0x13C, see CollectLinks
	Vector3 m_treeMin;			// +0x140
	Vector3 m_treeMax;			// +0x14C
	void *m_unk158;				// +0x158
	SectorGroup *m_groups;		// +0x15C
	int m_unk160[2];			// +0x160
	void *m_unk168;				// +0x168
	int m_unk16C;				// +0x16C
	unsigned int *m_visibleSectors;	// +0x170, one bit for each
	int m_unk174;				// +0x174
	int m_unk178;				// +0x178
	int m_unk17C;				// +0x17C
};

class PhysicsWorld;

// name: inferred - the scene the objects are in, only these members are known
struct Scene
{
	int m_unk0[12];				// +0x000
	ActiveNodes m_nodes;		// +0x030
	PhysicsWorld *m_physics;	// +0x1B0
};

extern Scene *g_scene;	// 0x006c004c
extern PointerList<ObjectNode *> g_flaggedNodes;	// 0x006c44dc, nodes with flag 1

struct PartShape
{
	int m_unk0[11];		// +0x00
	void *m_data;		// +0x2C
};

// name: inferred - a part of an object that can be damaged
class ObjectPart
{
public:
	~ObjectPart()
	{
		free(m_shape->m_data);
		free(m_unk8);
	}
	void Reset();	// 0x0042ffa0

	int m_unk0[2];		// +0x00
	void *m_unk8;		// +0x08
	PartShape *m_shape;	// +0x0C
};

// name: inferred - 0x42f3c0 deletes the parts
class ObjectParts
{
public:
	~ObjectParts();

	Array<ObjectPart *> m_parts;	// +0x00
};

// name: inferred - point where two bodies touch, 0x428dd0 grows an array of them
struct Contact
{
	int m_unk0[9];		// +0x00
	float m_strength;	// +0x24
	int m_unk28[4];		// +0x28
};

// VTABLE: FLATOUT 0x006641b8
// name: inferred - joint that keeps two touching bodies apart, the world holds 1024 of them
class ContactJoint : public Joint
{
public:
	virtual void GetSize(JointSize *size);
	virtual void Unk4();	// 0x004b50b0
};

// name: inferred - first part of the world, 0x4aa860 gives the memory of its pool back
class CollisionSpace
{
public:
	~CollisionSpace();

	int m_unk0[20];				// +0x00
	MemoryPool m_pool;			// +0x50
	int m_unk68[26];			// +0x68
};

// name: inferred - simulation of all bodies
class PhysicsWorld : public CollisionSpace
{
public:
	~PhysicsWorld();
	void Add(RigidBody *body);		// 0x004ad590
	void Remove(RigidBody *body);
	void PutToSleep(RigidBody *body);
	void Unk4aada0(int *a);			// 0x004aada0

	Array<RigidBody *> m_unkD0;		// +0x0D0
	LinkedList<RigidBody *> m_sleeping;	// +0x0DC, bodies with flag 1
	Array<int> m_unkEC;				// +0x0EC
	Array<int> m_unkF8;				// +0x0F8
	Array<int> m_unk104;			// +0x104
	int m_unk110;					// +0x110
	Contact m_contacts[1024];		// +0x114
	int m_unkE114[2];				// +0xE114
	ContactJoint m_contactJoints[1024];	// +0xE11C
};

extern Array<Contact> g_contacts;	// 0x006c01fc

void CollectContacts(Array<Contact> &result, const Array<Contact> &contacts);	// 0x00427b60
int DamageParts(Array<Contact> &contacts, int a, ObjectParts *parts);	// 0x0042f740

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
	DynamicObject(Car *car, ObjectNode *node, int a, int b, int c);
	void Init(Car *car, ObjectNode *node);
	virtual ~DynamicObject();							// 0x00426e80
	virtual void SetUnk34C(const Vector3 &value);
	virtual void Unk8(const Array<DynamicObject *> &objects, int a, int b);	// 0x00427900
	virtual void Reset();
	virtual void ShowAtStart();
	virtual void Unk14(ObjectState *state);				// 0x00428c80
	virtual void Show(ObjectState *state);				// 0x00417b10
	virtual void Hide();								// 0x00428d30
	virtual void Unk20(int a, float time);								// 0x00427e90
	virtual void Unk24(const Array<Contact> &contacts);								// 0x004286a0
	virtual void Unk28();								// 0x00428980
	virtual void Unk2C();								// 0x00428a70
	virtual void Unk30(int a, int b, int c);			// 0x004270c0

	int m_unk10;				// +0x010
	ObjectNode *m_unk14;		// +0x014
	int m_unk18;				// +0x018
	ObjectParts *m_unk1C;		// +0x01C
	ObjectParts *m_unk20;		// +0x020
	int m_unk24;				// +0x024
	int m_unk28;				// +0x028
	int m_unk2C[15];			// +0x02C
	int m_unk68;				// +0x068
	int m_unk6C[15];			// +0x06C
	Vector3 m_unkA8;			// +0x0A8
	Vector3 m_unkB4;			// +0x0B4
	Vector3 m_unkC0;			// +0x0C0
	ObjectState m_state;		// +0x0CC
	String m_parentName;		// +0x0E0
	ObjectNode *m_parentNode;	// +0x0FC
	Car *m_car;					// +0x100
	int m_unk104[3];			// +0x104
	RigidBody m_body;			// +0x110
	ObjectNode *m_node;			// +0x2F0
	int m_unk2F4[3];			// +0x2F4
	Matrix m_startMatrix;		// +0x300
	Vector3 m_startPosition;	// +0x340
	Vector3 m_unk34C;			// +0x34C
	ObjectParts *m_parts;		// +0x358
	float m_unk35C;				// +0x35C, damage that starts 0x428980
	int m_unk360;				// +0x360
	float m_unk364;				// +0x364, damage that starts 0x428a70
	float m_damage;				// +0x368
	float m_unk36C[5];			// +0x36C, set by 0x4270c0
};

void ApplyGravity(void *world, void *object);
void UpdateNode(void *world, void *object);	// 0x004287d0

#endif
