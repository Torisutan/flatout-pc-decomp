// Connections of simulated bodies.
// File name: inferred (0x4acbb0, 0x4acbe0 and 0x503d20 set up the joints).
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
#ifndef JOINT_H
#define JOINT_H

#include "VectorMath.h"

class Joint;
class RigidBody;

// name: inferred - a float given by its bits. The exe holds both infinities as finished data; VC 7.1 makes no infinity from a calculation of constants,
// see docs/FACTS.md
union FloatBits
{
	unsigned int m_bits;
	float m_value;
};

extern FloatBits g_infinity;		// 0x006948f4
extern FloatBits g_minusInfinity;	// 0x006948f8

// name: inferred - a joint is in the lists of both bodies, each link holds the body on the other side
struct JointLink
{
	Joint *m_joint;		// +0x0
	RigidBody *m_body;	// +0x4
	JointLink *m_unk8;	// +0x8, the link before it in the list of the body, see 0x4ac3b0
	JointLink *m_unkC;	// +0xC
};

// name: inferred - forces of a joint, cleared in 0x417200, 0x4d4d30 and 0x4d5290 after the joint is connected
struct JointLimits
{
	void Clear()
	{
		m_flags = 0;
		m_unk4 = 0.0f;
		m_unk8 = 0.0f;
		m_unkC = 0.0f;
		m_unk10 = 0.0f;
	}

	unsigned int m_flags;	// +0x00
	float m_unk4;			// +0x04
	float m_unk8;			// +0x08
	float m_unkC;			// +0x0C
	float m_unk10;			// +0x10
};

// name: inferred - what a joint adds to the system of equations of the solver, 0x4acec0 and 0x4b5090 fill it
struct JointSize
{
	int m_numRows;		// +0x0
	int m_unk4;			// +0x4, 5 for a hinge, which has five rows without a limit
};

// name: sdk - ODE 0.5 "dxJoint::Info2", the rows a joint adds to the system of equations. Every row has eight floats here, so there is no rowskip
struct JointRows
{
	enum { ROW_SIZE = 8 };

	float m_fps;	// +0x00, one divided by the time step
	float m_erp;	// +0x04, 0x4ad150 stores 0.35 for the anchors and 0.2 for the axis
	float *m_J1l;	// +0x08
	float *m_J1a;	// +0x0C
	float *m_J2l;	// +0x10
	float *m_J2a;	// +0x14
	float *m_c;		// +0x18
	float *m_cfm;	// +0x1C
	float *m_lo;	// +0x20
	float *m_hi;	// +0x24
	int *m_findex;	// +0x28, 0x4b6250 passes it on to the solver, -1 for a row whose limits do not depend on another one
};

// VTABLE: FLATOUT 0x0065dc70
// name: inferred - connection of two bodies, the first two functions are pure
class Joint
{
public:
	~Joint() {}
	virtual void GetSize(JointSize *size) = 0;
	virtual void GetRows(JointRows *rows) = 0;
	virtual void Unk8();

	// name: inferred - inlined in 0x417200, 0x4d4d30 and 0x4d5290, which call the third function through the vtable
	void Init() { Unk8(); }
	void SetBallRows(JointRows *rows, const Vector4 *anchors) const;	// 0x004ac650
	void SetAnchors(const Vector3 &position, Vector4 *anchors) const;	// 0x004ac8d0
	void SetAxes(const Vector3 &axis, Vector3 *first, Vector3 *second) const;	// 0x004aca50

	int m_type;				// +0x04, 0x4acbe0 stores 2, 0x503d20 stores 3
	unsigned int m_flags;	// +0x08
	int m_unkC;				// +0x0C
	JointLink m_links[2];	// +0x10
	JointLimits *m_limits;	// +0x30
};

// name: inferred - limits and drive of one axis, 0x4b4ca0 sets its defaults
struct JointMotor
{
	void Init();
	int TestLimits(float angle);
	int AddRow(Joint *joint, JointRows *rows, int row, const Vector4 &axis);

	float m_low;			// +0x00
	float m_high;			// +0x04
	float m_unk8;			// +0x08
	float m_unkC;			// +0x0C
	float m_unk10;			// +0x10
	float m_unk14;			// +0x14
	float m_unk18;			// +0x18
	float m_unk1C;			// +0x1C
	float m_unk20;			// +0x20
	float m_unk24;			// +0x24
	int m_limit;			// +0x28, 1 at the low end, 2 at the high end
	float m_limitError;		// +0x2C
};

float GetHingeAngle(const Quaternion &q, const Vector3 &axis);	// 0x004ac860
void GetPlaneSpace(const Vector4 &normal, Vector4 &p, Vector4 &q);	// 0x004ac4d0

// VTABLE: FLATOUT 0x0065dc7c
// name: inferred - joint with an angle between two limits
class HingeJoint : public Joint
{
public:
	~HingeJoint() {}	// evidence: 0x4d4de0 stores the table of Joint before it works out the address of the body, so this destructor is written out
	virtual void GetSize(JointSize *size);	// 0x004acec0
	virtual void GetRows(JointRows *rows);	// 0x004ad150
	virtual void Unk8();
	void SetAnchor(const Vector3 &position);	// 0x004acc00
	void SetAxis(const Vector3 &axis);	// 0x004acc10
	void SetStartRotation();

	int m_unk34[3];			// +0x34
	Vector4 m_anchors[2];	// +0x40, one for each body
	Vector4 m_axis;			// +0x60, in the first body
	Vector4 m_secondAxis;	// +0x70, in the second body, or in the world without one
	Quaternion m_startRotation;	// +0x80, between the two bodies
	JointMotor m_motor;		// +0x90
	float m_unkC0;			// +0xC0, the angle, see 0x4acec0
	int m_unkC4[3];			// +0xC4
};

// VTABLE: FLATOUT 0x00664bdc
// name: inferred - joint with two limited axes, 0x503d20 sets the defaults of both
class UniversalJoint : public Joint
{
public:
	virtual void GetSize(JointSize *size);	// 0x00503f60
	virtual void GetRows(JointRows *rows);	// 0x005040e0
	virtual void Unk8();	// 0x00503d20
	// name: inferred - the point both bodies share, 0x4d5480 calls the copy of HingeJoint 0x4acc00, the linker folded the two
	void SetAnchor(const Vector3 &position) { SetAnchors(position, m_anchors); }
	void SetFirstAxis(const Vector3 &axis);		// 0x00503d50
	void SetSecondAxis(const Vector3 &axis);	// 0x00503d60
	void SetStartRotations();	// 0x00503d70
	void GetAxes(Vector3 &first, Vector3 &second) const;	// 0x005042e0
	void GetCrossRotations(const Vector3 &first, const Vector3 &second, Quaternion &q1, Quaternion &q2) const;	// 0x005043e0
	void GetAngles(float *first, float *second) const;	// 0x005045b0

	int m_unk34[3];			// +0x34
	Vector4 m_anchors[2];	// +0x40, one for each body
	Vector3 m_firstAxis;	// +0x60, in the first body
	Vector3 m_secondAxis;	// +0x6C, in the second body, or in the world without one
	Quaternion m_firstStartRotation;	// +0x78, between the first body and the cross
	Quaternion m_secondStartRotation;	// +0x88, between the second body and the cross
	JointMotor m_motors[2];	// +0x98
	int m_unkF8[2];			// +0xF8
};

#endif
