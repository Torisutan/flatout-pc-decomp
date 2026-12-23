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
#include "Material.h"
#include "Model.h"
#include "ObjectParts.h"
#include "SectorTree.h"
#include "SkyDome.h"
#include "VectorMath.h"

class CameraView;
class Car;
struct Contact;
class DynamicObject;
class Ragdoll;
class TrackObjects;
class TrackCollision;
class RigidBody;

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

	~BodyGroup() {}	// evidence: 0x4c9100 frees the array 4 bytes in front of it, so there is a destructor
	void Dissolve();
	void Connect();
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
	void Unk4aba80(float time);	// 0x004aba80, name: inferred - moves and turns the body by its speed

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
	float GetForwardSpeed() const { return m_speed.x * m_matrix.m[2][0] + m_speed.y * m_matrix.m[2][1] + m_speed.z * m_matrix.m[2][2]; }

	Matrix m_matrix;			// +0x000
	CollisionShape m_shape;		// +0x040
	BodyGroup *m_group;	// +0x0B0
	unsigned int m_flags;		// +0x0B4
	CenterBox m_box;			// +0x0B8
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
	CenterBox *m_boxes;			// +0x170, two of them for a body with flag 0x80
	int m_bonusType;			// +0x174
	RigidBody *m_cause;			// +0x178, the body that set this one in motion
	Array<Contact> *m_contacts;	// +0x17C, list of the car
	JointList m_links;			// +0x180
	void *m_object;				// +0x190, DynamicObject or TrackObject, given to the callbacks
	Ragdoll *m_ragdoll;		// +0x194, used by the callback 0x4c01c0
	BodyCallback m_applyForces;	// +0x198
	BodyCallback m_moved;		// +0x19C
	int m_unk1A0;				// +0x1A0
	BodyCallback m_unk1A4;		// +0x1A4
	BonusCallback m_bonusHit;	// +0x1A8, called with the object of m_cause
	BodyRecord m_unk1AC;		// +0x1AC
	ListNode<RigidBody *> *m_activeNode;	// +0x1D4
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
	virtual void Draw(const CameraView *view, int a, DrawList *lists) {}	// 0x00484c50
};

// INSTANCE: FLATOUT 0x00666e98 ??_7SceneNode@@6B@
// INSTANCE: FLATOUT 0x004ef4c0 ??_GSceneNode@@UAEPAXI@Z
// name: inferred - base of Dummy and of a class of the track with 0x4C bytes (constructor 0x4f9280, own members from +0x14 on, its destructor
// 0x4f92b0 goes on in 0x4ef4e0, which takes the node out of the list of the nodes with flag 1)
class SceneNode : public DrawnObject
{
public:
	SceneNode() {}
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

	Vector3 m_boxMin;			// +0x14
	Vector3 m_boxMax;			// +0x20
	Vector3 m_center;			// +0x2C
	float m_radius;				// +0x38
	Matrix m_matrix;			// +0x40
	Matrix m_worldMatrix;		// +0x80
	Dummy *m_parent;			// +0xC0, a wheel (0x434cb0) or another node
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
		m_bones.m_count = 0;
		m_bones.m_matrices = NULL;
	}
	virtual void Draw(const CameraView *view, int a, DrawList *lists);	// 0x004ef570

	void Detach();

	// name: inferred - inlined in 0x428c00 and 0x426db0
	void SetParent(Dummy *parent)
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
	bool TestBox(const Vector3 &center, const Vector3 &halfSize, unsigned int planes, unsigned int &crossed) const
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
	bool TestSphere(const Vector3 &center, float radius, unsigned int planes, unsigned int &crossed) const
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
	ActiveNodes();
	virtual ~ActiveNodes();

	void Remove(ObjectNode *node);
	void FreeFlaggedNodes();
	void LoadVisibility(const char *name);
	void SetSector(int index, Sector *sector);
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
	TreeNode *m_tree;			// +0x130, the children of node n are 2 * n and 2 * n + 1, the first one is 1
	SectorBox *m_treeBoxes;		// +0x134
	int m_unk138;				// +0x138
	int m_unk13C;				// +0x13C
	Vector3 m_treeMin;			// +0x140
	Vector3 m_treeMax;			// +0x14C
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
	int m_unk0;				// +0x00
	float m_friction;		// +0x04
	float m_restitution;	// +0x08
	int m_unkC[2];			// +0x0C
};

