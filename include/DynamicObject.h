// Movable object of the track.
// File name: inferred (class with vtable 0x65dc88, constructed by 0x426df0).
#ifndef DYNAMICOBJECT_H
#define DYNAMICOBJECT_H

#include "Array.h"
#include "BodyRecord.h"
#include "CollisionSpace.h"
#include "GameString.h"
#include "Joint.h"
#include "LinkedList.h"
#include "LineBatch.h"
#include "LodSet.h"
#include "LcpSolver.h"
#include "Material.h"
#include "Model.h"
#include "ObjectParts.h"
#include "Plant.h"
#include "SectorTree.h"
#include "SkyDome.h"
#include "VectorMath.h"

class CameraView;
class Car;
struct Contact;
class DynamicObject;
class LuaState;
class Ragdoll;
class TrackObjects;
class TrackCollision;
class RigidBody;

struct TrackTriangle;

typedef void (*BodyCallback)(float time, void *object);
struct CollisionContact;
class TrackCollision;
typedef void (*CollisionCallback)(const CollisionContact *contact);
typedef void (*BonusCallback)(RigidBody *body, void *object);

// name: inferred - inlined in 0x4ad610 and 0x4c1900
template <class T> inline void RemovePointer(Array<T *> &array, T **element)
{
	int count = array.m_end - element;
	if (count > 1)
		memmove(element, element + 1, (count - 1) * sizeof(T *));
	array.m_end--;
}

// name: inferred - list of the physics: a body knows its joints through one, the world its moving bodies. The destructor is a function of its own,
// 0x4ab9d0 and 0x4ad4f0 call it at the same address: the linker folded the two instances
template <class T> class PhysicsList : public LinkedList<T>
{
public:
	~PhysicsList();
};

// INSTANCE: FLATOUT 0x004adae0 ??1?$PhysicsList@PAVRigidBody@@@@QAE@XZ
// INSTANCE: FLATOUT 0x004adae0 ??1?$PhysicsList@PAUJointLink@@@@QAE@XZ
template <class T> PhysicsList<T>::~PhysicsList()
{
}

// name: inferred - bodies that belong together, 0x4c95e0 fills it
struct BodyGroup
{
	int m_count;			// +0x00
	RigidBody *m_bodies[31];	// +0x04

	BodyGroup() { m_count = 0; }	// 0x4ca150 hands the array 0x00461680, the constructor of ModelBuffer with equal code
	~BodyGroup() {}	// evidence: 0x4c9100 frees the array 4 bytes in front of it, so there is a destructor
	void Add(RigidBody *body);
	void Dissolve();
	void Connect();
};

extern float g_lowestTurn[3];	// 0x00694de8, name: inferred - limits of the turning speed of a body, only 0x4abfd0 uses them
extern float g_highestTurn[3];	// 0x00694df4

// name: inferred - simulated body, constructed by 0x4ab860. 0x4b3e20 clears the force and calls the callback with the object.
class RigidBody
{
public:
	RigidBody();	// 0x004ab860
	~RigidBody();
	void ClearMotion();
	void CollectLinks();
	void RemoveLink(JointLink *link);
	void LeaveContacts();
	void Unk4abfd0(float time, const Matrix &inverseInertia);	// 0x004abfd0, name: inferred - turns force and torque into speed, moves and turns the body
	void Unk4aba80(float time);	// 0x004aba80, name: inferred - moves and turns the body by its speed

