// The joint with three limited axes that holds the bodies of a ragdoll together.
// File name: inferred (0x5037c0, 0x503bd0 and 0x503450 are the functions of its table; its own header because only the ragdoll uses it).
#ifndef BALLJOINT_H
#define BALLJOINT_H

#include "Joint.h"

// VTABLE: FLATOUT 0x006645d8
// name: inferred - joint of a ragdoll with three limited axes, 0x170 bytes allocated in 0x4bf450
class BallJoint : public Joint
{
public:
	virtual void GetSize(JointSize *size);	// 0x005037c0
	virtual void GetRows(JointRows *rows);	// 0x00503bd0
	virtual void Unk8();	// 0x00503450

	void SetAnchor(const Vector3 &position);	// 0x00503480
	void SetFirstAxis(const Vector3 &axis);		// 0x005034a0
	void SetSecondAxis(const Vector3 &axis);	// 0x00503540
	void SetStartAxes();	// 0x005035e0

	JointMotor m_motors[3];	// +0x34
	int m_unkC4[3];			// +0xC4
	Vector4 m_anchors[2];	// +0xD0, 0x4ac8d0 fills one for each body
	Vector4 m_unkF0[3];		// +0xF0, axes in the bodies, see 0x5035e0
	Vector4 m_axes[3];		// +0x120, in the world, 0x5037c0 fills them, the motors turn around them in 0x503bd0
	Vector4 m_unk150[2];	// +0x150
};

// name: inferred - vector at right angles to both, the first three of four floats
inline void SetCross(Vector4 &result, const Vector4 &a, const Vector4 &b)
{
	result.x = a.y * b.z - a.z * b.y;
	result.y = a.z * b.x - a.x * b.z;
	result.z = a.x * b.y - a.y * b.x;
}

// name: inferred - the first three of four floats
inline float Dot(const Vector4 &a, const Vector4 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

#endif