// name: inferred - effects of a wheel on this ground, read by 0x42c280, 0x42ed00 and 0x42f190
struct GroundKind
{
	int m_unk0;				// +0x00
	int m_kind;				// +0x04, on 2 the car is put back at once, see 0x42c280
	int m_unk8[4];			// +0x08
	float m_wheelRestitution;	// +0x18, 0x41aa20 multiplies the contact of a wheel with it
	int m_unk1C[2];			// +0x1C
	int m_effects[2][2];	// +0x24, kind and number of the two effects of a turning wheel
	int m_unk34[2];			// +0x34
	int m_skidMark;			// +0x3C
	bool m_unk40;			// +0x40
};

enum
{
	MAX_SURFACES_OF_TRACK = 32	// name: inferred - the table of the surfaces is exactly as long as the space before the next one
};

class Flares;
class Water;

// name: inferred - triangles of the track that light and shadow need, two arrays from malloc
struct SceneMesh
{
	~SceneMesh()
	{
		free(m_unk18);
		free(m_unk1C);
	}

	int m_unk0[6];			// +0x00
	void *m_unk18;			// +0x18
	void *m_unk1C;			// +0x1C
};

// name: inferred - first part of a scene with a constructor and destructor of its own, 0x4b8eb0 and 0x4b8f40
struct SceneContents
{
	SceneContents();
	~SceneContents();

	Texture *m_unk0;			// +0x000
	Texture *m_unk4;			// +0x004
	Texture *m_unk8;			// +0x008, 0x4686f0 gives it to the material of the water
	SceneMesh *m_unkC;			// +0x00C, given to the objects of the track together with the next one
	TrackCollision *m_collision;	// +0x010
	int m_unk14[3];				// +0x014
	ActiveNodes m_nodes;		// +0x020
	PhysicsWorld *m_physics;	// +0x1A0
	SurfaceProperties m_surfaces[MAX_SURFACES_OF_TRACK];	// +0x1A4, given to the world in 0x44a5f0
	GroundKind m_groundKinds[MAX_SURFACES_OF_TRACK];	// +0x424, as many as surfaces, the exact number is not known
	int m_unkCA4[20];			// +0xCA4
	TrackObjects *m_objects;	// +0xCF4
	Water *m_water;				// +0xCF8
	SkyDomeOwner m_sky;			// +0xCFC
	Flares *m_flares;			// +0xD00
	int m_unkD04[23];			// +0xD04
	Vector4 m_unkD60;			// +0xD60, Race::LoadPlayers 0x44abd0 copies it to 0x6c0aa0, 0x465320 gives it to the smoke as color
	int m_unkD70[25];			// +0xD70
	float m_unkDD4;				// +0xDD4, far clipping of the camera
	int m_unkDD8[2];			// +0xDD8
	Material m_unkDE0;			// +0xDE0
	Material m_unkE80;			// +0xE80
	Material m_unkF20;			// +0xF20
};

struct MaterialRecord;
class LoadingScreen;

// VTABLE: FLATOUT 0x006641c4
// INSTANCE: FLATOUT 0x004b8e90 ??_GScene@@UAEPAXI@Z
// name: inferred - the scene the objects are in, its constructor 0x4b8a10 makes it the g_scene
class Scene : public SceneContents
{
public:
	Scene();					// 0x004b8a10
	virtual ~Scene();
	// name: inferred - reads the settings of the stage and the data of the track
	void Load(const char *stage, const char *surfaces, const char *tireDynamics, int c, int d, LoadingScreen *screen, float progress, int e);	// 0x004b9250
	void LoadObjects(const char *stage, const char *objects, float progress, int detail, LoadingScreen *screen);	// 0x004bc4b0, name: inferred - "geometry/track_bvh.gen" and the dynamic objects
	void Unk4bc860();			// 0x004bc860
	void SetFolders(const char *a, const char *b, const char *c);
	void LoadCollision();
	void UpdateWires();
	void DrawSky(CameraView *view, int time);	// 0x004c68b0