	// name: inferred - the next three are expanded in 0x4aba80 and 0x4abfd0: the turning speed stays within the limits
	// evidence: 0x004aba80 and 0x004abfd0 expand it, far above the limit of the compiler. Only likely: a plain form that matches replaces it
	__forceinline void LimitTurn()
	{
		float x = m_unk120.x > g_lowestTurn[0] ? m_unk120.x : g_lowestTurn[0];
		float y = m_unk120.y > g_lowestTurn[1] ? m_unk120.y : g_lowestTurn[1];
		float z = m_unk120.z > g_lowestTurn[2] ? m_unk120.z : g_lowestTurn[2];
		m_unk120.x = x < g_highestTurn[0] ? x : g_highestTurn[0];
		m_unk120.y = y < g_highestTurn[1] ? y : g_highestTurn[1];
		m_unk120.z = z < g_highestTurn[2] ? z : g_highestTurn[2];
	}
	// name: inferred - moves and turns the body by its speed
	// evidence: 0x004aba80 and 0x004abfd0 expand it, far above the limit of the compiler. Only likely: a plain form that matches replaces it
	__forceinline void Advance(float time)
	{
		m_matrix.m[3][0] += time * m_speed.x;
		m_matrix.m[3][1] += time * m_speed.y;
		m_matrix.m[3][2] += time * m_speed.z;
		Quaternion &q = m_rotation;
		float half = time * 0.5f;
		float w = (-(m_unk120.x * q.x) - m_unk120.y * q.y - m_unk120.z * q.z) * half;
		float x = (m_unk120.y * q.z + m_unk120.x * q.w - m_unk120.z * q.y) * half;
		float y = (m_unk120.y * q.w - m_unk120.x * q.z + m_unk120.z * q.x) * half;
		float z = (m_unk120.x * q.y - m_unk120.y * q.x + m_unk120.z * q.w) * half;
		q.x += x;
		q.y += y;
		q.z += z;
		q.w += w;
		float scale = 1.0f / sqrtf(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
		q.x *= scale;
		q.y *= scale;
		q.z *= scale;
		q.w *= scale;
		m_matrix.SetFromQuaternion(q);
		m_flags |= 0x10;
	}
	// name: inferred - the speed gets a little smaller
	// evidence: 0x004aba80 and 0x004abfd0 expand it, far above the limit of the compiler. Only likely: a plain form that matches replaces it
	__forceinline void SlowDown(float time)
	{
		float part = time * 0.01f;
		m_speed.x -= part * m_speed.x;
		m_speed.y -= part * m_speed.y;
		m_speed.z -= part * m_speed.z;
		part = time * 0.05f;
		m_unk120.x -= part * m_unk120.x;
		m_unk120.y -= part * m_unk120.y;
		m_unk120.z -= part * m_unk120.z;
	}

	// name: inferred - the next two are expanded in 0x41d6a0
	void SetMass(float mass)
	{
		m_mass = mass;
		m_inverseMass = 1.0f / mass;
	}
	void SetInertia(const Vector3 &inertia)
	{
		m_inertia.x = inertia.x;
		m_inertia.y = inertia.y;
		m_inertia.z = inertia.z;
		m_unkDC = 0.0f;
		m_inverseInertia.x = 1.0f / inertia.x;
		m_inverseInertia.y = 1.0f / inertia.y;
		m_inverseInertia.z = 1.0f / inertia.z;
	}

	// name: sdk - ODE 0.5 "dBodyAddTorque", expanded twice in 0x4b4d40
	void AddTorque(const Vector3 &torque)
	{
		m_unk140.x += torque.x;
		m_unk140.y += torque.y;
		m_unk140.z += torque.z;
	}

	// name: inferred - inlined in 0x426f30, bit 0x20 belongs to the box
	void SetBox(const Vector3 &center, const Vector3 &halfSize)
	{
		m_box.m_center = center;
		m_box.m_halfSize = halfSize;
		m_flags |= 0x20;
	}

	// name: inferred - inlined in 0x426f30, keeps matrix and quaternion equal
	void SetMatrix(const Matrix &matrix)
	{
		m_matrix = matrix;
		matrix.GetRotation(m_rotation);
		m_flags |= 0x10;
	}

	// name: inferred - both inlined in 0x429d90 and 0x433fd0, each sets the flag
	void SetRotation(const Quaternion &rotation)
	{
		m_rotation = rotation;
		m_matrix.SetFromQuaternion(rotation);
		m_flags |= 0x10;
	}
	void SetPosition(const Vector3 &position)
	{
		m_matrix.m[3][0] = position.x;
		m_matrix.m[3][1] = position.y;
		m_matrix.m[3][2] = position.z;
		m_flags |= 0x10;
	}

	// name: inferred - inlined in 0x4c5240 and 0x4c59b0, where the address of the body is in a register of its own
	void SetFlags(unsigned int flags) { m_flags |= flags; }
	void ClearFlags(unsigned int flags) { m_flags &= ~flags; }

	// name: inferred - somebody wants to know about its movement and it is not in the list for that yet, expanded in 0x4ad590, 0x4ad790 and 0x4b3e20
	bool MustReportMovement() const { return m_moved && !(m_flags & 0x1000); }

	// name: inferred - expanded in 0x4b23f0, the bonus of the body counts once
	void ReportBonus(RigidBody *cause)
	{
		if ((m_flags & 0x800) && m_bonusType)
		{
			m_flags &= ~0x800;
			if (cause)
				cause->m_bonusHit(this, cause->m_object);
		}
	}

	// name: inferred - expanded in 0x4ad880, bodies with a common joint do not collide
	bool IsLinkedTo(const RigidBody *body) const
	{
		for (const ListNode<JointLink *> *node = m_links.m_next; node != &m_links; node = node->m_next)
		{
			if (node->m_item->m_body == body)
				return true;
		}
		return false;
	}

	// name: inferred - part of the speed along the third axis
	float GetForwardSpeed() const { return m_speed.Dot(*(const Vector3 *)m_matrix.m[2]); }

	Matrix m_matrix;			// +0x000
	CollisionShape m_shape;		// +0x040
	BodyGroup *m_group;	// +0x0B0
	unsigned int m_flags;		// +0x0B4
	CenterBox m_box;			// +0x0B8
	Vector3 m_inertia;			// +0x0D0
	float m_unkDC;				// +0x0DC
	Vector3 m_inverseInertia;	// +0x0E0
	int m_unkEC;				// +0x0EC
	Quaternion m_rotation;		// +0x0F0
	Quaternion m_previousRotation;	// +0x100
	Vector3 m_speed;			// +0x110, given to FMOD in 0x40d320
	float m_inverseMass;		// +0x11C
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
	CenterBox *m_boxes;			// +0x170, two of them for a body with flag 0x80
	int m_bonusType;			// +0x174
	RigidBody *m_cause;			// +0x178, the body that set this one in motion
	Array<Contact> *m_contacts;	// +0x17C, list of the car
	PhysicsList<JointLink *> m_links;			// +0x180
	void *m_object;				// +0x190, DynamicObject or TrackObject, given to the callbacks
	Ragdoll *m_ragdoll;		// +0x194, used by the callback 0x4c01c0
	BodyCallback m_applyForces;	// +0x198
	BodyCallback m_moved;		// +0x19C
	BodyCallback m_unk1A0;		// +0x1A0, 0x41b9c0 for a car
	BodyCallback m_unk1A4;		// +0x1A4
	BonusCallback m_bonusHit;	// +0x1A8, called with the object of m_cause
	BodyRecord m_unk1AC;		// +0x1AC
	ListNode<RigidBody *> *m_activeNode;	// +0x1D4
	float m_startWakeupVelocity;	// +0x1D8
	int m_unk1DC;				// +0x1DC
};

// name: inferred - expanded in 0x4c95e0, the body goes to the end of its group
inline void BodyGroup::Add(RigidBody *body)
{
	m_bodies[m_count] = body;
	m_count++;
	body->m_group = this;
}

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
// INSTANCE: FLATOUT 0x004ef550 ??_GDrawnObject@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004f3450 ??1DrawnObject@@UAE@XZ
// INSTANCE: FLATOUT 0x00666e90 ??_7DrawnObject@@6B@
class DrawnObject
{
public:
	virtual ~DrawnObject() {}
	virtual void Draw(const CameraView *view, int a, DrawList *lists) {}	// 0x00484c50
};

// INSTANCE: FLATOUT 0x00666e98 ??_7SceneNode@@6B@
// INSTANCE: FLATOUT 0x004ef4c0 ??_GSceneNode@@UAEPAXI@Z
// name: inferred - base of Dummy and of a class of the track with 0x4C bytes (constructor 0x4f9280, own members from +0x14 on, its destructor
// 0x4f92b0 goes on in 0x4ef4e0, which takes the node out of the list of the nodes with flag 1)
class SceneNode : public DrawnObject
{
public:
	// name: inferred - expanded in 0x4f9280, where these three are cleared in front of the table of the class; Dummy sets them again itself
	SceneNode()
	{
		m_flags = 0;
		m_place = NULL;
		m_unkC = 0;
	}
	virtual ~SceneNode();		// 0x004ef4e0

