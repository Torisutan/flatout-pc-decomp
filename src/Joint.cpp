// File name: inferred, see Joint.h.
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
#include "BallJoint.h"
#include "DynamicObject.h"
#include "FloatToInt.h"
#include "VectorTools.h"

FloatBits g_infinity = { 0x7F800000 };
FloatBits g_minusInfinity = { 0xFF800000 };

// FUNCTION: FLATOUT 0x004ac650
// name: sdk - ODE 0.5 "setBall", the first three rows of a joint keep both anchors at the same place
// The original has inline assembly for both rotations, so this function stays OPEN.
// origin: ODE 0.5 ode/src/joint.cpp setBall, changed: a member (clears the stack itself), rows of 8 floats, both anchors come as one array
void Joint::SetBallRows(JointRows *rows, const Vector4 *anchors) const
{
	Vector4 a1;
	Vector4 a2;
	Rotate(a1, anchors[0], m_links[0].m_body->m_matrix);
	rows->m_J1l[0] = 1.0f;
	rows->m_J1l[JointRows::ROW_SIZE + 1] = 1.0f;
	rows->m_J1l[2 * JointRows::ROW_SIZE + 2] = 1.0f;
	rows->m_J1a[1] = a1.z;
	rows->m_J1a[2] = -a1.y;
	rows->m_J1a[JointRows::ROW_SIZE + 0] = -a1.z;
	rows->m_J1a[JointRows::ROW_SIZE + 2] = a1.x;
	rows->m_J1a[2 * JointRows::ROW_SIZE + 0] = a1.y;
	rows->m_J1a[2 * JointRows::ROW_SIZE + 1] = -a1.x;

	float k = rows->m_fps * rows->m_erp;
	if (m_links[1].m_body)
	{
		Rotate(a2, anchors[1], m_links[1].m_body->m_matrix);
		rows->m_J2l[0] = -1.0f;
		rows->m_J2l[JointRows::ROW_SIZE + 1] = -1.0f;
		rows->m_J2l[2 * JointRows::ROW_SIZE + 2] = -1.0f;
		rows->m_J2a[1] = -a2.z;
		rows->m_J2a[2] = a2.y;
		rows->m_J2a[JointRows::ROW_SIZE + 0] = a2.z;
		rows->m_J2a[JointRows::ROW_SIZE + 2] = -a2.x;
		rows->m_J2a[2 * JointRows::ROW_SIZE + 0] = -a2.y;
		rows->m_J2a[2 * JointRows::ROW_SIZE + 1] = a2.x;
		rows->m_c[0] = k * (a2.x + m_links[1].m_body->m_matrix.m[3][0] - a1.x - m_links[0].m_body->m_matrix.m[3][0]);
		rows->m_c[1] = k * (a2.y + m_links[1].m_body->m_matrix.m[3][1] - a1.y - m_links[0].m_body->m_matrix.m[3][1]);
		rows->m_c[2] = k * (a2.z + m_links[1].m_body->m_matrix.m[3][2] - a1.z - m_links[0].m_body->m_matrix.m[3][2]);
	}
	else
	{
		rows->m_c[0] = k * (anchors[1].x - a1.x - m_links[0].m_body->m_matrix.m[3][0]);
		rows->m_c[1] = k * (anchors[1].y - a1.y - m_links[0].m_body->m_matrix.m[3][1]);
		rows->m_c[2] = k * (anchors[1].z - a1.z - m_links[0].m_body->m_matrix.m[3][2]);
	}
}

// FUNCTION: FLATOUT 0x004ac860
// name: sdk - ODE 0.5 "getHingeAngleFromRelativeQuat", angle of a rotation around the axis, between -pi and pi
// origin: ODE 0.5 ode/src/joint.cpp getHingeAngleFromRelativeQuat, changed: the scalar part is the last float, constants are floats
float GetHingeAngle(const Quaternion &q, const Vector3 &axis)
{
	float cost2 = q.w;
	float sint2 = sqrtf(q.x * q.x + q.y * q.y + q.z * q.z);
	if (q.x * axis.x + q.y * axis.y + q.z * axis.z < 0.0f)
		cost2 = -cost2;
	float theta = 2.0f * atan2f(sint2, cost2);
	if (theta > 3.14159265f)
		theta -= 6.28318531f;
	theta = -theta;
	return theta;
}

// FUNCTION: FLATOUT 0x004ac4d0
// name: sdk - ODE 0.5 "dPlaneSpace", two unit vectors that span the plane of a normal, see also 0x502830
// origin: ODE 0.5 ode/src/odemath.cpp dPlaneSpace, changed: approximation of the inverse root, results are built in locals and copied with four floats
void GetPlaneSpace(const Vector4 &normal, Vector4 &p, Vector4 &q)
{
	Vector4 a;
	Vector4 b;
	if (fabsf(normal.z) > 0.70710678f)
	{
		float square = normal.y * normal.y + normal.z * normal.z;
		float k = FastInverseSqrt(square);
		a.x = 0.0f;
		a.y = -normal.z * k;
		a.z = normal.y * k;
		b.x = square * k;
		b.y = -normal.x * a.z;
		b.z = normal.x * a.y;
	}
	else
	{
		float square = normal.x * normal.x + normal.y * normal.y;
		float k = FastInverseSqrt(square);
		a.z = 0.0f;
		a.x = -normal.y * k;
		a.y = normal.x * k;
		b.x = -normal.z * a.y;
		b.y = normal.z * a.x;
		b.z = square * k;
	}
	p = a;
	q = b;
}

