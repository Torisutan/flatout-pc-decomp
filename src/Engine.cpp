// File name: inferred (functions 0x4312e0..0x431ed0 in address order).
#include "AIDriver.h"
#include "Car.h"
#include "Game.h"
#include "Inventory.h"
#include "Protection.h"
#include "ScriptHost.h"
#include "Spline.h"

int g_unk68B6B8[23] = { 0x69241641, 0, 4, 7, 8, 21, 1, 0x3F800000, 0x1400000, 0, 6, 4, 1, 1, 2, 3, 4, 5, 6, 7, 8, 0, 0x73872468 };
float g_unk6954F0[6] = { 1.5f, 2.0f, 1.0f, 2.0f, 1.0f, 2.0f };

// FUNCTION: FLATOUT 0x004312e0
// name: community - nya-common-fo1 "Engine", re-checked: constructor, stores the vtable 0x65ea68, called from 0x430d30
Engine::Engine()
{
	m_nitro = 0.0f;
	float *values = g_unk6954F0;
	int number = Unk432060(0x80293B08, Unk4321B0(4, 4));
	int place = Unk431F10(0xA469F7F4, Unk432140((int)values, (int)values));
	int value = *(int *)Unk432740(place, place);
	value = Unk432140(value, value);
	if (Unk431F80(value, 0xD4BCB0BC) != 0x633CB0BC)
	{
		ProtectedRequest request;
		request.m_unk0 = g_unk68B6B8;
		request.m_unk4 = (int **)&values;
		Unk4320D0(0x7CF4E87E, Unk432820((int)&request, (int)&request));
		number = Unk431FF0(number, Unk4321B0((int)values, (int)values));
		int *result = (int *)Unk4327B0(number, number);
		*(float *)Unk432740(place, place) = 2.0f;
		Unk432140(*result, *result);
		Unk4320D0(0x7EB76872, Unk432820(8, 8));
		Unk4320D0(0xE17C10B0, Unk432820(4, 4));
		value = *(int *)Unk4327B0(number, number);
		value = Unk4321B0(value, value);
		int *highest = (int *)Unk432740(place, place);
		*highest = Unk4327B0(value, value);
	}
	m_unkFC = 0.0f;
	m_mass = 0.0f;
	m_unk118 = 0.0f;
	m_rpm = 0.0f;
	m_health = 1.0f;
	m_unk124 = 1.0f;
	m_unk128 = 1.0f;
	m_maxNitro = g_unk6954F0[2];
	m_idleRpm = 1200.0f;
	m_friction = 0.015f;
}