	int m_unk4;					// +0x04, 1 for a node with models
	NodePlace *m_place;			// +0x08
	int m_unkC;					// +0x0C
	unsigned int m_flags;		// +0x10
};

// INSTANCE: FLATOUT 0x00666fd4 ??_7Dummy@@6B@
// INSTANCE: FLATOUT 0x004c4910 ??_EDummy@@UAEPAXI@Z
// name: inferred - element of the tree of drawn things: named place in a model, "dummy_%s" is the text 0x4d4eb0 looks for
class Dummy : public SceneNode
{
public:
	Dummy();					// 0x004ef720
	virtual ~Dummy();			// 0x004ef820
	virtual void Unk8() {}		// 0x0044b5a0

	void UpdateTree();			// 0x004ef8e0
	void Detach();				// 0x004ef870

	// name: inferred - inlined in 0x428c00 and 0x426db0, in 0x41d6a0 for the wheels too
	void SetParent(Dummy *parent)
	{
		if (m_parent)
			Detach();
		m_parent = parent;
		m_next = parent->m_firstChild;
		parent->m_firstChild = this;
	}

	// name: inferred - expanded in 0x424490
	void CopyBounds(const Dummy &node)
	{
		m_boxMin = node.m_boxMin;
		m_boxMax = node.m_boxMax;
		m_center = node.m_center;
		m_radius = node.m_radius;
	}

