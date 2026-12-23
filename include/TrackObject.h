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
	virtual void ApplyForces(void *world);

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

void ApplyTrackObjectForces(void *world, void *object);
void UpdateTrackObject(void *world, void *object);	// 0x004c5a60
void Unk4c0900(void *a, ObjectState *state, void *b);	// 0x004c0900
void DetachPartners(void *world, void *object);

// name: inferred - the objects of a level, created by 0x4ca150 while it reads the level; only these members are known
class TrackObjects
{
public:
	TrackObject *Create(const char *name, LuaState *lua, ObjectNode *node, const char *dummyName, const Matrix &matrix,
		int group, const Dummy *dummies, int dummyCount);
	void Show(ActiveNodes *nodes, PhysicsWorld *physics, void *a, void *b);
	void Hide(ActiveNodes *nodes, PhysicsWorld *physics);
	void Unk4c9510(PhysicsWorld *physics, void *a, void *b);	// 0x004c9510, resets all objects

	int m_unk0[24];					// +0x000
	Matrix m_unk60;					// +0x060, 0x44ad00 copies it to the start of the RaceWorld
	PointerList<TrackObject *> m_objects;	// +0x0A0
	PointerList<JointTrackObject *> m_jointObjects;	// +0x0AC
	int m_unkB8[25];				// +0x0B8
	BodyGroup *m_groups;			// +0x11C
};

int CompareNodeNames(const void *a, const void *b);	// 0x004c9760

#endif
