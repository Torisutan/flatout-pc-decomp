// File name: inferred, see CarLid.h.
// Not written: 0x42c680, 0x42c740, 0x42cb80, 0x42cc70 and 0x42d3d0. The product of a vector with a matrix and the cross product in them
// are inline assembly in the original.
#include "CarLid.h"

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
