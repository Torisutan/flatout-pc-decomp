// Objects of the level that a car can push away: posts, signs, things that hang on a hinge or a joint.
// File name: inferred (0x4c95e0 creates them from the scripts, their error texts call them "dynamic object").
#ifndef TRACKOBJECT_H
#define TRACKOBJECT_H

#include "DynamicObject.h"
#include "LuaTable.h"

class TrackModel;

// VTABLE: FLATOUT 0x0066466c
// INSTANCE: FLATOUT 0x004c52b0 ??_GTrackObject@@UAEPAXI@Z
// name: inferred - class of objects with "Type" 1
class TrackObject
{
public:
	TrackObject();
	virtual ~TrackObject() {}
	virtual void Init(const char *name, LuaState *lua, const LuaValue &script, TrackModel *node, const char *dummyName,
		const Matrix &matrix, const Dummy *dummies, int dummyCount);	// 0x004c52e0
	virtual void Reset();
	virtual void ApplyForces(float time);

	Quaternion m_startRotation;	// +0x010
	Vector3 m_startPosition;	// +0x020
	TrackModel *m_node;			// +0x02C
	RigidBody m_body;			// +0x030
	ObjectState m_state;		// +0x210
	float m_radius;				// +0x224
};

// VTABLE: FLATOUT 0x00664b64
// INSTANCE: FLATOUT 0x004d4de0 ??_GHingeTrackObject@@UAEPAXI@Z
// name: inferred - "Hinge" is the table with its settings in the script, class of objects with "Type" 2
class HingeTrackObject : public TrackObject
{
public:
	HingeTrackObject();
	virtual ~HingeTrackObject() {}
	virtual void Init(const char *name, LuaState *lua, const LuaValue &script, TrackModel *node, const char *dummyName,
		const Matrix &matrix, const Dummy *dummies, int dummyCount);	// 0x004d4eb0
	virtual void Reset();

	HingeJoint m_joint;			// +0x230
	JointLimits m_limits;		// +0x300
};

// name: string - "wiredummy_" 0x6648b0 is the name of its ends in 0x4c97c0; 0x4d23c0 lets it hang and swing
class Wire
{
public:
	Wire()
	{
		m_unk340 = 0;
		m_unk344 = 0.0f;
		m_unk348 = 0;
	}
	~Wire() {}	// evidence: 0x4c9100 tests the pointer before it frees a wire, so there is a destructor
	void Init(const Vector3 &start, const Vector3 &end, const RigidBody *startBody, const RigidBody *endBody);	// 0x004d1ae0, contains inline assembly
	void Update(float time);	// 0x004d23c0
	void Reset();				// 0x004d1cf0, contains inline assembly

	// evidence: all four parts are copied, and the frames of 0x4d1cf0 and 0x4d23c0 are aligned to 16 bytes for points on the stack
	Vector4 m_rest[16];		// +0x000, name: inferred - the wire at rest, 0x4d1cf0 lets it hang for 300 steps and keeps the result here
	Vector4 m_previous[16];	// +0x100, name: inferred - the points one step before, see 0x4d23c0
	Vector4 m_points[16];	// +0x200, name: inferred
	Vector4 m_ends[2];		// +0x300, name: inferred - the ends in the space of their bodies, see 0x4d1ae0
	Vector3 m_center;		// +0x320, name: inferred - 0x4d1ae0 puts it between the ends
	float m_radius;			// +0x32C, name: inferred - the length and 5 more
	const RigidBody *m_bodies[2];	// +0x330
	float m_segmentLength;	// +0x338, name: inferred - 0x4d1cf0 divides the length by the 17 parts between the ends and the 16 points
	float m_length;			// +0x33C, name: inferred - of the arc between the ends
	int m_unk340;			// +0x340, 0x4d5920 sets it to 1 when an end breaks off
	float m_unk344;			// +0x344
	int m_unk348;			// +0x348
	int m_unk34C;			// +0x34C
};

// VTABLE: FLATOUT 0x00664be8
// INSTANCE: FLATOUT 0x004d5370 ??_GJointTrackObject@@UAEPAXI@Z
// name: inferred - "Joint" is the table with its settings in the script, class of objects with "Type" 3
class JointTrackObject : public TrackObject
{
public:
	JointTrackObject();
	virtual ~JointTrackObject();	// 0x004d5390
	virtual void Init(const char *name, LuaState *lua, const LuaValue &script, TrackModel *node, const char *dummyName,
		const Matrix &matrix, const Dummy *dummies, int dummyCount);	// 0x004d5480
	virtual void Reset();

	UniversalJoint m_joint;		// +0x230
	JointLimits m_limits;		// +0x330
	Wire *m_unk344;			// +0x344, the wire that starts here, see 0x4c97c0
	Wire *m_unk348;			// +0x348, the wire that ends here
	String m_name;				// +0x34C
};

