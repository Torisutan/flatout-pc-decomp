// Object that hangs on the track by a hinge.
// File name: inferred (class with vtable 0x65dcbc, constructed by 0x417200).
#ifndef HINGEDOBJECT_H
#define HINGEDOBJECT_H

#include "DynamicObject.h"

// VTABLE: FLATOUT 0x0065dcbc
// name: inferred - turns about a hinge on the track, 0x417560 puts it back when it no longer moves
class HingedObject : public DynamicObject
{
public:
	HingedObject(Track *track, ObjectNode *node, int a, int b, int c, bool turnsBack);
	virtual ~HingedObject() {}						// 0x00417340
	virtual void Reset();
	virtual void Unk14(ObjectState *state);
	virtual void Hide();
	virtual void Unk20(int a, float time);
	virtual void Unk24(const Array<Contact> &contacts);	// 0x004176e0

	// name: inferred - inlined in 0x417420, 0x417560 and 0x417b60
	void RemoveJoint()
	{
		m_body.RemoveLink(&m_joint.m_links[1]);
		m_track->m_body.RemoveLink(&m_joint.m_links[0]);
	}

	HingeJoint m_joint;		// +0x380
	JointLimits m_limits;	// +0x450
	float m_restTime;		// +0x464
};

#endif
