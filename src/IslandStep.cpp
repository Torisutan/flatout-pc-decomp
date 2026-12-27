// File name: inferred (0x4b6000..0x4b6b62 step the bodies and joints of an island; apart from WorldStep.cpp, whose 0x4b5d40 only matches without the headers of the bodies).
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
#include <malloc.h>
#include "DynamicObject.h"
#include "IslandStep.h"
#include "VectorTools.h"
#include "WorldStep.h"

// FUNCTION: FLATOUT 0x004b6000
// name: inferred - moments of inertia and their inverse in the directions of the world
// origin: ODE 0.5 ode/src/stepfast.cpp dInternalStepIslandFast, changed: a function of its own, the moments are a vector
void GetWorldInertia(const Vector3 &inertia, const Vector3 &inverseInertia, const Matrix &matrix, Matrix &world, Matrix &inverseWorld)
{
	Matrix scaled;
	ScaleRow(scaled.m[0], matrix.m[0], inertia.x);
	ScaleRow(scaled.m[1], matrix.m[1], inertia.y);
	ScaleRow(scaled.m[2], matrix.m[2], inertia.z);
	world.SetTransposedProduct(matrix, scaled);
	ScaleRow(scaled.m[0], matrix.m[0], inverseInertia.x);
	ScaleRow(scaled.m[1], matrix.m[1], inverseInertia.y);
	ScaleRow(scaled.m[2], matrix.m[2], inverseInertia.z);
	inverseWorld.SetTransposedProduct(matrix, scaled);
}

// FUNCTION: FLATOUT 0x004b6190
// name: inferred - rows of a joint times the inverse mass of a body, both pointers stand behind the last row afterwards
// origin: ODE 0.5 ode/src/stepfast.cpp dInternalStepFast (loop that makes JinvM), changed: a function of its own. The original has inline assembly for
// the product with the matrix, stays OPEN
void MultiplyInverseMass(Vector4 *&result, const Vector4 *&J, int rows, float inverseMass, const Matrix &inverseInertia)
{
	for (int i = rows - 1; i >= 0; i--)
	{
		result[0].x = inverseMass * J[0].x;
		result[0].y = inverseMass * J[0].y;
		result[0].z = inverseMass * J[0].z;
		Rotate(result[1], J[1], inverseInertia);
		result[0].w = 0.0f;
		result[1].w = 0.0f;
		J += 2;
		result += 2;
	}
}