void ApplyTrackObjectForces(float time, void *object);
void UpdateTrackObject(float time, void *object);	// 0x004c5a60
// name: inferred - expanded four times each in 0x4c0900, one half of a byte as a number from 0 to 255
inline unsigned int GetLowPart(unsigned int value)
{
	value &= 0x0F;
	return (value << 4) | value;
}
inline unsigned int GetHighPart(unsigned int value)
{
	return (value & 0xF0) | (value >> 4);
}

void DetachPartners(float time, void *object);
void ResetSmashObjects();	// 0x004c50f0
void ClearSmashValues();		// 0x004c4f80

struct DrawCall;
struct MaterialRecord;
class Image;
class File;
class LoadingScreen;
struct TreePicture;
class Tree;
class TrackPart;

// name: inferred - the objects of a level, created by 0x4ca150 while it reads the level; only these members are known
class TrackObjects
{
public:
	TrackObjects();		// 0x004c8b50
	~TrackObjects();
	// name: inferred - reads the models and the objects of the level, copy protected
	void Load(ActiveNodes *nodes, const char *stage, const char *objects, int weather, int a, int b, int detail, LoadingScreen *screen, float progress);	// 0x004ca150
	void SetFolders(const char *a, const char *b, const char *c);
	TrackObject *Create(const char *name, LuaState *lua, TrackModel *node, const char *dummyName, const Matrix &matrix,
		int group, const Dummy *dummies, int dummyCount);
	void Show(ActiveNodes *nodes, PhysicsWorld *physics, const Image *shadowMap, const TrackCollision *collision);
	void Hide(ActiveNodes *nodes, PhysicsWorld *physics);
	void CreateWires(const Dummy *dummies, int count);	// 0x004c97c0
	// name: inferred - expanded in 0x4bc4b0, which reads both values before it stores the first
	void SetMakeMaterial(Material *(*makeMaterial)(const MaterialRecord *record, void *object), void *object)
	{
		m_makeMaterial = makeMaterial;
		m_makeMaterialObject = object;
	}
	void Reset(PhysicsWorld *physics, const Image *shadowMap, const TrackCollision *collision);	// 0x004c9510

	String m_unk0;					// +0x000, folders, see Scene::SetFolders. 0x4c9100 destroys them one by one, so they are no array
	String m_unk1C;					// +0x01C
	String m_unk38;					// +0x038
	int m_unk54[3];					// +0x054
	Matrix m_unk60;					// +0x060, 0x44ad00 copies it to the start of the PhysicsWorld
	PointerList<TrackObject *> m_objects;	// +0x0A0
	PointerList<JointTrackObject *> m_jointObjects;	// +0x0AC
	PointerList<Wire *> m_wires;	// +0x0B8
	PointerList<Material *> m_materials;	// +0x0C4
	Material *(*m_makeMaterial)(const MaterialRecord *record, void *object);	// +0x0D0, see Scene
	void *m_makeMaterialObject;		// +0x0D4
	ModelBuffer *m_buffers;			// +0x0D8
	DrawCall *m_parts;				// +0x0DC
	TrackPart *m_trackParts;		// +0x0E0
	TrackModel *m_trackModels;		// +0x0E4, the nodes of the objects
	Model *m_models;				// +0x0E8
	int m_numTrees;					// +0x0EC
	Tree *m_trees;					// +0x0F0
	TreePicture *m_treePictures;	// +0x0F4, the far trees
	Material *m_farTreeMaterials[2];	// +0x0F8, by Tree::m_kind like the next three, 0x47e080 draws the layers 15 and 16 with them. The constructor clears four arrays of two
	Material *m_trunkMaterials[2];	// +0x100, only the first one is drawn (layer 10)
	Material *m_branchMaterials[2];	// +0x108, layers 11 and 12
	Material *m_leafMaterials[2];	// +0x110, layers 13 and 14
	Color *m_leafColors;			// +0x118
	BodyGroup *m_groups;			// +0x11C
	int m_numParts;					// +0x120
	int m_numTrackParts;			// +0x124
	int m_numGroups;				// +0x128
	int m_unk12C;					// +0x12C
};

extern DrawCall g_wireDrawCall;	// 0x00695020
// name: inferred - lower and upper point of the strip at one place of a wire, four times in 0x4d2e90
inline void SetWireVertices(SpriteVertex *vertices, const Vector4 &point, float u)
{
	vertices[0].m_position.x = point.x;
	vertices[0].m_position.y = point.y - 0.05f;
	vertices[0].m_position.z = point.z;
	vertices[0].m_color = 0xFFFFFFFF;
	vertices[0].m_u = u;
	vertices[0].m_v = 1.0f;
	vertices[1].m_position.x = point.x;
	vertices[1].m_position.y = point.y + 0.05f;
	vertices[1].m_position.z = point.z;
	vertices[1].m_color = 0xFFFFFFFF;
	vertices[1].m_u = u;
	vertices[1].m_v = 0.0f;
}
void DrawWires(const PointerList<Wire *> &wires, const CameraView *view, Material *material);	// 0x004d2e90
const char *ReadLevelString(File *file);	// 0x004ca110
int CompareNodeNames(const void *a, const void *b);	// 0x004c9760

#endif
