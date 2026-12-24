// File name: inferred (0x4b6000..0x4b6b62 step the bodies and joints of an island; apart from WorldStep.cpp, whose 0x4b5d40 only matches without the headers of the bodies).
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
#include <malloc.h>
#include "DynamicObject.h"
#include "IslandStep.h"

// FUNCTION: FLATOUT 0x004b6000
// name: inferred - moments of inertia and their inverse in the directions of the world
// origin: ODE 0.5 ode/src/stepfast.cpp dInternalStepIslandFast, changed: a function of its own, the moments are a vector
void GetWorldInertia(const Vector3 &inertia, const Vector3 &inverseInertia, const Matrix &matrix, Matrix &world, Matrix &inverseWorld)
{
	Matrix scaled;
	ScaleRow(scaled.m[0], matrix.m[0], inertia.x);
	ScaleRow(scaled.m[1], matrix.m[1], inertia.y);
	ScaleRow(scaled.m[2], matrix.m[2], inertia.z);
	MultiplyTransposed(world, matrix, scaled);
	ScaleRow(scaled.m[0], matrix.m[0], inverseInertia.x);
	ScaleRow(scaled.m[1], matrix.m[1], inverseInertia.y);
	ScaleRow(scaled.m[2], matrix.m[2], inverseInertia.z);
	MultiplyTransposed(inverseWorld, matrix, scaled);
}

// FUNCTION: FLATOUT 0x004b69c0
// name: sdk - ODE 0.5 "dInternalStepIslandFast"
// origin: ODE 0.5 ode/src/stepfast.cpp dInternalStepIslandFast, changed: one iteration, the rows of a joint are made in the step of the joint, 4x4 matrices
void PhysicsWorld::StepIsland(PointerList<RigidBody *> &bodies, PointerList<Joint *> &joints)
{
	m_stepSeconds = m_seconds;
	m_unk1E130 = m_unk1E124;
	RigidBody **bodyList = bodies.Begin();
	int numBodies = bodies.GetCount();
	Joint **jointList = joints.Begin();
	int numJoints = joints.GetCount();
	Matrix *inverseInertias = (Matrix *)_alloca(numBodies * sizeof(Matrix));
	int i;
	for (i = 0; i < numBodies; i++)
	{
		RigidBody *body = bodyList[i];
		Matrix inertia;
		body->m_unk12C = i;
		GetWorldInertia(body->m_inertia, body->m_inverseInertia, body->m_matrix, inertia, inverseInertias[i]);
		AddGyroTorque(body->m_unk140, body->m_unk120, inertia);
	}
	for (i = 0; i < numJoints; i++)
	{
		Joint *joint = jointList[i];
		if (!(joint->m_flags & 4))
			continue;
		RigidBody *pair[2];
		Matrix *pairInertias[2];
		pair[0] = joint->m_links[0].m_body;
		pair[1] = joint->m_links[1].m_body;
		pairInertias[0] = &inverseInertias[pair[0]->m_unk12C];
		if (pair[1])
			pairInertias[1] = &inverseInertias[pair[1]->m_unk12C];
		StepJoint(joint, pair, pairInertias);
	}
	for (i = 0; i < numBodies; i++)
	{
		RigidBody *body = bodyList[i];
		body->Unk4abfd0(m_stepSeconds, inverseInertias[i]);
		body->m_unk12C = 1;
	}
}