	Vector3 m_boxMin;			// +0x14
	Vector3 m_boxMax;			// +0x20
	Vector3 m_center;			// +0x2C
	float m_radius;				// +0x38
	Matrix m_matrix;			// +0x40
	Matrix m_worldMatrix;		// +0x80
	Dummy *m_parent;			// +0xC0, a wheel (0x434cb0) or another node
	Dummy *m_firstChild;		// +0xC4
	Dummy *m_next;				// +0xC8
	String m_name;				// +0xCC, see 0x427900
};

// INSTANCE: FLATOUT 0x00666ea0 ??_7ObjectNode@@6B@
// INSTANCE: FLATOUT 0x004c4860 ??_EObjectNode@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004ef820 ??1ObjectNode@@UAE@XZ
// name: inferred - node with models
class ObjectNode : public Dummy
{
public:
	// name: inferred - expanded in 0x4beff0
	ObjectNode()
	{
		m_unk4 = 1;
		m_state = NULL;
		m_bones.m_count = 0;
		m_bones.m_matrices = NULL;
	}
	virtual void Draw(const CameraView *view, int a, DrawList *lists);	// 0x004ef570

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
	BoneMatrices m_bones;		// +0x114, given to it by 0x4c0340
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
	// name: inferred - gives the normal the length 1, expanded in 0x4f3170, which reads all four values from memory again right behind it
	void Normalize()
	{
		float scale = 1.0f / m_normal.Length();
		m_normal *= scale;
		m_distance *= scale;
	}

	Vector3 m_normal;	// +0x0
	float m_distance;	// +0xC
};

// name: inferred - cuts off what lies outside of a plane, expanded in 0x473d20. Returns the number of points that are left
inline int ClipPolygon(const Vector3 *points, int count, const Plane &plane, Vector3 *result)
{
	int numResults = 0;
	float distance = plane.m_normal.Dot(points[0]);
	int isInside = distance < plane.m_distance;
	for (int i = 0; i < count; i++)
	{
		if (isInside)
			result[numResults++] = points[i];
		const Vector3 &next = points[i + 1 == count ? 0 : i + 1];
		float nextDistance = plane.m_normal.Dot(next);
		int isNextInside = nextDistance < plane.m_distance;
		if (isInside != isNextInside)
		{
			float part = (plane.m_distance - distance) / (nextDistance - distance);
			result[numResults++] = points[i] + (next - points[i]) * part;
		}
		distance = nextDistance;
		isInside = isNextInside;
	}
	return numResults;
}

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
	void Add(SceneNode *node, float maxDistance);	// 0x004d0e20
	void Insert(NodePlace *place);					// 0x004d0fa0
	void Remove(NodePlace *place);
	void Move(NodePlace *place);			// 0x004d1160
	void UpdateBoxes();

	// name: inferred - expanded in 0x4d10e0. 0x4d0fa0 and 0x4d1160 shift a signed number and set the flag at their end
	void SetChanged(unsigned int index)
	{
		m_changed[index >> 5] |= 1 << (index & 31);
		m_hasChanged = 1;
	}

	// name: inferred - expanded in 0x4c0d70
	NodeList() : m_pool(sizeof(NodePlace), 6000, POOL_FATAL)
	{
		m_changed = NULL;
		m_boxes = NULL;
		m_hasChanged = 0;
	}
	void Init(const Vector3 &min, const Vector3 &max, float a);	// 0x004d0880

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

enum
{
	ALL_PLANES = 0x3F	// name: inferred - one bit for each plane of a Frustum
};

// name: inferred - what a camera sees, 0x4f3170 computes the planes from a matrix
struct Frustum
{
	void SetPlanes(const Matrix &matrix);	// 0x004f3170

	// name: inferred - false when the box is completely outside of one plane, else the planes that cut it; expanded twice in
	// 0x4c11c0, 0x4c15a0 and 0x4c1980
	// evidence: 0x004c11c0 and 0x004c15a0 expand it, far above the size the compiler expands
	__forceinline bool TestBox(const Vector3 &center, const Vector3 &halfSize, unsigned int planes, unsigned int &crossed) const
	{
		crossed = 0;
		int i = 0;
		for (unsigned int plane = 1; plane <= planes; plane += plane, i++)
		{
			if (planes & plane)
			{
				float radius = m_absolutePlanes[i].m_normal.Dot(halfSize);
				float distance = m_planes[i].GetDistance(center);
				if (distance < -radius)
					return false;
				if (distance <= radius)
					crossed |= plane;
			}
		}
		return true;
	}

	// name: inferred - the same for a sphere, expanded in 0x4c1980
	// evidence: 0x004c1980 expands it beside TestBox, only this one function has it
	__forceinline bool TestSphere(const Vector3 &center, float radius, unsigned int planes, unsigned int &crossed) const
	{
		crossed = 0;
		int i = 0;
		for (unsigned int plane = 1; plane <= planes; plane += plane, i++)
		{
			if (planes & plane)
			{
				float distance = m_planes[i].GetDistance(center);
				if (distance < -radius)
					return false;
				if (distance <= radius)
					crossed |= plane;
			}
		}
		return true;
	}