// FUNCTION: FLATOUT 0x004ac8d0
// name: sdk - ODE 0.5 "setAnchors"
// origin: ODE 0.5 joint.cpp setAnchors, changed: a member (clears the stack itself), the position is a vector, both anchors are in one array, no last parts without a second body
// Stays open: the exe multiplies with the matrix in inline assembly.
void Joint::SetAnchors(const Vector3 &position, Vector4 *anchors) const
{
	const RigidBody *body = m_links[0].m_body;
	if (!body)
		return;
	Vector4 point;
	point.x = position.x;
	point.y = position.y;
	point.z = position.z;
	Vector4 offset;
	offset.x = point.x - body->m_matrix.m[3][0];
	offset.y = point.y - body->m_matrix.m[3][1];
	offset.z = point.z - body->m_matrix.m[3][2];
	RotateInverse(anchors[0], body->m_matrix, offset);
	body = m_links[1].m_body;
	if (body)
	{
		offset.x = point.x - body->m_matrix.m[3][0];
		offset.y = point.y - body->m_matrix.m[3][1];
		offset.z = point.z - body->m_matrix.m[3][2];
		offset.w = -body->m_matrix.m[3][3];
		RotateInverse(anchors[1], body->m_matrix, offset);
	}
	else
	{
		anchors[1].x = point.x;
		anchors[1].y = point.y;
		anchors[1].z = point.z;
		anchors[1].w = 0.0f;
	}
}

// FUNCTION: FLATOUT 0x004aca50
// name: sdk - ODE 0.5 "setAxes", turns an axis of the world into the bodies, either result may be missing
// origin: ODE 0.5 ode/src/joint.cpp setAxes, changed: the axis is a vector, no last parts
// Stays open: the exe multiplies with the matrix in inline assembly.
void Joint::SetAxes(const Vector3 &axis, Vector3 *first, Vector3 *second) const
{
	if (!m_links[0].m_body)
		return;
	Vector3 q = axis;
	Normalize(q);
	if (first)
	{
		const Matrix &matrix = m_links[0].m_body->m_matrix;
		first->x = q.x * matrix.m[0][0] + q.y * matrix.m[0][1] + q.z * matrix.m[0][2];
		first->y = q.x * matrix.m[1][0] + q.y * matrix.m[1][1] + q.z * matrix.m[1][2];
		first->z = q.x * matrix.m[2][0] + q.y * matrix.m[2][1] + q.z * matrix.m[2][2];
	}
	if (second)
	{
		if (m_links[1].m_body)
		{
			const Matrix &matrix = m_links[1].m_body->m_matrix;
			second->x = q.x * matrix.m[0][0] + q.y * matrix.m[0][1] + q.z * matrix.m[0][2];
			second->y = q.x * matrix.m[1][0] + q.y * matrix.m[1][1] + q.z * matrix.m[1][2];
			second->z = q.x * matrix.m[2][0] + q.y * matrix.m[2][1] + q.z * matrix.m[2][2];
		}
		else
			*second = axis;
	}
}

// FUNCTION: FLATOUT 0x004acbb0
// name: inferred - third function, no bodies yet
void Joint::Unk8()
{
	m_flags = 4;
	m_type = 0;
	m_unkC = 0;
	m_limits = NULL;
	m_links[0].m_joint = this;
	m_links[0].m_body = NULL;
	m_links[0].m_unk8 = NULL;
	m_links[0].m_unkC = NULL;
	m_links[1].m_joint = this;
	m_links[1].m_body = NULL;
	m_links[1].m_unk8 = NULL;
	m_links[1].m_unkC = NULL;
}

// FUNCTION: FLATOUT 0x004acbe0
// name: inferred - third function
void HingeJoint::Unk8()
{
	Joint::Unk8();
	m_motor.Init();
	m_type = 2;
}

// FUNCTION: FLATOUT 0x004acc00
// name: inferred - the point both bodies share, in the world
void HingeJoint::SetAnchor(const Vector3 &position)
{
	SetAnchors(position, m_anchors);
}

// FUNCTION: FLATOUT 0x004acc10
// name: sdk - ODE 0.5 "setAxes", the axis of the hinge in both bodies. The original has inline assembly for the products, so this stays OPEN
// origin: ODE 0.5 ode/src/joint.cpp setAxes, changed: a member of the hinge, the axis is a vector, no test for the first body
void HingeJoint::SetAxis(const Vector3 &axis)
{
	Vector4 q(axis.x, axis.y, axis.z, 0.0f);
	float scale = 1.0f / sqrtf(q.x * q.x + q.y * q.y + q.z * q.z);
	q.x *= scale;
	q.y *= scale;
	q.z *= scale;
	RotateInverse(m_axis, m_links[0].m_body->m_matrix, q);
	if (m_links[1].m_body)
		RotateInverse(m_secondAxis, m_links[1].m_body->m_matrix, q);
	else
		m_secondAxis = q;
}

