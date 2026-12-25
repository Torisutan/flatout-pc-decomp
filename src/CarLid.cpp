// File name: inferred, see CarLid.h.
// Not written: 0x42c740, 0x42cb80, 0x42cc70 and 0x42d3d0. The product of a vector with a matrix and the cross product in them are inline assembly in the original.
#include "Car.h"
#include "CarLid.h"
#include "VectorTools.h"

// FUNCTION: FLATOUT 0x0042c530
// name: inferred - constructor
// INSTANCE: FLATOUT 0x0042c650 ??_GCarLid@@UAEPAXI@Z
CarLid::CarLid(Car *car, ObjectNode *node, LuaState *lua, bool isFront)
{
	m_previousSpeed.Clear();
	m_isFront = isFront;
	m_unk3D0 = 1;
	Init(car, node);
	m_springRate = 250.0f;
	m_damping = 3.5f;
	m_restPosition = 0.1f;
	m_position = 0.0f;
	m_openingSpeed = 0.0f;
	m_minPosition = 0.0f;
	m_maxPosition = 0.5f;
	m_maxAngle = 0.0f;
	m_openTime = 0.0f;
	m_direction = Vector3(0.0f, 0.0f, 1.0f);
	m_normal = Vector3(0.0f, 1.0f, 0.0f);
	Load(lua);
	if (m_isFront)
	{
		m_unk34C.x = m_startPosition.x;
		m_unk34C.y = m_startPosition.y;
		m_unk34C.z = m_startPosition.z + node->m_boxMin.z;
	}
	else
	{
		m_unk34C.x = m_startPosition.x;
		m_unk34C.y = m_startPosition.y;
		m_unk34C.z = m_startPosition.z + node->m_boxMax.z;
	}
}

// FUNCTION: FLATOUT 0x0042c680
// name: inferred - second virtual function, place of the hinge and the way from there to the middle in the space of the lid.
// The original has inline assembly for the turned vector, written in C++, stays OPEN
void CarLid::SetUnk34C(const Vector3 &value)
{
	m_unk34C = value;
	Vector3 distance = m_startPosition - m_unk34C;
	RotateInverse(m_unk3B8, m_startMatrix, distance);
}

// FUNCTION: FLATOUT 0x0042cb40
// name: inferred - fourth virtual function, closed and at rest
void CarLid::Reset()
{
	m_state.m_unk0 = true;
	m_state.m_unk4 = 0;
	m_position = 0.0f;
	m_openingSpeed = 0.0f;
	m_previousSpeed.Clear();
	m_openTime = 0.0f;
}

// FUNCTION: FLATOUT 0x0042d1b0
// name: inferred - a lid that has been open for a quarter of a second tears off and flies up and back.
// The original has inline assembly for the cross product, written in C++, stays OPEN
void CarLid::Unk42d1b0()
{
	if (m_openTime > 0.25f)
	{
		PhysicsWorld *world = g_scene->m_physics;
		m_body.m_shape.m_group = 0;
		m_unk10 = 2;
		m_node->Detach();
		m_node->m_flags &= ~2;
		m_body.SetMatrix(m_node->m_worldMatrix);
		const RigidBody &carBody = m_car->m_body;
		Vector3 distance = *(const Vector3 *)m_node->m_worldMatrix.m[3] - *(const Vector3 *)carBody.m_matrix.m[3];
		Vector3 speed;
		SetCross(speed, carBody.m_unk120, distance);
		speed += carBody.m_speed;
		speed += *(const Vector3 *)m_node->m_worldMatrix.m[1] * 3.0f - *(const Vector3 *)m_node->m_worldMatrix.m[2] * 2.0f;
		world->SetStartShape(&m_car->m_body.m_shape);
		world->Add(&m_body);
		world->Activate(&m_body);
		m_body.m_speed = speed;
		m_node->m_state = &m_state;
	}
}