	// name: inferred - false when the box is outside of one of the planes, expanded in 0x4761c0
	bool IsVisible(const Vector3 &center, const Vector3 &halfSize, unsigned int planes) const
	{
		int i = 0;
		for (unsigned int plane = 1; plane <= planes; plane += plane, i++)
		{
			if (planes & plane)
			{
				float distance = m_planes[i].GetDistance(center);
				if (distance < -m_absolutePlanes[i].m_normal.Dot(halfSize))
					return false;
			}
		}
		return true;
	}

	Plane m_planes[6];			// +0x00
	Plane m_absolutePlanes[6];	// +0x60, the same with positive numbers
};

extern VisibleSector **g_visibleSectors;	// 0x006bd954, end of the list that the walks add to

// INSTANCE: FLATOUT 0x004c0e30 ??_GActiveNodes@@UAEPAXI@Z
// VTABLE: FLATOUT 0x0066464c
// name: inferred - 0x4c1900 takes the place of a node back
class ActiveNodes
{
public:
	ActiveNodes();
	virtual ~ActiveNodes();

	void Remove(SceneNode *node);
	void FreeFlaggedNodes();
	void LoadVisibility(const char *name);
	void SetSector(int index, DrawnObject *drawn);
	void UpdateVisibleSectors(const CameraView *view);
	void FindAllVisible(const CameraView *view, VisibleSector **list, float distanceScale);
	void FindVisibleInTree(const CameraView *view, VisibleSector **list, float farClipping);
	void FindVisibleSectors();
	void FindVisibleNodes(float distanceScale);
	void FindVisible(const Vector3 &min, const Vector3 &max, int index, unsigned int planes);

	// name: inferred - expanded in 0x4c11c0 and 0x4c15a0
	bool IsSectorOn(unsigned int index) const { return (m_visibleSectors[index >> 5] & (1 << (index & 31))) != 0; }

	int m_unk4[3];				// +0x004
	NodeList m_list;			// +0x010
	int m_unk64[3];				// +0x064
	Frustum m_frustum;			// +0x070
	PlantTree m_plantTree;		// +0x130
	SectorTree m_sectors;		// +0x158
	VisibilitySet *m_visibility;	// +0x168
	int m_unk16C;				// +0x16C
	unsigned int *m_visibleSectors;	// +0x170, one bit for each
	int m_numSectorBits;		// +0x174, a multiple of 8
	int m_cell;					// +0x178, of the camera, the bits belong to it
	int m_unk17C;				// +0x17C
};

class PhysicsWorld;

// name: inferred - 0x4b25a0 looks up the surface of a triangle
struct SurfaceProperties
{
	float m_wheelFriction;	// +0x00, name: inferred - "Friction" of the script, the next one is "BodyFriction"
	float m_friction;		// +0x04
	float m_restitution;	// +0x08, "Stiffness"
	unsigned int m_flags;	// +0x0C, name: inferred - SURFACE_ flags
	int m_collisionSound;	// +0x10, name: string
};

// name: string - see the last members of GroundKind
enum
{
	SURFACE_BODY_COLLISION = 1,
	SURFACE_CAMERA_COLLISION = 2,
	SURFACE_RAY_COLLISION = 4
};

// name: inferred - one entry of the table "Surfaces", the members are named after its keys in 0x4b9250. Effects of a wheel on this ground, read by 0x42c280, 0x42ed00 and 0x42f190
struct GroundKind
{
	int m_dynamics;			// +0x00, number of the entry of "GlobalDynamics" with this name
	int m_kind;				// +0x04, "Reset", on 2 the car is put back at once, see 0x42c280
	int m_collisionSound;	// +0x08
	int m_surfaceSound;		// +0x0C
	float m_friction;		// +0x10
	float m_bodyFriction;	// +0x14
	float m_wheelRestitution;	// +0x18, "Stiffness", 0x41aa20 multiplies the contact of a wheel with it
	float m_roughness;		// +0x1C
	float m_damage;			// +0x20
	int m_effects[2][2];	// +0x24, "RoadEffect1" and "RoadEffect2", kind and number of the two effects of a turning wheel
	int m_bodyEffect[2];	// +0x34, "BodyEffect1"
	int m_skidMark;			// +0x3C, "SkidMarks"
	bool m_sparks;			// +0x40
	bool m_bodyCollision;	// +0x41
	bool m_cameraCollision;	// +0x42
	bool m_rayCollision;	// +0x43
};

enum
{
	MAX_SURFACES_OF_TRACK = 32	// name: inferred - the table of the surfaces is exactly as long as the space before the next one
};

class Flares;
class Image;
class Water;

// name: inferred - first part of a scene with a constructor and destructor of its own, 0x4b8eb0 and 0x4b8f40
struct SceneContents
{
	SceneContents();
	~SceneContents();

