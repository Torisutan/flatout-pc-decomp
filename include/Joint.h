// Connections of simulated bodies.
// File name: inferred (0x4acbb0, 0x4acbe0 and 0x503d20 set up the joints).
#ifndef JOINT_H
#define JOINT_H

class RigidBody;

// name: inferred - a joint is in the lists of both bodies, each link holds the body on the other side
struct JointLink
{
	int m_unk0;			// +0x0
	RigidBody *m_body;	// +0x4
	int m_unk8[2];		// +0x8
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

// VTABLE: FLATOUT 0x0065dc70
// name: inferred - connection of two bodies, the first two functions are pure
class Joint
{
public:
	~Joint() {}
	virtual void Unk0() = 0;
	virtual void Unk4() = 0;
	virtual void Unk8();	// 0x004acbb0

	// name: inferred - inlined in 0x417200, 0x4d4d30 and 0x4d5290, which call the third function through the vtable
	void Init() { Unk8(); }

	int m_type;				// +0x04, 0x4acbe0 stores 2, 0x503d20 stores 3
	unsigned int m_flags;	// +0x08
	int m_unkC;				// +0x0C
	JointLink m_links[2];	// +0x10
	JointLimits *m_limits;	// +0x30
	int m_unk34[3];			// +0x34
};

// VTABLE: FLATOUT 0x0065dc7c
// name: inferred - joint with an angle between two limits
class HingeJoint : public Joint
{
public:
	virtual void Unk0();	// 0x004acec0
	virtual void Unk4();	// 0x004ad150
	virtual void Unk8();	// 0x004acbe0

	int m_unk40[20];		// +0x40
	float m_lowAngle;		// +0x90
	float m_highAngle;		// +0x94
	float m_unk98;			// +0x98
	float m_unk9C;			// +0x9C
	float m_unkA0;			// +0xA0
	float m_unkA4;			// +0xA4
	int m_unkA8[2];			// +0xA8
	float m_unkB0;			// +0xB0
	float m_unkB4;			// +0xB4
	int m_unkB8[2];			// +0xB8
	float m_unkC0;			// +0xC0
	int m_unkC4[3];			// +0xC4
};

// name: inferred - limits and drive of one axis, 0x4b4ca0 sets its defaults
struct JointMotor
{
	int m_unk0[12];			// +0x00
};

// VTABLE: FLATOUT 0x00664bdc
// name: inferred - joint with two limited axes, 0x503d20 sets the defaults of both
class UniversalJoint : public Joint
{
public:
	virtual void Unk0();	// 0x00503f60
	virtual void Unk4();	// 0x005040e0
	virtual void Unk8();	// 0x00503d20

	int m_unk40[22];		// +0x40
	JointMotor m_motors[2];	// +0x98
	int m_unkF8[2];			// +0xF8
};

#endif