// FUNCTION: FLATOUT 0x004b6250
// name: sdk - ODE 0.5 "dInternalStepFast"
// origin: ODE 0.5 ode/src/stepfast.cpp dInternalStepFast, changed: a member, the joint writes its rows here, the limits of the rows may depend on each
// other, a joint with limits breaks when the force or the torque is larger.
void PhysicsWorld::StepJoint(Joint *joint, RigidBody **bodies, Matrix **inverseInertias)
{
	float *memory = (float *)_alloca(360 * sizeof(float));
	float *J = memory;
	float *A = J + MAX_JOINT_ROWS * 2 * SOLVER_ROW;
	float *c = A + MAX_JOINT_ROWS * SOLVER_ROW;
	float *cfm = c + SOLVER_ROW;
	float *lo = cfm + SOLVER_ROW;
	float *hi = lo + SOLVER_ROW;
	float *v = hi + SOLVER_ROW;
	float *rhs = v + 2 * SOLVER_ROW;
	int *findex = (int *)(rhs + SOLVER_ROW);
	float *buffer = (float *)(findex + SOLVER_ROW);

	JointSize size;
	joint->GetSize(&size);
	int m = size.m_numRows;
	int nub = size.m_unk4;
	int i;
	memset(J, 0, MAX_JOINT_ROWS * 2 * SOLVER_ROW * sizeof(float));
	float worldCfm = m_unk1E134;
	float minusInfinity = g_minusInfinity.m_value;
	float infinity = g_infinity.m_value;
	for (i = 0; i < m; i++)
	{
		c[i] = 0.0f;
		cfm[i] = worldCfm;
		lo[i] = minusInfinity;
		hi[i] = infinity;
		findex[i] = -1;
	}

	JointRows rows;
	rows.m_erp = m_unk1E138;
	rows.m_fps = m_unk1E124;
	rows.m_J1l = J;
	rows.m_J1a = J + 4;
	rows.m_J2l = J + m * SOLVER_ROW;
	rows.m_J2a = rows.m_J2l + 4;
	rows.m_c = c;
	rows.m_cfm = cfm;
	rows.m_lo = lo;
	rows.m_hi = hi;
	rows.m_findex = findex;
	joint->GetRows(&rows);

	const Vector4 *in = (const Vector4 *)J;
	Vector4 *out = (Vector4 *)buffer;
	MultiplyInverseMass(out, in, m, bodies[0]->m_inverseMass, *inverseInertias[0]);
	memset(A, 0, MAX_JOINT_ROWS * SOLVER_ROW * sizeof(float));
	Multiply2Sym(A, buffer, rows.m_J1l, m);
	if (bodies[1])
	{
		MultiplyInverseMass(out, in, m, bodies[1]->m_inverseMass, *inverseInertias[1]);
		MultiplyAdd2Sym(A, buffer + m * SOLVER_ROW, rows.m_J2l, m);
	}

	float fps = m_unk1E124;
	for (i = 0; i < m; i++)
		A[i * (SOLVER_ROW + 1)] += fps * cfm[i];

	RigidBody *body = bodies[0];
	SetScaledSum(*(Vector3 *)v, body->m_speed, fps, body->m_force, body->m_inverseMass);
	v[3] = 0.0f;
	RotateInverse(*(Vector3 *)(v + 4), *inverseInertias[0], body->m_unk140);
	((Vector3 *)(v + 4))->AddScaled(bodies[0]->m_unk120, fps);
	v[7] = 0.0f;
	body = bodies[1];
	if (body)
	{
		SetScaledSum(*(Vector3 *)(v + 8), body->m_speed, fps, body->m_force, body->m_inverseMass);
		v[11] = 0.0f;
		RotateInverse(*(Vector3 *)(v + 12), *inverseInertias[1], body->m_unk140);
		((Vector3 *)(v + 12))->AddScaled(bodies[1]->m_unk120, fps);
		v[15] = 0.0f;
	}

	if (bodies[1])
		GetRightSide(rhs, rows.m_J1l, rows.m_J2l, v, rows.m_c, fps, m);
	else
		GetRightSide(rhs, rows.m_J1l, v, rows.m_c, fps, m);
	m_solver.Solve(m, nub, A, c, rhs, v, lo, hi, findex, buffer);

	RigidBody *first = bodies[0];
	RigidBody *second = bodies[1];
	Vector4 force[4];
	Multiply1(force, (const Vector4 *)rows.m_J1l, c, m);
	first->m_force.x += force[0].x;
	first->m_force.y += force[0].y;
	first->m_force.z += force[0].z;
	first->m_unk140.x += force[1].x;
	first->m_unk140.y += force[1].y;
	first->m_unk140.z += force[1].z;
	if (second)
	{
		Multiply1(force + 2, (const Vector4 *)rows.m_J2l, c, m);
		bodies[1]->m_force.x += force[2].x;
		bodies[1]->m_force.y += force[2].y;
		bodies[1]->m_force.z += force[2].z;
		bodies[1]->m_unk140.x += force[3].x;
		bodies[1]->m_unk140.y += force[3].y;
		bodies[1]->m_unk140.z += force[3].z;
	}

	JointLimits *limits = joint->m_limits;
	if (limits)
	{
		bool isBroken = false;
		if (limits->m_flags & 4)
		{
			float limit = GetSquare(limits->m_unk4);
			if (GetLengthSquared(force[0]) > limit || (second && GetLengthSquared(force[2]) > limit))
				isBroken = true;
		}
		if (!isBroken && (limits->m_flags & 8))
		{
			float limit = GetSquare(limits->m_unk8);
			if (GetLengthSquared(force[1]) > limit || (second && GetLengthSquared(force[3]) > limit))
				isBroken = true;
		}
		if (isBroken)
		{
			joint->m_flags &= ~4;
			limits->m_flags |= 1;
			if (limits->m_flags & 2)
			{
				first->RemoveLink(&joint->m_links[1]);
				if (second)
					second->RemoveLink(&joint->m_links[0]);
			}
			if (limits->m_flags & 0x10)
			{
				first->m_flags |= 2;
				if (second)
					second->m_flags |= 2;
			}
		}
	}
}

// FUNCTION: FLATOUT 0x004b60d0
// name: inferred - takes the torque away that a turning body needs to keep its axis
// origin: ODE 0.5 ode/src/stepfast.cpp dInternalStepIslandFast, changed: a function of its own, both products in assembly
void AddGyroTorque(Vector3 &torque, const Vector3 &angularSpeed, const Matrix &inertia)
{
	Vector3 momentum;
	RotateInverse(momentum, inertia, angularSpeed);
	SubtractCross(torque, angularSpeed, momentum);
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