// FUNCTION: FLATOUT 0x004314b0
// name: inferred - reads the values of the car's engine from the script database
void Engine::Load()
{
	static char pointName[] = "Torque00";	// 0x006954e4
	lua_State *state = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(state);
	Car *car = m_performance->m_car;
	Equipment *equipment = FindEquipment(g_playerInventory->GetEquipmentList(car->m_player->m_index), "Car", "Engine");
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
	for (int i = 0; i < 20; i++)
	{
		pointName[6] = '0' + i / 10;
		pointName[7] = '0' + i % 10;
		Vector2 point = table.GetVector2(pointName);
		m_torqueCurve[i][0] = point.x;
		m_torqueCurve[i][1] = point.y;
	}
	m_exhaustPeakRpm = table.GetFloat("ExhaustPeakRpm");
	float drag = -m_idleRpm * m_friction;
	float idleTorque = GetEngineSpeed(m_idleRpm) * m_torqueMax;
	m_unk100 = drag * (-1.0f / (idleTorque - drag));
	m_unk104 = 1.0f - m_unk100;

	if (car->m_player->m_unk328 == 4)
	{
		LuaValue best = LuaValue(state, LUA_GLOBALSINDEX)[equipment->GetRootTable()][equipment->GetTypeTable()][equipment->GetName()]["MaxSettings"];
		float bestTorque = best.GetFloat("TorqueMax");
		float bestTurbo = best.GetFloat("TurboAcceleration");
		int level = g_game->GetAIUpgradeLevel();
		LuaValue upgrades = LuaValue(state, LUA_GLOBALSINDEX)["AIUpgrades"][level];
		int driver = static_cast<AIDriver *>(car->m_player)->m_unk668;
		float torqueShare = upgrades["TorqueMax"][driver].ToFloat();
		float turboShare = upgrades["TurboAcceleration"][driver].ToFloat();
		if (g_game->m_eventType == EVENTTYPE_DERBY)
		{
			if (torqueShare < 0.5f)
				torqueShare = 0.5f;
			if (turboShare < 0.5f)
				turboShare = 0.5f;
		}
		else if (!g_game->m_careerMode)
		{
			torqueShare = 0.0f;
			turboShare = 0.0f;
		}
		m_torqueMax = (1.0f - torqueShare) * m_torqueMax + bestTorque * torqueShare;
		m_turbo = (1.0f - turboShare) * m_turbo + bestTurbo * turboShare;
	}
	else if (g_game->m_eventType == EVENTTYPE_DERBY)
	{
		LuaValue best = LuaValue(state, LUA_GLOBALSINDEX)[equipment->GetRootTable()][equipment->GetTypeTable()][equipment->GetName()]["MaxSettings"];
		float bestTorque = best.GetFloat("TorqueMax");
		float bestTurbo = best.GetFloat("TurboAcceleration");
		m_torqueMax += (bestTorque - m_torqueMax) * 0.5f;
		m_turbo += (bestTurbo - m_turbo) * 0.5f;
	}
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
	{
		float t = rpm / m_torqueCurve[1][0];
		return t * (m_torqueCurve[1][1] - m_torqueCurve[0][1]) + m_torqueCurve[0][1];
	}
	if (i >= last - 1)
	{
		float t = (rpm - m_torqueCurve[last - 1][0]) / (m_torqueCurve[last][0] - m_torqueCurve[last - 1][0]);
		return t * (m_torqueCurve[last][1] - m_torqueCurve[last - 1][1]) + m_torqueCurve[last - 1][1];
	}
	float t = (rpm - m_torqueCurve[i][0]) / (m_torqueCurve[i + 1][0] - m_torqueCurve[i][0]);
	CurveTime time;
	time.m_time = t;
	time.m_square = t * t;
	time.m_cube = time.m_square * t;
	return CatmullRom(m_torqueCurve[i - 1][1], m_torqueCurve[i][1], m_torqueCurve[i + 1][1], m_torqueCurve[i + 2][1], time);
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

// FUNCTION: FLATOUT 0x00431f10
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk431F10(int a, int b)
{
	if (g_unk68BE68.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68BE68.m_object.m_function;
		__int64 context = g_unk68BE68.m_object.m_context;
		Arguments431F10 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4201F0(a, b);
}

// FUNCTION: FLATOUT 0x00431f80
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk431F80(int a, int b)
{
	if (g_unk68BE68.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68BE68.m_object.m_function;
		__int64 context = g_unk68BE68.m_object.m_context;
		Arguments431F80 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432340(a, b);
}

// FUNCTION: FLATOUT 0x00431ff0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk431FF0(int a, int b)
{
	if (g_unk68E2C8.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68E2C8.m_object.m_function;
		__int64 context = g_unk68E2C8.m_object.m_context;
		Arguments431FF0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4324D0(a, b);
}

// FUNCTION: FLATOUT 0x00432060
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk432060(int a, int b)
{
	if (g_unk68E2C8.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68E2C8.m_object.m_function;
		__int64 context = g_unk68E2C8.m_object.m_context;
		Arguments432060 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432650(a, b);
}

// FUNCTION: FLATOUT 0x004320d0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4320D0(int a, int b)
{
	if (g_unk68BE68.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68BE68.m_object.m_function;
		__int64 context = g_unk68BE68.m_object.m_context;
		Arguments4320D0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432920(a, b);
}

// FUNCTION: FLATOUT 0x00432140
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk432140(int a, int b)
{
	if (g_unk68BE68.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68BE68.m_object.m_function;
		__int64 context = g_unk68BE68.m_object.m_context;
		Arguments432140 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432AA0(a, b);
}

// FUNCTION: FLATOUT 0x004321b0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4321B0(int a, int b)
{
	if (g_unk68E2C8.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68E2C8.m_object.m_function;
		__int64 context = g_unk68E2C8.m_object.m_context;
		Arguments4321B0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432C20(a, b);
}

unsigned int g_unk6954C4[4] = { 0xD1A11A8C, 0x529DFB4C, 0x3B37C80C, 0x787A1FCC };	// 0x006954c4
unsigned int g_unk6954D4[4] = { 0x912D12C8, 0x1A35AB08, 0x3BBFC048, 0x745E5F88 };	// 0x006954d4
// FUNCTION: FLATOUT 0x00432220
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores esp itself, not the address of a variable, which would take a lea, right behind a 0 in the same place
Arguments431F10::Arguments431F10(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, esp
	}
	PackArguments(m_unk0, g_unk6954C4, g_unk6954D4, 0x14AC5245, 0x14AC5241, 0x40281AC6, a, b, place);
}

unsigned int g_unk695484[4] = { 0xDCC4967F, 0x39593DFF, 0x2324A0BF, 0x758D88FF };	// 0x00695484
unsigned int g_unk695494[4] = { 0xCC48C67F, 0x71D56DFF, 0x6720F8BF, 0x618590FF };	// 0x00695494
// FUNCTION: FLATOUT 0x00432440
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores esp itself, not the address of a variable, which would take a lea, right behind a 0 in the same place
Arguments431FF0::Arguments431FF0(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, esp
	}
	PackArguments(m_unk0, g_unk695484, g_unk695494, 0x080C1001, 0x080C1005, 0x442C5242, a, b, place);
}

// FUNCTION: FLATOUT 0x00432740
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk432740(int a, int b)
{
	if (g_unk68BE68.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68BE68.m_object.m_function;
		__int64 context = g_unk68BE68.m_object.m_context;
		Arguments432740 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432DA0(a, b);
}

// FUNCTION: FLATOUT 0x004327b0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4327B0(int a, int b)
{
	if (g_unk68E2C8.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68E2C8.m_object.m_function;
		__int64 context = g_unk68E2C8.m_object.m_context;
		Arguments4327B0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk447590(a, b);
}

// FUNCTION: FLATOUT 0x00432820
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk432820(int a, int b)
{
	if (g_unk68BE68.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68BE68.m_object.m_function;
		__int64 context = g_unk68BE68.m_object.m_context;
		Arguments432820 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432FB0(a, b);
}

unsigned int g_unk695444[4] = { 0x4523FC0C, 0x871FE54C, 0xD7B81D8C, 0x91A730CC };	// 0x00695444
unsigned int g_unk695454[4] = { 0x0D03EC48, 0x9BBFE508, 0xC7345DC8, 0x99273888 };	// 0x00695454
// FUNCTION: FLATOUT 0x00432890
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores esp itself, not the address of a variable, which would take a lea, right behind a 0 in the same place
Arguments4320D0::Arguments4320D0(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, esp
	}
	PackArguments(m_unk0, g_unk695444, g_unk695454, 0x14AC5245, 0x14AC5241, 0x14A40AD2, a, b, place);
}
