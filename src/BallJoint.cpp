// The joint with three limited axes of the ragdoll.
// File name: inferred, see BallJoint.h.
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
#include "BallJoint.h"
#include <math.h>
#include "DynamicObject.h"
#include "VectorTools.h"

// FUNCTION: FLATOUT 0x005037c0
// name: sdk - ODE 0.5 "amotorGetInfo1", first function, three rows and one for each axis that is at a limit or driven. With inline assembly for the turned vectors, OPEN
// origin: ODE 0.5 ode/src/joint.cpp amotorGetInfo1, amotorComputeGlobalAxes and amotorComputeEulerAngles, changed: always the mode with Euler angles, both bodies
// are always there, the three rows of the ball joint are counted too
void BallJoint::GetSize(JointSize *size)
{
	int numRows = 3;
	Rotate(m_axes[0], m_links[0].m_body->m_matrix, m_unkF0[0]);
	Rotate(m_axes[2], m_links[1].m_body->m_matrix, m_unkF0[2]);
	SetCross(m_axes[1], m_axes[2], m_axes[0]);
	float scale = 1.0f / sqrtf(Dot(m_axes[1], m_axes[1]));
	m_axes[1].x *= scale;
	m_axes[1].y *= scale;
	m_axes[1].z *= scale;

	Vector4 first;
	Vector4 second;
	Rotate(first, m_links[0].m_body->m_matrix, m_unk150[0]);
	Rotate(second, m_links[1].m_body->m_matrix, m_unk150[1]);
	float angles[3];
	Vector4 cross;
	SetCross(cross, m_axes[0], first);
	angles[0] = -atan2f(Dot(m_axes[2], cross), Dot(m_axes[2], first));
	SetCross(cross, m_axes[0], m_axes[1]);
	angles[1] = -atan2f(Dot(m_axes[2], m_axes[0]), Dot(m_axes[2], cross));
	SetCross(cross, m_axes[1], m_axes[2]);
	angles[2] = -atan2f(Dot(second, m_axes[1]), Dot(second, cross));
	for (int i = 0; i < 3; i++)
	{
		if (m_motors[i].TestLimits(angles[i]) || m_motors[i].m_unkC > 0.0f)
			numRows++;
	}
	size->m_numRows = numRows;
	size->m_unk4 = 3;
}

// FUNCTION: FLATOUT 0x00503bd0
// name: sdk - ODE 0.5 "amotorGetInfo2", second function, three rows for the anchors and up to three for the axes
// origin: ODE 0.5 ode/src/joint.cpp amotorGetInfo2, changed: always the mode with Euler angles, the rows of setBall come first
void BallJoint::GetRows(JointRows *rows)
{
	rows->m_erp = 0.35f;
	SetBallRows(rows, m_anchors);

	Vector4 axes[3];
	axes[0].x = m_axes[1].y * m_axes[2].z - m_axes[1].z * m_axes[2].y;
	axes[0].y = m_axes[1].z * m_axes[2].x - m_axes[1].x * m_axes[2].z;
	axes[0].z = m_axes[1].x * m_axes[2].y - m_axes[1].y * m_axes[2].x;
	axes[1] = m_axes[1];
	axes[2].x = m_axes[0].y * m_axes[1].z - m_axes[0].z * m_axes[1].y;
	axes[2].y = m_axes[0].z * m_axes[1].x - m_axes[0].x * m_axes[1].z;
	axes[2].z = m_axes[0].x * m_axes[1].y - m_axes[0].y * m_axes[1].x;

	int row = 3;
	for (int i = 0; i < 3; i++)
		row += m_motors[i].AddRow(this, rows, row, axes[i]);
}
