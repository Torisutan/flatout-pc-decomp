// File name: inferred (functions 0x4312e0..0x431ed0 in address order).
#include "Car.h"
#include "Inventory.h"
#include "Protection.h"
#include "ScriptHost.h"

// FUNCTION: FLATOUT 0x004312e0
// name: community - nya-common-fo1 "Engine", re-checked: constructor, stores the vtable 0x65ea68, called from 0x430d30
Engine::Engine()
{
	// Incomplete: 0x431323..0x431436 calls the unexplained functions 0x431f10..0x432820 and then
	// sets m_maxNitro from the global 0x6954f8.
	m_nitro = 0.0f;
	m_unkFC = 0.0f;
	m_mass = 0.0f;
	m_unk118 = 0.0f;
	m_rpm = 0.0f;
	m_health = 1.0f;
	m_unk124 = 1.0f;
	m_unk128 = 1.0f;
	m_idleRpm = 1200.0f;
	m_friction = 0.015f;
}

// FUNCTION: FLATOUT 0x004314b0
// name: inferred - reads the values of the car's engine from the script database
void Engine::Load()
{
	// Incomplete: the retail function also reads the points of the torque curve, ExhaustPeakRpm and the values at +0x100 and +0x104, and
	// changes the result for computer drivers.
	lua_State *state = g_scriptHost->m_lua->m_state;
	int top = lua_gettop(state);
	Equipment *equipment = FindEquipment(g_playerInventory->GetEquipmentList(m_performance->m_car->m_player->m_index), "Car", "Engine");
	LuaValue table = LuaValue(state, LUA_GLOBALSINDEX)[equipment->GetRootTable()][equipment->GetTypeTable()][equipment->GetName()][g_playerInventory->GetSettingsTable()];
	m_mass = table.GetFloat("Mass");
	float inertia = table.GetFloat("InertiaEngine");
	m_unk44 = inertia;
	SetInertia(inertia);
	m_idleRpm = table.GetFloat("IdleRpm");
	m_zeroPowerRpm = m_idleRpm * 0.5f;
	m_turbo = table.GetFloat("TurboAcceleration");
	m_nitroAcceleration = table.GetFloat("NitroAcceleration");
	m_torqueMax = table.GetFloat("TorqueMax");
	m_numTorquePoints = table.GetInt("TorqueCurveParams");
	m_friction = table.GetFloat("EngineFriction");
	lua_settop(state, top);
}

// FUNCTION: FLATOUT 0x00431ce0
// name: inferred - slot 1 of every drivetrain vtable, back to idle speed
void Engine::Reset()
{
	m_rpm = m_idleRpm;
	m_angularAcceleration = 0.0f;
	m_unk118 = 0.0f;
	m_unkFC = 0.0f;
	m_angularVelocity = m_rpm * 0.10471976f;
}

// FUNCTION: FLATOUT 0x00431d10
// name: community - nya-common-fo1 "GetEngineSpeed", re-checked: takes an rpm and interpolates the torque curve, so the name is doubtful
float Engine::GetEngineSpeed(float rpm)
{
	int last = m_numTorquePoints - 1;
	int i;
	for (i = 0; i < last - 1; i++)
	{
		if (m_torqueCurve[i + 1][0] >= rpm)
			break;
	}
	if (i == 0)
		return rpm / m_torqueCurve[1][0] * (m_torqueCurve[1][1] - m_torqueCurve[0][1]) + m_torqueCurve[0][1];
	if (i >= last - 1)
	{
		return (rpm - m_torqueCurve[last - 1][0]) / (m_torqueCurve[last][0] - m_torqueCurve[last - 1][0])
			* (m_torqueCurve[last][1] - m_torqueCurve[last - 1][1]) + m_torqueCurve[last - 1][1];
	}
	float t = (rpm - m_torqueCurve[i][0]) / (m_torqueCurve[i + 1][0] - m_torqueCurve[i][0]);
	float t2 = t * t;
	float t3 = t2 * t;
	float p0 = m_torqueCurve[i - 1][1];
	float p1 = m_torqueCurve[i][1];
	float p2 = m_torqueCurve[i + 1][1];
	float p3 = m_torqueCurve[i + 2][1];
	return (-0.5f * p0 + 1.5f * p1 - 1.5f * p2 + 0.5f * p3) * t3
		+ (p0 - 2.5f * p1 + 2.0f * p2 - 0.5f * p3) * t2
		+ (-0.5f * p0 + 0.5f * p2) * t
		+ p1;
}

// FUNCTION: FLATOUT 0x00431e80
// name: inferred - slot 2 of every drivetrain vtable, writes the torque at +0x34
void Engine::CalculateTorque()
{
	m_torque = GetEngineSpeed(m_rpm) * (1.0f - (1.0f - m_health) * 0.1f) * m_torqueMax * m_unkFC
		- (1.0f - m_unkFC) * m_friction * m_rpm;
}

// FUNCTION: FLATOUT 0x00431ed0
// name: community - nya-common-fo1 slot 4 "Process(float)", re-checked: integrates the angular velocity
void Engine::Process(float time)
{
	m_angularVelocity += m_angularAcceleration * time;
	m_rpm = m_angularVelocity * 9.5492964f;
	if (m_rpm < m_zeroPowerRpm)
	{
		m_rpm = m_zeroPowerRpm;
		m_angularVelocity = m_rpm * 0.10471976f;
	}
}

// FUNCTION: FLATOUT 0x00431f80
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk431F80(int a, int b)
{
	if (g_unk68BEA0.IsRegistered())
	{
		ProtectedFunction function = g_unk68BEA0.m_function;
		__int64 context = g_unk68BEA0.m_context;
		Arguments431F80 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432340(a, b);
}

// FUNCTION: FLATOUT 0x00432060
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk432060(int a, int b)
{
	if (g_unk68E300.IsRegistered())
	{
		ProtectedFunction function = g_unk68E300.m_function;
		__int64 context = g_unk68E300.m_context;
		Arguments432060 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432650(a, b);
}

// FUNCTION: FLATOUT 0x00432140
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk432140(int a, int b)
{
	if (g_unk68BEA0.IsRegistered())
	{
		ProtectedFunction function = g_unk68BEA0.m_function;
		__int64 context = g_unk68BEA0.m_context;
		Arguments432140 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432AA0(a, b);
}

// FUNCTION: FLATOUT 0x004321b0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4321B0(int a, int b)
{
	if (g_unk68E300.IsRegistered())
	{
		ProtectedFunction function = g_unk68E300.m_function;
		__int64 context = g_unk68E300.m_context;
		Arguments4321B0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432C20(a, b);
}

// FUNCTION: FLATOUT 0x00432740
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk432740(int a, int b)
{
	if (g_unk68BEA0.IsRegistered())
	{
		ProtectedFunction function = g_unk68BEA0.m_function;
		__int64 context = g_unk68BEA0.m_context;
		Arguments432740 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432DA0(a, b);
}

// FUNCTION: FLATOUT 0x004327b0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4327B0(int a, int b)
{
	if (g_unk68E300.IsRegistered())
	{
		ProtectedFunction function = g_unk68E300.m_function;
		__int64 context = g_unk68E300.m_context;
		Arguments4327B0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk447590(a, b);
}

// FUNCTION: FLATOUT 0x00432820
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk432820(int a, int b)
{
	if (g_unk68BEA0.IsRegistered())
	{
		ProtectedFunction function = g_unk68BEA0.m_function;
		__int64 context = g_unk68BEA0.m_context;
		Arguments432820 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432FB0(a, b);
}