	Texture *m_unk0;			// +0x000
	Texture *m_unk4;			// +0x004
	Texture *m_unk8;			// +0x008, 0x4686f0 gives it to the material of the water
	Image *m_shadowMap;			// +0x00C, name: inferred - "lighting/shadowmap_w%i.dat", 0x4c0900 looks up the light at the place of an object in it
	TrackCollision *m_collision;	// +0x010
	int m_unk14[3];				// +0x014
	ActiveNodes m_nodes;		// +0x020
	PhysicsWorld *m_physics;	// +0x1A0
	SurfaceProperties m_surfaces[MAX_SURFACES_OF_TRACK];	// +0x1A4, given to the world in 0x44a5f0
	GroundKind m_groundKinds[MAX_SURFACES_OF_TRACK];	// +0x424, as many as surfaces, the exact number is not known
	float m_unkCA4[4][5];		// +0xCA4
	TrackObjects *m_objects;	// +0xCF4
	Water *m_water;				// +0xCF8
	SkyDomeOwner m_sky;			// +0xCFC
	Flares *m_flares;			// +0xD00
	int m_unkD04[3];			// +0xD04
	// The colors and the values below are named after the keys that 0x4b9250 reads.
	Vector4 m_ambientColor;		// +0xD10
	Vector4 m_ambientBlack;		// +0xD20
	Vector4 m_sunColor;			// +0xD30, 0x47c200 makes it the diffuse color of the light
	Vector4 m_specularColor;	// +0xD40, multiplied with "SpecularIntensity"
	Vector4 m_skidMarkColor;	// +0xD50, name: inferred - 0x41e540 gives it to the skid marks
	Vector4 m_unkD60;			// +0xD60, "ParticleColor", Race::LoadPlayers 0x44abd0 copies it to 0x6c0aa0, 0x465320 gives it to the smoke as color
	Vector4 m_fogColor;			// +0xD70
	Vector2 m_fogRange;			// +0xD80
	int m_unkD88[2];			// +0xD88
	Matrix m_lightMatrix;		// +0xD90, name: inferred - 0x41e540 copies it to the shadows of a car, where the third row is the direction
	float m_sunIntensity;		// +0xDD0
	float m_unkDD4;				// +0xDD4, "MaxVisibility", far clipping of the camera
	float m_maxVisibilitySplit;	// +0xDD8, the same for a divided screen
	int m_unkDDC;				// +0xDDC
	Material m_unkDE0;			// +0xDE0
	Material m_unkE80;			// +0xE80
	Material m_unkF20;			// +0xF20
};

class Color;
struct MaterialRecord;
class LoadingScreen;

// VTABLE: FLATOUT 0x006641c4
// INSTANCE: FLATOUT 0x004b8e90 ??_GScene@@UAEPAXI@Z
// name: inferred - the scene the objects are in
class Scene : public SceneContents
{
public:
	Scene();					// 0x004b8a10
	virtual ~Scene();
	// name: inferred - reads the settings of the stage and the data of the track
	void Load(const char *stage, const char *surfaces, const char *tireDynamics, int weather, int d, LoadingScreen *screen, float progress, int flags);	// 0x004b9250
	void LoadObjects(const char *stage, const char *objects, float progress, int detail, LoadingScreen *screen);	// 0x004bc4b0, name: inferred - "geometry/track_bvh.gen" and the dynamic objects
	void LoadShadowMap(const char *name);	// 0x004bc710
	void Unk4bb7f0(const char *reflection);	// 0x004bb7f0
	Color GetWaterColor(const Vector3 &direction, const Vector3 &light);	// 0x004bb0e0
	void LoadPlants();			// 0x004bc860
	void SetFolders(const char *a, const char *b, const char *c);
	void LoadCollision();
	void UpdateWires();
	void DrawSky(CameraView *view, int time);	// 0x004c68b0
	// name: inferred - expanded in 0x4bc4b0 and 0x4bc860, both read the number before they look at the folder that stands in front of it in the call
	int GetWeather() const { return m_weather; }