// FUNCTION: FLATOUT 0x004acd80
// name: inferred - keeps the rotation of the second body relative to the first one, 0x4acec0 measures the angle from it
void HingeJoint::SetStartRotation()
{
	RigidBody *body = m_links[0].m_body;
	if (!body)
		return;
	const Quaternion &a = body->m_rotation;
	if (m_links[1].m_body)
	{
		RigidBody *other = m_links[1].m_body;
		m_startRotation.x = a.w * other->m_rotation.x - a.x * other->m_rotation.w - other->m_rotation.z * a.y + other->m_rotation.y * a.z;
		m_startRotation.y = a.w * other->m_rotation.y - a.y * other->m_rotation.w - a.z * other->m_rotation.x + a.x * other->m_rotation.z;
		m_startRotation.z = a.w * other->m_rotation.z - a.z * other->m_rotation.w - a.x * other->m_rotation.y + a.y * other->m_rotation.x;
		m_startRotation.w = other->m_rotation.z * a.z + other->m_rotation.y * a.y + a.x * other->m_rotation.x + a.w * other->m_rotation.w;
	}
	else
	{
		m_startRotation.x = -a.x;
		m_startRotation.y = -a.y;
		m_startRotation.z = -a.z;
		m_startRotation.w = a.w;
	}
}

// FUNCTION: FLATOUT 0x004acec0
// name: inferred - first function, five rows and one more for the drive or for an end of the range
// origin: ODE 0.5 ode/src/joint.cpp hingeGetInfo1 with getHingeAngle, changed: the angle is always measured and kept
void HingeJoint::GetSize(JointSize *size)
{
	int numRows = 5;
	if (m_motor.m_unkC > 0.0f)
		numRows = 6;
	Quaternion q;
	const Quaternion &a = m_links[0].m_body->m_rotation;
	const Quaternion &start = m_startRotation;
	RigidBody *body = m_links[1].m_body;
	if (body)
	{
		Quaternion qq;
		qq.x = a.w * body->m_rotation.x - a.x * body->m_rotation.w - a.y * body->m_rotation.z + a.z * body->m_rotation.y;
		qq.y = a.w * body->m_rotation.y - a.y * body->m_rotation.w - a.z * body->m_rotation.x + a.x * body->m_rotation.z;
		qq.z = a.w * body->m_rotation.z - a.z * body->m_rotation.w - a.x * body->m_rotation.y + a.y * body->m_rotation.x;
		qq.w = a.w * body->m_rotation.w + a.x * body->m_rotation.x + a.y * body->m_rotation.y + a.z * body->m_rotation.z;
		q.x = -qq.w * start.x + qq.x * start.w - qq.y * start.z + qq.z * start.y;
		q.y = -qq.w * start.y + qq.y * start.w - qq.z * start.x + qq.x * start.z;
		q.z = -qq.w * start.z + qq.z * start.w - qq.x * start.y + qq.y * start.x;
		q.w = qq.w * start.w + qq.x * start.x + qq.y * start.y + qq.z * start.z;
	}
	else
	{
		q.x = -a.w * start.x - a.x * start.w + a.y * start.z - a.z * start.y;
		q.y = -a.w * start.y - a.y * start.w + a.z * start.x - a.x * start.z;
		q.z = -a.w * start.z - a.z * start.w + a.x * start.y - a.y * start.x;
		q.w = a.w * start.w - a.x * start.x - a.y * start.y - a.z * start.z;
	}
	float angle = GetHingeAngle(q, *(const Vector3 *)&m_axis);
	m_unkC0 = angle;
	if (m_motor.TestLimits(angle))
		numRows = 6;
	size->m_numRows = numRows;
	size->m_unk4 = 5;
}

// FUNCTION: FLATOUT 0x004ad150
// name: sdk - ODE 0.5 "hingeGetInfo2", second function, five rows and one more for the drive or for an end of the range.
// The original has inline assembly for both rotations, so this function stays OPEN.
// origin: ODE 0.5 ode/src/joint.cpp hingeGetInfo2, changed: rows of 8 floats, an erp of its own for the anchors and for the axis
void HingeJoint::GetRows(JointRows *rows)
{
	rows->m_erp = 0.35f;
	SetBallRows(rows, m_anchors);

	Vector4 axis;
	Vector4 p;
	Vector4 q;
	Rotate(axis, m_axis, m_links[0].m_body->m_matrix);
	GetPlaneSpace(axis, p, q);
	float *J1a = rows->m_J1a;
	J1a[3 * JointRows::ROW_SIZE + 0] = p.x;
	J1a[3 * JointRows::ROW_SIZE + 1] = p.y;
	J1a[3 * JointRows::ROW_SIZE + 2] = p.z;
	J1a[4 * JointRows::ROW_SIZE + 0] = q.x;
	J1a[4 * JointRows::ROW_SIZE + 1] = q.y;
	J1a[4 * JointRows::ROW_SIZE + 2] = q.z;

	Vector4 secondAxis;
	RigidBody *body = m_links[1].m_body;
	if (body)
	{
		float *J2a = rows->m_J2a;
		J2a[3 * JointRows::ROW_SIZE + 0] = -p.x;
		J2a[3 * JointRows::ROW_SIZE + 1] = -p.y;
		J2a[3 * JointRows::ROW_SIZE + 2] = -p.z;
		J2a[4 * JointRows::ROW_SIZE + 0] = -q.x;
		J2a[4 * JointRows::ROW_SIZE + 1] = -q.y;
		J2a[4 * JointRows::ROW_SIZE + 2] = -q.z;
		Rotate(secondAxis, m_secondAxis, body->m_matrix);
	}
	else
		secondAxis = m_secondAxis;

	Vector3 b;
	b.x = axis.y * secondAxis.z - axis.z * secondAxis.y;
	b.y = axis.z * secondAxis.x - axis.x * secondAxis.z;
	b.z = axis.x * secondAxis.y - axis.y * secondAxis.x;
	rows->m_erp = 0.2f;
	float k = rows->m_fps * rows->m_erp;
	rows->m_c[3] = k * (b.x * p.x + b.y * p.y + b.z * p.z);
	rows->m_c[4] = k * (b.x * q.x + b.y * q.y + b.z * q.z);
	m_motor.AddRow(this, rows, 5, axis);
}

