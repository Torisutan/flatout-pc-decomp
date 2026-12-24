// A wheel of the car.
// File name: inferred, see CarWheel in Car.h.
#include <math.h>
#include "Car.h"
#include "Protection.h"

// FUNCTION: FLATOUT 0x00434a30
// name: inferred - constructor. The copy protection holds the values of m_node and m_unkC.
// Missing: the calls of 0x435e40 to 0x436350 in front of them, which work on data of the protection
CarWheel::CarWheel()
{
	m_node = (ObjectNode *)Unk4363C0(0x5CBEEFBB, 0x5CBEEFBB);
	m_unkC = Unk436430(0x6EA94304, 0x6EA94304);
	m_name = "tire null obj";
	Reset();
	m_unk170 = 0;
	m_unk144 = 0.3f;
	m_unk188 = Vector3(0.0f, 1.0f, 0.0f);
	m_unk194.Clear();
	m_surface = NULL;
	m_brakeHealth = 1.0f;
	m_unk178 = 1.0f;
}

// FUNCTION: FLATOUT 0x00434c50
// name: inferred - destructor, only the bases have something to free
CarWheel::~CarWheel()
{
}

// FUNCTION: FLATOUT 0x00434cb0
// name: inferred - the node of the tire hangs below the wheel
void CarWheel::SetNode(ObjectNode *node)
{
	m_node = node;
	node->SetParent(this);
	m_node->m_matrix.SetIdentity();
	m_node->m_worldMatrix.SetIdentity();
}

// FUNCTION: FLATOUT 0x00434d80
// name: inferred - turns the tire; a damaged wheel is up to five degrees out of its place
void CarWheel::UpdateNode()
{
	Vector3 axis(0.0f, 0.0f, 1.0f);
	Matrix tilt;
	tilt.SetIdentity();
	tilt.SetFromAxisAngle(axis, (1.0f - m_unk178) * 0.0872664675f);
	Matrix rotation;
	rotation.SetFromAngles(m_angle, 0.0f, 0.0f);
	if (m_node)
		m_node->m_matrix.SetRotationProduct(tilt, rotation);
}

// FUNCTION: FLATOUT 0x00434e50
// name: inferred - see DrivetrainPart::Reset
void CarWheel::Reset()
{
	DrivetrainPart::Reset();
	m_unk158 = 0.0f;
	m_brakeTorque = 0.0f;
	m_unk160 = 0.0f;
	m_unk164 = 0.0f;
	m_unk180 = 0;
	m_angle = 0.0f;
	m_unk170 = 0;
	m_unk194.Clear();
	m_unk1A0.Clear();
	m_unk1AC = 0.0f;
	m_unk1D0 = 1.0f;
	m_unk188 = Vector3(0.0f, 1.0f, 0.0f);
	m_surface = NULL;
	m_unk1B8 = 0.0f;
	m_unk1C0 = 0.0f;
	m_unk1BC = 0.0f;
	m_unk1C4 = 0.0f;
	m_unk1C8 = 0.0f;
	m_unk1CC = 1.0f;
}

// FUNCTION: FLATOUT 0x00435ab0
// name: inferred - speed and angle after the time; a wheel that would turn the other way stops first
void CarWheel::Process(float time)
{
	float previous = m_angularVelocity;
	Differential *differential = (Differential *)DrivetrainPart::m_parent;
	if (differential)
	{
		int side = m_index & 1;
		if (!(differential->m_unk44 & (1 << side)))
		{
			float velocity = time * differential->m_wheelAcceleration[side] + m_angularVelocity;
			m_angularVelocity = velocity;
			if ((previous > 0.0f && velocity < 0.0f) || (previous < 0.0f && velocity > 0.0f))
			{
				if (differential->m_unk48)
					differential->m_unk44 |= 1 << side;
				m_angularVelocity = 0.0f;
			}
		}
	}
	else
	{
		float scale = time * m_invInertia;
		m_angularVelocity += scale * m_unk38;
		float friction = fabsf(m_unk3C) * scale;
		if (friction > fabsf(m_angularVelocity))
			m_angularVelocity = 0.0f;
		else if (m_angularVelocity < 0.0f)
			m_angularVelocity += friction;
		else
			m_angularVelocity -= friction;
		if (previous >= 0.0f && m_angularVelocity < 0.0f)
		{
			m_angularVelocity = -0.0001f;
			m_unk1C0 = 0.0f;
		}
		else if (previous <= 0.0f && m_angularVelocity > 0.0f)
		{
			m_angularVelocity = 0.0001f;
			m_unk1C0 = 0.0f;
		}
	}
	m_angle += time * m_angularVelocity;
	while (m_angle > 6.28318548f)
		m_angle -= 6.28318548f;
	while (m_angle < 0.0f)
		m_angle += 6.28318548f;
}

// FUNCTION: FLATOUT 0x00435cf0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk435CF0(int a, int b)
{
	if (g_unk68CC44.IsRegistered())
	{
		ProtectedFunction function = g_unk68CC44.m_function;
		__int64 context = g_unk68CC44.m_context;
		Arguments435CF0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4360D0(a, b);
}

// FUNCTION: FLATOUT 0x00435d60
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk435D60(int a, int b)
{
	if (g_unk68CC44.IsRegistered())
	{
		ProtectedFunction function = g_unk68CC44.m_function;
		__int64 context = g_unk68CC44.m_context;
		Arguments435D60 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk436250(a, b);
}

// FUNCTION: FLATOUT 0x004363c0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4363C0(int a, int b)
{
	if (g_unk690150.IsRegistered())
	{
		ProtectedFunction function = g_unk690150.m_function;
		__int64 context = g_unk690150.m_context;
		Arguments4363C0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4BE390(a, b);
}