	int m_weather;				// +0x0FD0, name: inferred - number of the weather in the names "shadowmap_w%i.dat" and "vertexcolors_w%i.w32", which start with 1
	int m_unkFD4;				// +0x0FD4
	Vector3 m_waterColorMin;	// +0x0FD8, name: string, also the next three
	Vector3 m_waterColorMax;	// +0x0FE4
	Vector2 m_waterBackground;	// +0x0FF0
	Vector2 m_waterVariance;	// +0x0FF8
	PlantSettings m_plants;		// +0x1000
	String m_unk1100;			// +0x1100
	String m_unk111C;			// +0x111C, folder of "geometry/track_bvh.gen"
	String m_path;			// +0x1138, folder of "geometry/track_cdb.gen" and "lighting/shadowmap_w%i.dat"
	Material *(*m_makeMaterial)(const MaterialRecord *record, void *object);	// +0x1154, name: inferred - 0x4688d0 stores 0x4686f0
	void *m_makeMaterialObject;	// +0x1158, name: inferred - second argument of the function
};

extern Scene *g_scene;	// 0x006c004c
extern PointerList<SceneNode *> g_flaggedNodes;	// 0x006c44dc, nodes with flag 1

// name: inferred - point where two shapes touch, the arguments of 0x4b24a0 fill it
struct ContactPoint
{
	Vector3 m_point;	// +0x00
	Vector3 m_normal;	// +0x0C
	Vector3 m_unk18;	// +0x18
	Vector3 m_unk24;	// +0x24
	float m_depth;		// +0x30
	int m_surface;		// +0x34, of the triangle
};

// VTABLE: FLATOUT 0x006641b8
// name: inferred - joint that keeps two touching bodies apart, the world holds 1024 of them
class ContactJoint : public Joint
{
public:
	virtual void GetSize(JointSize *size);
	virtual void GetRows(JointRows *rows);	// 0x004b50b0

	// name: inferred - puts a link at the end of the chain that CollectLinks makes for the body
	void Append(int index, RigidBody *body)
	{
		m_links[index].m_unkC = NULL;
		m_links[index].m_unk8 = body->m_lastLink;
		if (body->m_lastLink)
			body->m_lastLink->m_unkC = &m_links[index];
		body->m_lastLink = &m_links[index];
	}

	// name: inferred - expanded in 0x4b24a0 and 0x4b25a0
	void Connect(RigidBody *a, RigidBody *b, ContactPoint *contact)
	{
		m_links[0].m_body = a;
		m_links[1].m_body = b;
		m_contact = contact;
	}

	ContactPoint *m_contact;	// +0x34
	float m_restitution;		// +0x38
	float m_friction;			// +0x3C
};

enum
{
	MAX_CONTACTS = 1024	// name: inferred - limit in 0x4b24a0 and 0x4b25a0
};

void SetCause(RigidBody *body, const RigidBody *other);

// name: inferred - simulation of all bodies
class PhysicsWorld : public CollisionSpace
{
public:
	PhysicsWorld();
	~PhysicsWorld();
	void Add(RigidBody *body);
	void Remove(RigidBody *body);
	void Activate(RigidBody *body);
	void Deactivate(RigidBody *body);
	void Move(RigidBody *body);
	void FindPairs();
	void CallMoved();
	void Step(float time);	// 0x004b3e20
	void Unk4b10e0();	// 0x004b10e0, name: inferred - contacts of all pairs and of the bodies with the track
	void StepJoint(Joint *joint, RigidBody **bodies, Matrix **inverseInertias);	// 0x004b6250
	void StepIsland(PointerList<RigidBody *> &bodies, PointerList<Joint *> &joints);	// 0x004b69c0
	void SetTrack(TrackCollision *track);	// 0x004ad580
	// name: inferred - expanded in 0x44c570
	void SetTimeStep(int milliseconds)
	{
		m_milliseconds = milliseconds;
		m_seconds = milliseconds * 0.001f;
		m_unk1E124 = 1.0f / m_seconds;
	}

	void AddContact(RigidBody *body, const Vector3 &point, const Vector3 &normal, float depth, float restitution);
	int CollideBodies(RigidBody *a, RigidBody *b, ContactPoint *contacts, int maxContacts);	// 0x004b1000
	void AddContactJoint(RigidBody *a, RigidBody *b, ContactPoint *contact, unsigned int flags);
	// name: inferred - a body at rest that was hit hard enough moves from now on, expanded twice in 0x4b10e0
	void WakeUp(RigidBody *body, const RigidBody *other)
	{
		body->m_wakeupVelocity = body->m_reactivationVelocity;
		SetCause(body, other);
		body->m_flags &= ~0x40;
		if (body->m_group)
			body->m_group->Dissolve();
		if (body->m_unk1A4)
			body->m_unk1A4(m_seconds, body->m_object);
	}