// FUNCTION: FLATOUT 0x004b4ca0
// name: inferred - no limits and no drive
void JointMotor::Init()
{
	m_low = g_minusInfinity.m_value;
	m_high = g_infinity.m_value;
	m_unk8 = 0.0f;
	m_unkC = 0.0f;
	m_unk10 = 0.0f;
	m_unk14 = 0.0f;
	m_unk18 = 1e-5f;
	m_unk1C = 1e-5f;
	m_unk20 = 0.1f;
	m_unk24 = 1.0f;
	m_limit = 0;
	m_limitError = 0.0f;
}

// FUNCTION: FLATOUT 0x004b4ce0
// name: inferred - tells whether the angle is at an end and keeps how far it is beyond
int JointMotor::TestLimits(float angle)
{
	int atLimit = 0;
	int limit;
	if (angle <= m_low)
	{
		limit = 1;
		m_limitError = angle - m_low;
		atLimit = 1;
	}
	else if (angle >= m_high)
	{
		limit = 2;
		m_limitError = angle - m_high;
		atLimit = 1;
	}
	else
		limit = 0;
	m_limit = limit;
	return atLimit;
}

// FUNCTION: FLATOUT 0x004b4d40
// name: sdk - ODE 0.5 "dxJointLimitMotor::addLimot", adds the row for the drive or for an end of the range, returns the number of rows
// origin: ODE 0.5 ode/src/joint.cpp addLimot, changed: only turning joints, rows of 8 floats, the bounce is different for both ends
int JointMotor::AddRow(Joint *joint, JointRows *rows, int row, const Vector4 &direction)
{
	Vector3 axis(direction.x, direction.y, direction.z);
	int powered = m_unkC > 0.0f;
	int limited = m_limit != 0;
	int index = row * JointRows::ROW_SIZE;
	if (!powered && !limited)
		return 0;

	float *J1 = rows->m_J1a;
	float *J2 = rows->m_J2a;
	J1[index + 0] = axis.x;
	J1[index + 1] = axis.y;
	J1[index + 2] = axis.z;
	if (joint->m_links[1].m_body)
	{
		J2[index + 0] = -axis.x;
		J2[index + 1] = -axis.y;
		J2[index + 2] = -axis.z;
	}

	// at both ends at once the drive has no effect
	if (limited && m_low == m_high)
		powered = 0;

	if (powered)
	{
		rows->m_cfm[row] = m_unk18;
		if (!limited)
		{
			rows->m_c[row] = m_unk8;
			rows->m_lo[row] = -m_unkC;
			rows->m_hi[row] = m_unkC;
		}
		else
		{
			float force = m_unkC;
			if (m_unk8 > 0.0f)
				force = -force;
			// away from the end only with a part of the force
			if ((m_limit == 1 && m_unk8 > 0.0f) || (m_limit == 2 && m_unk8 < 0.0f))
				force *= m_unk24;
			joint->m_links[0].m_body->AddTorque(axis * -force);
			if (joint->m_links[1].m_body)
				joint->m_links[1].m_body->AddTorque(axis * force);
		}
	}

	if (limited)
	{
		float k = rows->m_fps * m_unk20;
		rows->m_c[row] = -k * m_limitError;
		rows->m_cfm[row] = m_unk1C;
		if (m_low == m_high)
		{
			rows->m_lo[row] = g_minusInfinity.m_value;
			rows->m_hi[row] = g_infinity.m_value;
		}
		else
		{
			if (m_limit == 1)
			{
				rows->m_lo[row] = 0.0f;
				rows->m_hi[row] = g_infinity.m_value;
			}
			else
			{
				rows->m_lo[row] = g_minusInfinity.m_value;
				rows->m_hi[row] = 0.0f;
			}

			if (m_unk10 > 0.0f)
			{
				float speed = joint->m_links[0].m_body->m_unk120.Dot(axis);
				if (joint->m_links[1].m_body)
					speed -= joint->m_links[1].m_body->m_unk120.Dot(axis);
				if (m_limit == 1)
				{
					if (speed < 0.0f)
					{
						float c = -m_unk10 * speed;
						float old = rows->m_c[row];
						rows->m_c[row] = c > old ? c : old;
					}
				}
				else
				{
					if (speed > 0.0f)
					{
						float c = -m_unk14 * speed;
						float old = rows->m_c[row];
						rows->m_c[row] = c < old ? c : old;
					}
				}
			}
		}
	}
	return 1;
}

