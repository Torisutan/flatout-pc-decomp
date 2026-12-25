// File name: inferred, see CarLid.h.
#include <math.h>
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

// FUNCTION: FLATOUT 0x0042c740
// name: inferred - reads mass, strength and angles from the script table with the name of the node, much like 0x4270c0.
// The original has inline assembly for the turned normal, written in C++, stays OPEN
void CarLid::Load(LuaState *lua)
{
	LuaValue table = lua->GetGlobal(m_node->m_name.c_str());
	table.IsNil();	// evidence: the exe calls lua_type here and drops the result, 0x4270c0 reports an error at this place
	m_body.SetMass(table.GetFloat("Mass"));
	Vector3 size = m_body.m_box.m_halfSize + m_body.m_box.m_halfSize;
	if (size.x < 0.1f)
		size.x = 0.1f;
	if (size.y < 0.1f)
		size.y = 0.1f;
	if (size.z < 0.1f)
		size.z = 0.1f;
	float carMass = m_car->m_body.m_mass;
	m_body.SetInertia(Vector3((size.y * size.y + size.z * size.z) * m_body.m_mass * (1.0f / 12.0f),
		(size.x * size.x + size.z * size.z) * m_body.m_mass * (1.0f / 12.0f),
		(size.x * size.x + size.y * size.y) * m_body.m_mass * (1.0f / 12.0f)));
	Vector2 crashMomentum = table.GetVector2("CrashMomentum");
	m_crashMomentum.x = crashMomentum.x * carMass;
	m_crashMomentum.y = crashMomentum.y * carMass;
	SetCrashVolume(table.GetVector2("CrashVolume"));
	m_crashNominal = table.GetFloat("CrashNominal") * carMass;
	const Vector2 &unlockMomentum = table.GetVector2("UnlockMomentum");
	m_unlockMomentum.x = unlockMomentum.x * carMass;
	m_unlockMomentum.y = unlockMomentum.y * carMass;
	m_releaseMomentum = table.GetFloat("ReleaseMomentum") * carMass;
	m_maxAngle = table.GetFloat("MaxAngle") * (3.14159265f / 180.0f);
	float angle = table.GetFloat("OrientationAngle") * (3.14159265f / 180.0f);
	Vector3 normal(0.0f, cosf(angle), cosf(angle - 1.57079633f));
	Vector3 turned;
	Rotate(turned, m_node->m_matrix, normal);
	SetNormal(turned);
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

// FUNCTION: FLATOUT 0x0042cb80
// name: inferred - the direction in which it opens is at right angles to the axis of the hinge and the normal.
// The original has inline assembly for the cross product, written in C++, stays OPEN
void CarLid::SetNormal(const Vector3 &normal)
{
	m_normal = normal;
	if (m_isFront)
		SetCross(m_direction, Vector3(-1.0f, 0.0f, 0.0f), normal);
	else
		SetCross(m_direction, Vector3(1.0f, 0.0f, 0.0f), normal);
}

// FUNCTION: FLATOUT 0x0042cc70
// name: inferred - ninth virtual function, the wind and the change of speed at the lid open it against a spring and its weight.
// The original has inline assembly for the turned vectors and the cross product, written in C++, stays OPEN
void CarLid::Unk20(PhysicsWorld *world, float time)
{
	if (m_unk10 != 1)
	{
		m_openTime = 0.0f;
		return;
	}
	if (m_unk3D0)
	{
		const RigidBody &carBody = m_car->m_body;
		Vector3 normal;
		Rotate(normal, carBody.m_matrix, m_normal);
		Vector3 direction;
		Rotate(direction, carBody.m_matrix, m_direction);
		float wind = direction.Dot(carBody.m_speed);
		Vector3 arm;
		Rotate(arm, carBody.m_matrix, m_startPosition);
		Vector3 speed;
		SetCross(speed, carBody.m_unk120, arm);
		speed += carBody.m_speed;
		Vector3 acceleration = (speed - m_previousSpeed) * (1.0f / time);
		m_previousSpeed = speed;
		float push = normal.Dot(acceleration);
		float weight = fabsf(wind) * wind * 0.001f + normal.y;
		float previousPosition = m_position;
		float distance = m_position - m_restPosition;
		float force;
		if (distance > 0.0f)
			force = 0.0f;
		else
			force = -(distance * m_springRate) - m_openingSpeed * m_damping;
		force = force - push * 0.375f - weight * 9.81f;
		m_position += time * m_openingSpeed;
		if (m_position < m_minPosition)
		{
			m_position = m_minPosition;
			if (previousPosition > m_minPosition)
				m_openingSpeed *= -0.5f;
			else
				m_openingSpeed = 0.0f;
		}
		if (m_position > m_maxPosition)
		{
			m_position = m_maxPosition;
			m_openingSpeed = 0.0f;
		}
		m_openingSpeed += force * time;
	}

	float opening = m_position / m_maxPosition;
	if (opening > 0.99f)
		m_openTime += time;
	else
		m_openTime = 0.0f;
	float angle = opening * m_maxAngle;
	float s = cosf(angle - 1.57079633f);
	float c = cosf(angle);
	if (m_isFront)
		s = -s;
	Matrix rotation;
	rotation.SetIdentity();
	rotation.m[1][1] = c;
	rotation.m[1][2] = s;
	rotation.m[2][1] = -s;
	rotation.m[2][2] = c;
	m_node->m_matrix.SetRotationProduct(m_startMatrix, rotation);
	Vector3 place;
	Rotate(place, m_node->m_matrix, m_unk3B8);
	place += m_unk34C;
	SetTranslation(m_node->m_matrix, place);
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

// FUNCTION: FLATOUT 0x0042d3d0
// name: inferred - tenth virtual function, enough damage lets the lid move, more of it tears it off.
// The original has inline assembly for the turned vector and the cross products, written in C++, stays OPEN
void CarLid::Unk24(const Array<Contact> &contacts)
{
	if (m_unk10 < 2 && contacts.GetCount())
	{
		PhysicsWorld *world = g_scene->m_physics;
		CollectContacts(g_contacts, contacts);
		if (m_parts && g_contacts.GetCount())
			m_parts->Damage(g_contacts, 0);
		for (Contact *contact = g_contacts.m_begin; contact != g_contacts.m_end; contact++)
		{
			m_damage += contact->m_strength;
			if (m_damage > m_releaseMomentum)
			{
				m_body.m_shape.m_group = 0;
				m_unk10 = 2;
				m_node->Detach();
				m_node->m_flags &= ~2;
				m_body.SetMatrix(m_node->m_worldMatrix);
				world->SetStartShape(&m_car->m_body.m_shape);
				world->Add(&m_body);
				world->Activate(&m_body);
				const RigidBody &carBody = m_car->m_body;
				Vector3 distance = *(const Vector3 *)m_node->m_worldMatrix.m[3] - *(const Vector3 *)carBody.m_matrix.m[3];
				Vector3 speed;
				SetCross(speed, carBody.m_unk120, distance);
				speed += carBody.m_speed;
				m_body.m_speed = speed;
				m_node->m_state = &m_state;
				break;
			}
			if (m_unk10 == 0 && m_damage > m_unlockMomentum.x)
			{
				const RigidBody &carBody = m_car->m_body;
				Vector3 arm;
				Rotate(arm, carBody.m_matrix, m_startPosition);
				SetCross(m_previousSpeed, carBody.m_unk120, arm);
				m_previousSpeed += carBody.m_speed;
				m_unk10 = 1;
			}
		}
		g_contacts.Clear();
	}
}