	LcpSolver m_solver;				// +0x070, 0x4b6250 solves the rows of a joint with it
	PointerList<RigidBody *> m_movedBodies;	// +0x0D0, bodies with flag 0x1000
	PhysicsList<RigidBody *> m_activeBodies;	// +0x0DC, bodies with flag 1
	PointerList<RigidBody *> m_unkEC;		// +0x0EC, 0x4b3e20 collects the bodies of an island and then the ones that fall asleep
	PointerList<Joint *> m_unkF8;			// +0x0F8, joints of an island
	PointerList<ShapePair *> m_pairs;		// +0x104, of the active bodies, found by 0x4ad880
	ContactPoint m_contacts[MAX_CONTACTS];	// +0x110
	int m_numContacts;				// +0xE110
	TrackCollision *m_track;		// +0xE114, given to 0x4adb40
	SurfaceProperties *m_surfaces;	// +0xE118
	ContactJoint m_contactJoints[MAX_CONTACTS];	// +0xE11C
	int m_numContactJoints;			// +0x1E11C
	float m_seconds;				// +0x1E120, time since the last update, given to the callbacks
	float m_unk1E124;				// +0x1E124, 1 / m_seconds
	int m_milliseconds;				// +0x1E128
	float m_stepSeconds;			// +0x1E12C, name: inferred - copy of m_seconds for the solver, see 0x4b69c0
	float m_unk1E130;				// +0x1E130, copy of m_unk1E124
	float m_unk1E134;				// +0x1E134
	float m_unk1E138;				// +0x1E138
	float m_unk1E13C;				// +0x1E13C
	float m_unk1E140;				// +0x1E140
	CollisionCallback m_collisionCallback;	// +0x1E144, 0x451ba0 stores 0x40d930 here
	float m_unk1E148;				// +0x1E148
};

extern int g_lastShapeGroup;	// 0x006c0048
int GetNewShapeGroup();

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
	void FindShadow(const TrackCollision *collision, const Image *shadowMap);	// 0x004c0900

	bool m_unk0;				// +0x00
	unsigned char m_unk1;		// +0x01
	unsigned char m_unk2;		// +0x02
	unsigned char m_unk3;		// +0x03
	const TrackTriangle *m_unk4;	// +0x04, the triangle 0x4b30c0 found last, it is tried first
	Vector3 m_unk8;				// +0x08
};

// name: inferred - where an object hangs on another one, the angles are in radians
struct PanelJoint
{
	int m_isUsed;				// +0x00
	Vector3 m_position;			// +0x04, name: string - "Position", place of the dummy with this name inside of the box of the object
	Vector3 m_minAngle;			// +0x10, name: string
	Vector3 m_maxAngle;			// +0x1C, name: string
	Vector3 m_restAngle;		// +0x28, name: string
	Vector3 m_stiffness;		// +0x34, name: string
};

// INSTANCE: FLATOUT 0x004171e0 ??_GDynamicObject@@UAEPAXI@Z
// VTABLE: FLATOUT 0x0065dc88
// name: inferred - the aligned matrix makes the members start at +0x010
class DynamicObject
{
public:
	DynamicObject();
	DynamicObject(Car *car, ObjectNode *node, LuaState *lua, const Dummy *dummies, int numDummies);
	void Init(Car *car, ObjectNode *node);
	virtual ~DynamicObject();							// 0x00426e80
	virtual void SetUnk34C(const Vector3 &value);
	virtual void Unk8(const PointerList<DynamicObject *> &objects, const Dummy *dummies, int numDummies);	// 0x00427900
	virtual void Reset();
	virtual void ShowAtStart();
	virtual void Unk14(ObjectState *state);				// 0x00428c80
	virtual void Show(ObjectState *state);				// 0x00417b10
	virtual void Hide();								// 0x00428d30
	virtual void Unk20(PhysicsWorld *world, float time);								// 0x00427e90
	virtual void Unk24(const Array<Contact> &contacts);								// 0x004286a0
	virtual void Unk28();								// 0x00428980
	virtual void Unk2C();								// 0x00428a70
	virtual void Load(LuaState *lua, const Dummy *dummies, int numDummies);	// 0x004270c0

	void CollectContacts(Array<Contact> &result, const Array<Contact> &contacts);	// 0x00427b60
	void SetCrashVolume(const Vector2 &volume) { m_crashVolume = Vector2(volume.x, volume.y); }	// name: inferred - "CrashVolume" in 0x4270c0

	int m_unk10;				// +0x010
	ObjectNode *m_nodes[2];		// +0x014, 0x42e850 shows the second one when the mesh of the engine is 2
	ObjectParts *m_nodeParts[2];	// +0x01C, name: inferred - what "crash.dat" holds for each of the two nodes
	int m_unk24;				// +0x024
	PanelJoint m_joints[2];		// +0x028, name: string - "Joints"
	Vector3 m_unkA8;			// +0x0A8
	Vector3 m_unkB4;			// +0x0B4
	Vector3 m_unkC0;			// +0x0C0
	ObjectState m_state;		// +0x0CC
	String m_parentName;		// +0x0E0, name: string - "Parent"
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
	// these and the last three have the names of the entries in the script table, times the mass of the car
	Vector2 m_unlockMomentum;	// +0x35C, name: string, x: damage that starts 0x428980
	float m_releaseMomentum;	// +0x364, name: string, damage that starts 0x428a70
	float m_damage;				// +0x368
	Vector2 m_crashVolume;		// +0x36C, name: string, without the mass
	Vector2 m_crashMomentum;	// +0x374, name: string
	float m_crashNominal;		// +0x37C, name: string
};

void ApplyGravity(float time, void *object);
void UpdateNode(float time, void *object);	// 0x004287d0

#endif