// FUNCTION: FLATOUT 0x004b5090
// name: inferred - one row against the contact and two for friction
void ContactJoint::GetSize(JointSize *size)
{
	int numRows = 3;
	if (!(m_flags & 1))
		numRows = 1;
	size->m_unk4 = 0;
	size->m_numRows = numRows;
}

// FUNCTION: FLATOUT 0x004b50b0
// name: sdk - ODE 0.5 "contactGetInfo2", one row against the contact and two for friction. The original has inline assembly for the cross products, stays OPEN
// origin: ODE 0.5 ode/src/joint.cpp contactGetInfo2, changed: rows of 8 floats, the normal is never turned round, the depth ends at 0.5, fixed values for cfm
// and the lowest speed that bounces, one friction for both directions, whose limits always count from the first row
void ContactJoint::GetRows(JointRows *rows)
{
	const Vector3 &normal = m_contact->m_normal;
	const RigidBody *body = m_links[0].m_body;
	Vector3 c1;
	c1.x = m_contact->m_point.x - body->m_matrix.m[3][0];
	c1.y = m_contact->m_point.y - body->m_matrix.m[3][1];
	c1.z = m_contact->m_point.z - body->m_matrix.m[3][2];
	rows->m_J1l[0] = normal.x;
	rows->m_J1l[1] = normal.y;
	rows->m_J1l[2] = normal.z;
	SetCross(*(Vector3 *)rows->m_J1a, c1, normal);
	Vector3 c2;
	body = m_links[1].m_body;
	if (body)
	{
		c2.x = m_contact->m_point.x - body->m_matrix.m[3][0];
		c2.y = m_contact->m_point.y - body->m_matrix.m[3][1];
		c2.z = m_contact->m_point.z - body->m_matrix.m[3][2];
		rows->m_J2l[0] = -normal.x;
		rows->m_J2l[1] = -normal.y;
		rows->m_J2l[2] = -normal.z;
		SetCross(*(Vector3 *)rows->m_J2a, c2, *(const Vector3 *)rows->m_J2l);
	}

	float k = rows->m_fps * rows->m_erp;
	float depth = m_contact->m_depth;
	if (depth < 0.0f)
		depth = 0.0f;
	else if (depth > 0.5f)
		depth = 0.5f;
	rows->m_c[0] = k * depth;
	if (m_flags & 8)
		rows->m_cfm[0] = 0.00001f;
	if (m_flags & 2)
	{
		body = m_links[0].m_body;
		float outgoing = body->m_speed.Dot(*(const Vector3 *)rows->m_J1l) + body->m_unk120.Dot(*(const Vector3 *)rows->m_J1a);
		body = m_links[1].m_body;
		if (body)
			outgoing += body->m_speed.Dot(*(const Vector3 *)rows->m_J2l) + body->m_unk120.Dot(*(const Vector3 *)rows->m_J2a);
		if (outgoing < -0.05f)
		{
			float speed = -(m_restitution * outgoing);
			if (speed > rows->m_c[0])
				rows->m_c[0] = speed;
		}
	}
	rows->m_lo[0] = 0.0f;
	rows->m_hi[0] = g_infinity.m_value;

	if (m_flags & 1)
	{
		Vector3 t1;
		Vector3 t2;
		GetPlaneSpace(normal, t1, t2);
		rows->m_J1l[JointRows::ROW_SIZE + 0] = t1.x;
		rows->m_J1l[JointRows::ROW_SIZE + 1] = t1.y;
		rows->m_J1l[JointRows::ROW_SIZE + 2] = t1.z;
		SetCross(*(Vector3 *)&rows->m_J1a[JointRows::ROW_SIZE], c1, t1);
		rows->m_J1l[2 * JointRows::ROW_SIZE + 0] = t2.x;
		rows->m_J1l[2 * JointRows::ROW_SIZE + 1] = t2.y;
		rows->m_J1l[2 * JointRows::ROW_SIZE + 2] = t2.z;
		SetCross(*(Vector3 *)&rows->m_J1a[2 * JointRows::ROW_SIZE], c1, t2);
		if (m_links[1].m_body)
		{
			rows->m_J2l[JointRows::ROW_SIZE + 0] = -t1.x;
			rows->m_J2l[JointRows::ROW_SIZE + 1] = -t1.y;
			rows->m_J2l[JointRows::ROW_SIZE + 2] = -t1.z;
			SetCross(*(Vector3 *)&rows->m_J2a[JointRows::ROW_SIZE], c2, *(const Vector3 *)&rows->m_J2l[JointRows::ROW_SIZE]);
			rows->m_J2l[2 * JointRows::ROW_SIZE + 0] = -t2.x;
			rows->m_J2l[2 * JointRows::ROW_SIZE + 1] = -t2.y;
			rows->m_J2l[2 * JointRows::ROW_SIZE + 2] = -t2.z;
			SetCross(*(Vector3 *)&rows->m_J2a[2 * JointRows::ROW_SIZE], c2, *(const Vector3 *)&rows->m_J2l[2 * JointRows::ROW_SIZE]);
		}
		rows->m_lo[1] = -m_friction;
		rows->m_lo[2] = -m_friction;
		rows->m_hi[1] = m_friction;
		rows->m_hi[2] = m_friction;
		rows->m_findex[1] = 0;
		rows->m_findex[2] = 0;
	}
}

