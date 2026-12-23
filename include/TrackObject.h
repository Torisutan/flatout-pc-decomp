// Objects of the level that a car can push away: posts, signs, things that hang on a hinge or a joint.
// File name: inferred (0x4c95e0 creates them from the scripts, their error texts call them "dynamic object").
#ifndef TRACKOBJECT_H
#define TRACKOBJECT_H

#include "DynamicObject.h"
#include "LuaTable.h"

// VTABLE: FLATOUT 0x0066466c
// INSTANCE: FLATOUT 0x004c52b0 ??_GTrackObject@@UAEPAXI@Z
// name: inferred - class of objects with "Type" 1
class TrackObject
{
public:
	TrackObject();
	virtual ~TrackObject() {}
	virtual void Init(const char *name, LuaState *lua, const LuaValue &script, ObjectNode *node, const char *dummyName,
		const Matrix &matrix, const Dummy *dummies, int dummyCount);	// 0x004c52e0
	virtual void Reset();
	virtual void ApplyForces(float time);

	Quaternion m_startRotation;	// +0x010
	Vector3 m_startPosition;	// +0x020
	ObjectNode *m_node;			// +0x02C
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
	virtual void Init(const char *name, LuaState *lua, const LuaValue &script, ObjectNode *node, const char *dummyName,
		const Matrix &matrix, const Dummy *dummies, int dummyCount);	// 0x004d4eb0
	virtual void Reset();

	HingeJoint m_joint;			// +0x230
	JointLimits m_limits;		// +0x300
};

// name: inferred - what 0x4d5920 changes in the objects at the other end, only these members are known
struct JointPartner
{
	int m_unk0[208];			// +0x000
	int m_unk340;				// +0x340
	float m_unk344;				// +0x344
};

// VTABLE: FLATOUT 0x00664be8
// INSTANCE: FLATOUT 0x004d5370 ??_GJointTrackObject@@UAEPAXI@Z
// name: inferred - "Joint" is the table with its settings in the script, class of objects with "Type" 3
class JointTrackObject : public TrackObject
{
public:
	JointTrackObject();
	virtual ~JointTrackObject();	// 0x004d5390
	virtual void Init(const char *name, LuaState *lua, const LuaValue &script, ObjectNode *node, const char *dummyName,
		const Matrix &matrix, const Dummy *dummies, int dummyCount);	// 0x004d5480
	virtual void Reset();

	UniversalJoint m_joint;		// +0x230
	JointLimits m_limits;		// +0x330
	JointPartner *m_unk344;		// +0x344
	JointPartner *m_unk348;		// +0x348
	String m_name;				// +0x34C
};

void ApplyTrackObjectForces(float time, void *object);
void UpdateTrackObject(float time, void *object);	// 0x004c5a60
void Unk4c0900(void *a, ObjectState *state, void *b);	// 0x004c0900
void DetachPartners(float time, void *object);

struct ModelUnk10;

// name: string - "wiredummy_" 0x6648b0 is the name of its ends in 0x4c97c0; 0x4d23c0 lets it hang and swing
class Wire
{
public:
	void Update(float time);	// 0x004d23c0

	int m_unk0[208];		// +0x000
	int m_unk340;			// +0x340
};

// VTABLE: FLATOUT 0x006671b0
// name: inferred - something of the track that is drawn, number 11, 0x24 bytes
class TrackDrawnB : public DrawnObject
{
public:
	TrackDrawnB();
	virtual ~TrackDrawnB() {}

	int m_type;				// +0x04, as in Dummy::m_unk4
	int m_unk8[7];			// +0x08
};

// VTABLE: FLATOUT 0x006671a8
// name: inferred - the same with number 6, 0x4C bytes
class TrackDrawn6 : public DrawnObject
{
public:
	TrackDrawn6();
	virtual ~TrackDrawn6() {}

	int m_type;				// +0x04
	int m_unk8;				// +0x08
	int m_unkC;				// +0x0C
	int m_unk10;			// +0x10
	int m_unk14[4];			// +0x14
	int m_unk24;			// +0x24
	int m_unk28;			// +0x28
	int m_unk2C[6];			// +0x2C
	int m_unk44;			// +0x44
	int m_unk48;			// +0x48
};

// VTABLE: FLATOUT 0x00667198
// name: inferred - the same with number 12 and a matrix, 0x70 bytes
class TrackDrawnC : public DrawnObject
{
public:
	TrackDrawnC();
	virtual ~TrackDrawnC() {}

	int m_type;				// +0x04
	int m_unk8;				// +0x08
	int m_unkC;				// +0x0C
	Matrix m_unk10;			// +0x10
	int m_unk50[3];			// +0x50
	int m_unk5C;			// +0x5C
	int m_unk60;			// +0x60
	int m_unk64;			// +0x64
	int m_unk68;			// +0x68
};

// name: inferred - 0x1C bytes, only the size is known
struct TrackUnkF4
{
	~TrackUnkF4() {}	// evidence: 0x4c9100 frees the array 4 bytes in front of it, so there is a destructor

	int m_unk0[7];			// +0x00
};

// name: inferred - the objects of a level, created by 0x4ca150 while it reads the level; only these members are known
class TrackObjects
{
public:
	~TrackObjects();
	void SetFolders(const char *a, const char *b, const char *c);
	TrackObject *Create(const char *name, LuaState *lua, ObjectNode *node, const char *dummyName, const Matrix &matrix,
		int group, const Dummy *dummies, int dummyCount);
	void Show(ActiveNodes *nodes, PhysicsWorld *physics, void *a, void *b);
	void Hide(ActiveNodes *nodes, PhysicsWorld *physics);
	void Unk4c9510(PhysicsWorld *physics, void *a, void *b);	// 0x004c9510, resets all objects

	String m_folders[3];			// +0x000, see Scene::SetFolders
	int m_unk54[3];					// +0x054
	Matrix m_unk60;					// +0x060, 0x44ad00 copies it to the start of the PhysicsWorld
	PointerList<TrackObject *> m_objects;	// +0x0A0
	PointerList<JointTrackObject *> m_jointObjects;	// +0x0AC
	PointerList<Wire *> m_wires;	// +0x0B8
	PointerList<Material *> m_materials;	// +0x0C4
	int m_unkD0[2];					// +0x0D0, see Scene::m_unk1154
	ModelBuffer *m_buffers;			// +0x0D8
	DrawCall *m_parts;				// +0x0DC
	TrackDrawnB *m_unkE0;			// +0x0E0
	TrackDrawn6 *m_unkE4;			// +0x0E4
	Model *m_models;				// +0x0E8
	int m_numUnkF0;					// +0x0EC
	TrackDrawnC *m_unkF0;			// +0x0F0
	TrackUnkF4 *m_unkF4;			// +0x0F4
	int m_unkF8[8];					// +0x0F8
	ModelUnk10 *m_unk118;			// +0x118
	BodyGroup *m_groups;			// +0x11C
	int m_numParts;					// +0x120
	int m_unk124[3];				// +0x124
};

int CompareNodeNames(const void *a, const void *b);	// 0x004c9760

#endif
