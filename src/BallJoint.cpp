// The joint with three limited axes of the ragdoll.
// File name: inferred, see BallJoint.h.
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
#include "BallJoint.h"

// FUNCTION: FLATOUT 0x00503bd0
// name: sdk - ODE 0.5 "amotorGetInfo2", second function, three rows for the anchors and up to three for the axes
// origin: ODE 0.5 ode/src/joint.cpp amotorGetInfo2, changed: always the mode with Euler angles, the rows of setBall come first
void BallJoint::GetRows(JointRows *rows)
{
	rows->m_erp = 0.35f;
	SetBallRows(this, rows, m_anchors);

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