// FUNCTION: FLATOUT 0x00503450
// name: inferred - third function
void BallJoint::Unk8()
{
	Joint::Unk8();
	m_motors[0].Init();
	m_motors[1].Init();
	m_motors[2].Init();
	m_type = 4;
}

// FUNCTION: FLATOUT 0x00503480
// name: inferred - the point both bodies share, in the world
void BallJoint::SetAnchor(const Vector3 &position)
{
	SetAnchors(position, m_anchors);
}

// FUNCTION: FLATOUT 0x005034a0
// name: inferred - keeps an axis of the world in the space of the first body. The original has inline assembly here, written in C++, stays OPEN
// origin: ODE 0.5 ode/src/joint.cpp dJointSetAMotorAxis, changed: one function for each axis, always in the space of a body, no reversed joints
void BallJoint::SetFirstAxis(const Vector3 &axis)
{
	Vector4 direction(axis.x, axis.y, axis.z, 0.0f);
	RotateInverse(m_unkF0[0], m_links[0].m_body->m_matrix, direction);
}

// FUNCTION: FLATOUT 0x00503540
// name: inferred - the same for the last axis and the second body. The original has inline assembly here, written in C++, stays OPEN
// origin: ODE 0.5 ode/src/joint.cpp dJointSetAMotorAxis, changed: as above
void BallJoint::SetSecondAxis(const Vector3 &axis)
{
	Vector4 direction(axis.x, axis.y, axis.z, 0.0f);
	RotateInverse(m_unkF0[2], m_links[1].m_body->m_matrix, direction);
}

// FUNCTION: FLATOUT 0x005035e0
// name: sdk - ODE 0.5 "amotorSetEulerReferenceVectors", each outer axis in the space of the other body
// The original has inline assembly here, written in C++, stays OPEN
// origin: ODE 0.5 ode/src/joint.cpp amotorSetEulerReferenceVectors, changed: always two bodies
void BallJoint::SetStartAxes()
{
	Vector4 last;
	Rotate(last, m_unkF0[2], m_links[1].m_body->m_matrix);
	RotateInverse(m_unk150[0], m_links[0].m_body->m_matrix, last);
	Vector4 first;
	Rotate(first, m_unkF0[0], m_links[0].m_body->m_matrix);
	RotateInverse(m_unk150[1], m_links[1].m_body->m_matrix, first);
}

// FUNCTION: FLATOUT 0x00503d20
// name: inferred - third function
void UniversalJoint::Unk8()
{
	Joint::Unk8();
	m_motors[0].Init();
	m_motors[1].Init();
	m_type = 3;
}

// FUNCTION: FLATOUT 0x00503d50
// name: sdk - ODE 0.5 "dJointSetUniversalAxis1"
// origin: ODE 0.5 ode/src/joint.cpp dJointSetUniversalAxis1, changed: the axis is a vector, no reversed joints, 0x503d70 is called once for all by the caller
void UniversalJoint::SetFirstAxis(const Vector3 &axis)
{
	SetAxes(axis, &m_firstAxis, NULL);
}

// FUNCTION: FLATOUT 0x00503d60
// name: sdk - ODE 0.5 "dJointSetUniversalAxis2"
// origin: ODE 0.5 ode/src/joint.cpp dJointSetUniversalAxis2, changed: as above
void UniversalJoint::SetSecondAxis(const Vector3 &axis)
{
	SetAxes(axis, NULL, &m_secondAxis);
}

// FUNCTION: FLATOUT 0x00503d70
// name: sdk - ODE 0.5 "universalComputeInitialRelativeRotations"
// origin: ODE 0.5 ode/src/joint.cpp universalComputeInitialRelativeRotations, changed: both rotations of the cross come from one function
void UniversalJoint::SetStartRotations()
{
	if (m_links[0].m_body)
	{
		Vector3 first;
		Vector3 second;
		Quaternion cross1;
		Quaternion cross2;
		GetAxes(first, second);
		GetCrossRotations(first, second, cross1, cross2);
		const Quaternion &a = m_links[0].m_body->m_rotation;
		m_firstStartRotation.x = a.w * cross1.x - a.x * cross1.w - a.y * cross1.z + a.z * cross1.y;
		m_firstStartRotation.y = a.w * cross1.y - a.y * cross1.w - a.z * cross1.x + a.x * cross1.z;
		m_firstStartRotation.z = a.w * cross1.z - a.z * cross1.w - a.x * cross1.y + a.y * cross1.x;
		m_firstStartRotation.w = a.w * cross1.w + a.x * cross1.x + a.y * cross1.y + a.z * cross1.z;
		RigidBody *body = m_links[1].m_body;
		if (body)
		{
			m_secondStartRotation.x = body->m_rotation.w * cross2.x - body->m_rotation.x * cross2.w - body->m_rotation.y * cross2.z + body->m_rotation.z * cross2.y;
			m_secondStartRotation.y = body->m_rotation.w * cross2.y - body->m_rotation.y * cross2.w - body->m_rotation.z * cross2.x + body->m_rotation.x * cross2.z;
			m_secondStartRotation.z = body->m_rotation.w * cross2.z - body->m_rotation.z * cross2.w - body->m_rotation.x * cross2.y + body->m_rotation.y * cross2.x;
			m_secondStartRotation.w = body->m_rotation.w * cross2.w + body->m_rotation.x * cross2.x + body->m_rotation.y * cross2.y + body->m_rotation.z * cross2.z;
		}
		else
			m_secondStartRotation = cross2;
	}
}

