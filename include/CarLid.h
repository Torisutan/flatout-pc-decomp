// Lid of the car that opens on its own: driven by the movement of the car, without a body until it breaks off.
// File name: inferred (class with vtable 0x65e968, constructed by 0x42c530).
#ifndef CARLID_H
#define CARLID_H

#include "Car.h"
#include "DynamicObject.h"
#include "ScriptHost.h"

// VTABLE: FLATOUT 0x0065e968
// name: inferred - 0x42cc70 opens and closes it with the speed of its place, up to "MaxAngle"; 0x424490 makes two of them for a car
class CarLid : public DynamicObject
{
public:
	CarLid(Car *car, ObjectNode *node, LuaState *lua, bool isFront);
	virtual ~CarLid() {}							// 0x0042c650
	virtual void SetUnk34C(const Vector3 &value);	// 0x0042c680
	virtual void Reset();
	virtual void Unk20(PhysicsWorld *world, float time);			// 0x0042cc70
	virtual void Unk24(const Array<Contact> &contacts);	// 0x0042d3d0

	virtual void Load(LuaState *lua);						// 0x0042c740
	void SetNormal(const Vector3 &normal);			// 0x0042cb80
	void Unk42d1b0();								// 0x0042d1b0

	float m_springRate;		// +0x380, name: inferred - times the angle in 0x42cc70
	float m_damping;		// +0x384, name: inferred - times the speed of the angle
	float m_restPosition;	// +0x388
	float m_position;		// +0x38C, m_maxPosition when it is open
	float m_minPosition;	// +0x390
	float m_maxPosition;	// +0x394
	float m_openingSpeed;	// +0x398
	float m_maxAngle;		// +0x39C, name: string - "MaxAngle", in radians
	Vector3 m_normal;		// +0x3A0, from "OrientationAngle"
	Vector3 m_direction;	// +0x3AC, at right angles to the axis and the normal
	Vector3 m_unk3B8;		// +0x3B8
	Vector3 m_previousSpeed;	// +0x3C4, of its place
	int m_unk3D0;			// +0x3D0, it moves only while this is set
	bool m_isFront;			// +0x3D4, the hinge is at the smaller z of the box
	float m_openTime;		// +0x3D8
};

#endif
