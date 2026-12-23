// File name: inferred (functions 0x433880..0x433a80 in address order).
#include "Car.h"
#include "Inventory.h"
#include "ScriptHost.h"

// FUNCTION: FLATOUT 0x00433220
// name: inferred - reads the values of the car's gearbox from the script database
void Gearbox::Load()
{
	lua_State *state = g_scriptHost->m_lua->m_state;
	int top = lua_gettop(state);
	Equipment *equipment = FindEquipment(g_playerInventory->GetEquipmentList(m_performance->m_car->m_player->m_index), "Car", "Gearbox");
	LuaValue table = LuaValue(state, LUA_GLOBALSINDEX)[equipment->GetRootTable()][equipment->GetTypeTable()][equipment->GetName()][g_playerInventory->GetSettingsTable()];
	m_numGears = table.GetInt("NumGears");
	m_gearRatios[0] = table.GetVector3("GearRRatio").y;
	m_gearRatios[1] = table.GetVector3("Gear1Ratio").y;
	m_gearRatios[2] = table.GetVector3("Gear1Ratio").y;
	m_gearRatios[3] = table.GetVector3("Gear2Ratio").y;
	m_gearRatios[4] = table.GetVector3("Gear3Ratio").y;
	m_gearRatios[5] = table.GetVector3("Gear4Ratio").y;
	m_gearRatios[6] = table.GetVector3("Gear5Ratio").y;
	m_gearRatios[7] = table.GetVector3("Gear6Ratio").y;
	m_gearInertias[0] = table.GetFloat("GearRInertia");
	m_gearInertias[1] = table.GetFloat("Gear1Inertia");
	m_gearInertias[2] = table.GetFloat("Gear1Inertia");
	m_gearInertias[3] = table.GetFloat("Gear2Inertia");
	m_gearInertias[4] = table.GetFloat("Gear3Inertia");
	m_gearInertias[5] = table.GetFloat("Gear4Inertia");
	m_gearInertias[6] = table.GetFloat("Gear5Inertia");
	m_gearInertias[7] = table.GetFloat("Gear6Inertia");
	m_clutchEngageTime = table.GetFloat("ClutchEngageTime");
	m_clutchReleaseTime = table.GetFloat("ClutchReleaseTime");
	m_performance->m_unk264 = table.GetFloat("ClutchTorque");
	lua_settop(state, top);
}

// FUNCTION: FLATOUT 0x00433700
// name: inferred - finds the speeds from which the next gear pulls better, and the rpm with the best torque
void Gearbox::CalculateShiftSpeeds(float wheelRadius)
{
	float differentialRatio = m_performance->m_differential.m_ratio;
	float scale = 60.0f / (wheelRadius * 6.28318548f);
	int gear = 1;
	for (int i = 10; i < 400; i++)
	{
		float speed = (float)i;
		float metersPerSecond = speed * (1.0f / 3.6f);
		float rpm = metersPerSecond * scale;
		float next = m_performance->m_engine.GetTorque(rpm * m_gearRatios[gear + 2] * differentialRatio) * m_gearRatios[gear + 2] * differentialRatio;
		float current = m_performance->m_engine.GetTorque(rpm * m_gearRatios[gear + 1] * differentialRatio) * m_gearRatios[gear + 1] * differentialRatio;
		if (next > current)
		{
			m_unk98[gear + 1] = speed;
			gear++;
			if (gear == m_numGears)
				break;
		}
	}
	int bestRpm = 2000;
	float bestTorque = 0.0f;
	for (int rpm = 2000; rpm < 10000; rpm += 100)
	{
		float torque = m_performance->m_engine.GetTorque((float)rpm);
		if (torque >= bestTorque)
		{
			bestTorque = torque;
			bestRpm = rpm;
		}
	}
	m_unk98[1] = (float)bestRpm;
}

// FUNCTION: FLATOUT 0x00433880
// name: inferred - gear that fits the speed of the car, first gear only when the engine turns fast enough
int Gearbox::GetGearForSpeed() const
{
	float speed = m_performance->m_car->m_body.GetForwardSpeed();
	if (speed < 0.0f)
		speed = 0.0f;
	int gear = m_nextGear;
	if (gear == -1)
		gear = 1;
	else if (gear == 0)
		return m_performance->m_engine.m_rpm > m_unk98[1] ? 1 : 0;
	speed *= 3.6f;
	while (gear > 1)
	{
		if (gear != m_numGears && speed > m_unk98[gear + 1])
			break;
		if (m_unk98[gear] - 10.0f < speed)
			break;
		gear--;
	}
	while (gear < m_numGears)
	{
		if (speed < m_unk98[gear + 1])
			break;
		gear++;
	}
	return gear;
}

// FUNCTION: FLATOUT 0x00433970
// name: inferred - slot 1 of every drivetrain vtable, back to neutral
void Gearbox::Reset()
{
	DrivetrainPart::Reset();
	m_gear = 0;
	m_nextGear = 0;
	m_clutchState = 0;
	SetInertia(m_gearInertias[m_gear + 1]);
	SetRatio(m_gearRatios[m_gear + 1]);
	m_performance->UpdateRatios();
}

// FUNCTION: FLATOUT 0x004339c0
// name: inferred - makes the given gear current and takes over its ratio and inertia
void Gearbox::ChangeToGear(int gear)
{
	if (gear != m_gear)
	{
		m_gear = gear;
		SetInertia(m_gearInertias[gear + 1]);
		SetRatio(m_gearRatios[gear + 1]);
		m_performance->UpdateRatios();
		m_performance->m_car->m_engineSound.PlayGearSound();
	}
}

// FUNCTION: FLATOUT 0x00433a10
// name: community - nya-common-fo1 "ShiftGear", re-checked: starts a gear change when the gear exists
void Gearbox::ShiftGear(int gear)
{
	if (gear >= -1 && gear <= m_numGears && gear != m_nextGear)
	{
		m_nextGear = gear;
		switch (m_clutchState)
		{
		case 3:
			m_clutchState = 1;
			m_clutchTimer = (1.0f - m_clutchTimer / m_clutchEngageTime) * m_clutchReleaseTime;
			break;
		case 0:
			m_clutchTimer = 0.0f;
			m_clutchState = 1;
			if (m_gear == 0)
			{
				ChangeToGear(gear);
				m_clutchTimer = m_clutchReleaseTime;
				m_clutchState = 3;
			}
			break;
		}
	}
}

// FUNCTION: FLATOUT 0x00433a80
// name: community - nya-common-fo1 slot 4 "Process(float)", re-checked: integrates the angular velocity and runs the clutch timer
void Gearbox::Process(float time)
{
	m_angularVelocity += m_angularAcceleration * time;
	if (m_clutchState)
	{
		m_clutchTimer += time;
		switch (m_clutchState)
		{
		case 1:
			if (m_clutchTimer >= m_clutchReleaseTime)
			{
				ChangeToGear(m_nextGear);
				m_clutchState = 3;
			}
			break;
		case 3:
			if (m_clutchTimer >= m_clutchReleaseTime + m_clutchEngageTime)
				m_clutchState = 0;
			break;
		}
	}
}