// FUNCTION: FLATOUT 0x00503f60
// name: sdk - ODE 0.5 "universalGetInfo1", first function, four rows and one more for each axis with a drive or at an end of its range
// origin: ODE 0.5 ode/src/joint.cpp universalGetInfo1, changed: the end of the range has to be larger than its start, both angles come from one function
void UniversalJoint::GetSize(JointSize *size)
{
	int numRows = 4;
	int constraint1 = m_motors[0].m_unkC > 0.0f;
	int constraint2 = m_motors[1].m_unkC > 0.0f;
	int limiting1 = (m_motors[0].m_low >= -3.14159265f || m_motors[0].m_high <= 3.14159265f) && m_motors[0].m_low < m_motors[0].m_high;
	int limiting2 = (m_motors[1].m_low >= -3.14159265f || m_motors[1].m_high <= 3.14159265f) && m_motors[1].m_low < m_motors[1].m_high;
	if (limiting1 || limiting2)
	{
		float angle1;
		float angle2;
		GetAngles(&angle1, &angle2);
		if (limiting1 && m_motors[0].TestLimits(angle1))
			constraint1 = 1;
		if (limiting2 && m_motors[1].TestLimits(angle2))
			constraint2 = 1;
	}
	if (constraint1)
		numRows = 5;
	if (constraint2)
		numRows++;
	size->m_numRows = numRows;
	size->m_unk4 = 4;
}

// FUNCTION: FLATOUT 0x005040e0
// name: sdk - ODE 0.5 "universalGetInfo2", second function, three rows for the anchors, one that keeps the axes at right angles, two for the drives
// origin: ODE 0.5 ode/src/joint.cpp universalGetInfo2, changed: rows of 8 floats, an erp of its own for the anchors and for the axes
// Stays open: the exe has the cross product in inline assembly.
void UniversalJoint::GetRows(JointRows *rows)
{
	rows->m_erp = 0.35f;
	SetBallRows(rows, m_anchors);

	Vector3 first;
	Vector3 second;
	GetAxes(first, second);
	float k = first.Dot(second);
	Vector3 direction = second + first * -k;
	Vector3 p;
	SetCross(p, first, direction);
	Normalize(p);
	float *J1a = rows->m_J1a;
	J1a[3 * JointRows::ROW_SIZE + 0] = p.x;
	J1a[3 * JointRows::ROW_SIZE + 1] = p.y;
	J1a[3 * JointRows::ROW_SIZE + 2] = p.z;
	if (m_links[1].m_body)
	{
		float *J2a = rows->m_J2a;
		J2a[3 * JointRows::ROW_SIZE + 0] = -p.x;
		J2a[3 * JointRows::ROW_SIZE + 1] = -p.y;
		J2a[3 * JointRows::ROW_SIZE + 2] = -p.z;
	}
	rows->m_erp = 0.2f;
	rows->m_c[3] = rows->m_fps * rows->m_erp * -k;

	int row = 4;
	row += m_motors[0].AddRow(this, rows, row, Vector4(first.x, first.y, first.z, 0.0f));
	m_motors[1].AddRow(this, rows, row, Vector4(second.x, second.y, second.z, 0.0f));
}

// FUNCTION: FLATOUT 0x005042e0
// name: sdk - ODE 0.5 "getUniversalAxes", both axes in the world
// origin: ODE 0.5 ode/src/joint.cpp getUniversalAxes, changed: axes of three floats
// Stays open: the exe multiplies with the matrix in inline assembly.
void UniversalJoint::GetAxes(Vector3 &first, Vector3 &second) const
{
	Rotate(first, m_firstAxis, m_links[0].m_body->m_matrix);
	if (m_links[1].m_body)
		Rotate(second, m_secondAxis, m_links[1].m_body->m_matrix);
	else
		second = m_secondAxis;
}

// FUNCTION: FLATOUT 0x005043e0
// name: inferred - rotation of the cross between the axes, once with the first axis in front and once with the second one, see "dRFrom2Axes" and "dRtoQ" in ODE 0.5
// origin: ODE 0.5 ode/src/rotation.cpp dRFrom2Axes, changed: twice at once with one scalar product, the first axis is not normalized
// Stays open: the exe has the cross products in inline assembly.
void UniversalJoint::GetCrossRotations(const Vector3 &first, const Vector3 &second, Quaternion &q1, Quaternion &q2) const
{
	float k = -first.Dot(second);
	Matrix matrix1;
	*(Vector3 *)matrix1.m[0] = first;
	*(Vector3 *)matrix1.m[1] = first * k + second;
	Normalize(*(Vector3 *)matrix1.m[1]);
	SetCross(*(Vector3 *)matrix1.m[2], *(const Vector3 *)matrix1.m[0], *(const Vector3 *)matrix1.m[1]);
	matrix1.GetRotation(q1);
	Matrix matrix2;
	*(Vector3 *)matrix2.m[0] = second;
	*(Vector3 *)matrix2.m[1] = second * k + first;
	Normalize(*(Vector3 *)matrix2.m[1]);
	SetCross(*(Vector3 *)matrix2.m[2], *(const Vector3 *)matrix2.m[0], *(const Vector3 *)matrix2.m[1]);
	matrix2.GetRotation(q2);
}

