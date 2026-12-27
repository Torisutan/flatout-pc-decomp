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
// are always there, the three rows of the ball joint are counted too, axes 0 and 2 change places in the scalar product of the second angle (order of the loads)
void BallJoint::GetSize(JointSize *size)
{
	int numRows = 3;
	Rotate(m_axes[0], m_unkF0[0], m_links[0].m_body->m_matrix);
	Rotate(m_axes[2], m_unkF0[2], m_links[1].m_body->m_matrix);
	SetCross(m_axes[1], m_axes[2], m_axes[0]);
	Vector3 &middle = *(Vector3 *)&m_axes[1];
	middle *= 1.0f / middle.Length();

	Vector4 first;
	Vector4 second;
	Rotate(first, m_unk150[0], m_links[0].m_body->m_matrix);
	Rotate(second, m_unk150[1], m_links[1].m_body->m_matrix);
	float angles[3];
	Vector4 cross;
	SetCross(cross, m_axes[0], first);
	angles[0] = -atan2f(Dot(m_axes[2], cross), Dot(m_axes[2], first));
	SetCross(cross, m_axes[0], m_axes[1]);
	angles[1] = -atan2f(Dot(m_axes[0], m_axes[2]), Dot(m_axes[2], cross));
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
	SetCross(axes[0], m_axes[1], m_axes[2]);
	axes[1] = m_axes[1];
	SetCross(axes[2], m_axes[0], m_axes[1]);

	int row = 3;
	for (int i = 0; i < 3; i++)
		row += m_motors[i].AddRow(this, rows, row, axes[i]);
}