	int m_weather;				// +0x0FD0, name: inferred - number of the weather in the names "shadowmap_w%i.dat" and "vertexcolors_w%i.w32", which start with 1
	int m_unkFD4[11];			// +0x0FD4
	Material m_unk1000;			// +0x1000
	int m_unk10A0[22];			// +0x10A0
	DrawCall *m_unk10F8;		// +0x10F8, two arrays
	DrawCall *m_unk10FC;		// +0x10FC
	String m_unk1100;			// +0x1100
	String m_unk111C;			// +0x111C, folder of "geometry/track_bvh.gen"
	String m_path;			// +0x1138, folder of "geometry/track_cdb.gen" and "lighting/shadowmap_w%i.dat"
	Material *(*m_makeMaterial)(const MaterialRecord *record, void *object);	// +0x1154, name: inferred - 0x4688d0 stores 0x4686f0
	void *m_makeMaterialObject;	// +0x1158, name: inferred - second argument of the function
};

extern Scene *g_scene;	// 0x006c004c
extern PointerList<ObjectNode *> g_flaggedNodes;	// 0x006c44dc, nodes with flag 1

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
	virtual void Unk4();	// 0x004b50b0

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

int CollideBodies(RigidBody *a, RigidBody *b, ContactPoint *contacts, int maxContacts);
int CollideBoxes(const CenterBox &aBox, const CenterBox &bBox, RigidBody *a, RigidBody *b, ContactPoint *contacts, int maxContacts);	// 0x004aea90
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
	void SetTrack(TrackCollision *track);	// 0x004ad580
	// name: inferred - expanded in 0x44c570
	void SetTimeStep(int milliseconds)
	{
		m_milliseconds = milliseconds;
		m_seconds = milliseconds * 0.001f;
		m_unk1E124 = 1.0f / m_seconds;
	}

	void AddContact(RigidBody *body, const Vector3 &point, const Vector3 &normal, float depth, float restitution);
	void AddContactJoint(RigidBody *a, RigidBody *b, ContactPoint *contact, unsigned int flags);

	PointerList<RigidBody *> m_movedBodies;	// +0x0D0, bodies with flag 0x1000
	LinkedList<RigidBody *> m_activeBodies;	// +0x0DC, bodies with flag 1
	PointerList<int> m_unkEC;				// +0x0EC
	PointerList<int> m_unkF8;				// +0x0F8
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
	int m_unk1E12C[2];				// +0x1E12C
	float m_unk1E134;				// +0x1E134
	float m_unk1E138;				// +0x1E138
	float m_unk1E13C;				// +0x1E13C
	float m_unk1E140;				// +0x1E140
	CollisionCallback m_collisionCallback;	// +0x1E144, 0x451ba0 stores 0x40d930 here
	float m_unk1E148;				// +0x1E148
};

extern int g_lastShapeGroup;	// 0x006c0048
int GetNewShapeGroup();

void CollectContacts(Array<Contact> &result, const Array<Contact> &contacts);	// 0x00427b60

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
	virtual void Unk8(const PointerList<DynamicObject *> &objects, int a, int b);	// 0x00427900
	virtual void Reset();
	virtual void ShowAtStart();
	virtual void Unk14(ObjectState *state);				// 0x00428c80
	virtual void Show(ObjectState *state);				// 0x00417b10
	virtual void Hide();								// 0x00428d30
	virtual void Unk20(PhysicsWorld *world, float time);								// 0x00427e90
	virtual void Unk24(const Array<Contact> &contacts);								// 0x004286a0
	virtual void Unk28();								// 0x00428980
	virtual void Unk2C();								// 0x00428a70
	virtual void Unk30(int a, int b, int c);			// 0x004270c0

	int m_unk10;				// +0x010
	ObjectNode *m_unk14;		// +0x014
	ObjectNode *m_unk18;		// +0x018, 0x42e850 shows it when the mesh of the engine is 2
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

void ApplyGravity(float time, void *object);
void UpdateNode(float time, void *object);	// 0x004287d0

#endif