// FUNCTION: FLATOUT 0x005045b0
// name: sdk - ODE 0.5 "getUniversalAngle1" and "getUniversalAngle2"
// origin: ODE 0.5 ode/src/joint.cpp getUniversalAngle1 and getUniversalAngle2, changed: both in one function, so the axes are needed only once
void UniversalJoint::GetAngles(float *first, float *second) const
{
	float angle1 = 0.0f;
	float angle2 = 0.0f;
	if (m_links[0].m_body)
	{
		Vector3 axis1;
		Vector3 axis2;
		Quaternion cross1;
		Quaternion cross2;
		Quaternion q;
		Quaternion relative;
		GetAxes(axis1, axis2);
		GetCrossRotations(axis1, axis2, cross1, cross2);
		const Quaternion &a = m_links[0].m_body->m_rotation;
		q.x = a.w * cross1.x - a.x * cross1.w - a.y * cross1.z + a.z * cross1.y;
		q.y = a.w * cross1.y - a.y * cross1.w - a.z * cross1.x + a.x * cross1.z;
		q.z = a.w * cross1.z - a.z * cross1.w - a.x * cross1.y + a.y * cross1.x;
		q.w = a.w * cross1.w + a.x * cross1.x + a.y * cross1.y + a.z * cross1.z;
		relative.x = -q.w * m_firstStartRotation.x + q.x * m_firstStartRotation.w - q.y * m_firstStartRotation.z + q.z * m_firstStartRotation.y;
		relative.y = -q.w * m_firstStartRotation.y + q.y * m_firstStartRotation.w - q.z * m_firstStartRotation.x + q.x * m_firstStartRotation.z;
		relative.z = -q.w * m_firstStartRotation.z + q.z * m_firstStartRotation.w - q.x * m_firstStartRotation.y + q.y * m_firstStartRotation.x;
		relative.w = q.w * m_firstStartRotation.w + q.x * m_firstStartRotation.x + q.y * m_firstStartRotation.y + q.z * m_firstStartRotation.z;
		angle1 = GetHingeAngle(relative, m_firstAxis);
		RigidBody *body = m_links[1].m_body;
		if (body)
		{
			q.x = body->m_rotation.w * cross2.x - body->m_rotation.x * cross2.w - body->m_rotation.y * cross2.z + body->m_rotation.z * cross2.y;
			q.y = body->m_rotation.w * cross2.y - body->m_rotation.y * cross2.w - body->m_rotation.z * cross2.x + body->m_rotation.x * cross2.z;
			q.z = body->m_rotation.w * cross2.z - body->m_rotation.z * cross2.w - body->m_rotation.x * cross2.y + body->m_rotation.y * cross2.x;
			q.w = body->m_rotation.w * cross2.w + body->m_rotation.x * cross2.x + body->m_rotation.y * cross2.y + body->m_rotation.z * cross2.z;
			relative.x = -q.w * m_secondStartRotation.x + q.x * m_secondStartRotation.w - q.y * m_secondStartRotation.z + q.z * m_secondStartRotation.y;
			relative.y = -q.w * m_secondStartRotation.y + q.y * m_secondStartRotation.w - q.z * m_secondStartRotation.x + q.x * m_secondStartRotation.z;
			relative.z = -q.w * m_secondStartRotation.z + q.z * m_secondStartRotation.w - q.x * m_secondStartRotation.y + q.y * m_secondStartRotation.x;
			relative.w = q.w * m_secondStartRotation.w + q.x * m_secondStartRotation.x + q.y * m_secondStartRotation.y + q.z * m_secondStartRotation.z;
		}
		else
		{
			relative.x = -cross2.w * m_secondStartRotation.x + cross2.x * m_secondStartRotation.w - cross2.y * m_secondStartRotation.z + cross2.z * m_secondStartRotation.y;
			relative.y = -cross2.w * m_secondStartRotation.y + cross2.y * m_secondStartRotation.w - cross2.z * m_secondStartRotation.x + cross2.x * m_secondStartRotation.z;
			relative.z = -cross2.w * m_secondStartRotation.z + cross2.z * m_secondStartRotation.w - cross2.x * m_secondStartRotation.y + cross2.y * m_secondStartRotation.x;
			relative.w = cross2.w * m_secondStartRotation.w + cross2.x * m_secondStartRotation.x + cross2.y * m_secondStartRotation.y + cross2.z * m_secondStartRotation.z;
		}
		angle2 = -GetHingeAngle(relative, m_secondAxis);
	}
	*first = angle1;
	*second = angle2;
}
