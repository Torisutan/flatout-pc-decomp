// File name: inferred (functions 0x430670..0x431280 in address order).
#include <math.h>
#include "Car.h"
#include "Inventory.h"
#include "Player.h"
#include "ScriptHost.h"

// FUNCTION: FLATOUT 0x00430670
// name: inferred - slot 1 of every drivetrain vtable, clears the motion state
void Differential::Reset()
{
	DrivetrainPart::Reset();
	m_unk44 = 0;
}

// FUNCTION: FLATOUT 0x00430680
// name: inferred - reads the values of the differential from the script tables of the car's engine and gearbox
void Differential::Load()
{
	lua_State *state = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(state);
	Car *car = m_performance->m_car;
	Equipment *equipment = FindEquipment(g_playerInventory->GetEquipmentList(car->m_player->m_index), "Car", "Engine");
	LuaValue table = LuaValue(state, LUA_GLOBALSINDEX)[equipment->GetRootTable()][equipment->GetTypeTable()][equipment->GetName()][g_playerInventory->GetSettingsTable()];
	float inertia = table.GetFloat("InertiaDriveShaft");
	table.GetFloat("DifferentialLock");
	Equipment *gearbox = FindEquipment(g_playerInventory->GetEquipmentList(car->m_player->m_index), "Car", "Gearbox");
	LuaValue gearboxTable = LuaValue(state, LUA_GLOBALSINDEX)[gearbox->GetRootTable()][gearbox->GetTypeTable()][gearbox->GetName()][g_playerInventory->GetSettingsTable()];
	SetRatio(gearboxTable.GetFloat("EndRatio"));
	SetInertia(inertia);
	m_unk40 = 100.0f;
}

// FUNCTION: FLATOUT 0x004309f0
// name: inferred - gives the torque to both wheels, a wheel can stand still while its brake is stronger
void Differential::CalculateAcceleration(float torque, float inertia)
{
	DrivetrainPart *left = GetChild(0);
	DrivetrainPart *right = GetChild(1);
	float inertias[2] = { left->m_inertia, right->m_inertia };
	float leftFactor = 1.0f;
	float rightFactor = 1.0f;
	CarWheel *leftWheel = static_cast<CarWheel *>(GetChild(0));
	CarWheel *rightWheel = static_cast<CarWheel *>(GetChild(1));
	float leftValue = leftWheel->m_unk1CC;
	float rightValue = rightWheel->m_unk1CC;
	if (leftValue < 2.0f)
		leftFactor = leftValue * 0.45f + 0.1f;
	if (rightValue < 2.0f)
		rightFactor = rightValue * 0.45f + 0.1f;
	float torques[2] = { left->m_unk38 * leftFactor, right->m_unk38 * rightFactor };
	float brakes[2] = { left->m_unk3C, right->m_unk3C };
	float wheelInertia = inertias[1] + inertias[0];
	float totalInertia = wheelInertia + inertia;
	if (!m_unk48)
	{
		m_unk44 = 0;
		float needed = m_angularVelocity / g_scene->m_physics->m_seconds * totalInertia + torques[1] + torques[0] + torque;
		float leftHold = fabsf(brakes[0]);
		float rightHold = fabsf(brakes[1]);
		if (leftHold + rightHold > fabsf(needed))
		{
			float part = -(needed / (leftHold + rightHold));
			leftHold *= part;
			rightHold *= part;
		}
		else if (needed > 0.0f)
		{
			leftHold = -leftHold;
			rightHold = -rightHold;
		}
		m_acceleration = ((rightHold + torques[1]) + (leftHold + torques[0]) + torque) / totalInertia;
		m_wheelAcceleration[0] = m_acceleration;
		m_wheelAcceleration[1] = m_acceleration;
		return;
	}
	float coupling = (left->m_angularVelocity - right->m_angularVelocity) * m_unk40;
	float leftSum;
	float rightSum;
	switch (m_unk44)
	{
	case 0:
		leftSum = torques[0] + brakes[0];
		rightSum = torques[1] + brakes[1];
		break;
	case 1:
		rightSum = torques[1] + brakes[1];
		leftSum = (rightSum * inertia - inertias[1] * torque * 2.0f - (inertias[1] * 2.0f + inertia) * coupling) / (inertias[1] * 4.0f + inertia);
		if (fabsf(leftSum - torques[0]) > fabsf(brakes[0]))
			m_unk44 = 0;
		break;
	case 2:
		leftSum = torques[0] + brakes[0];
		rightSum = (leftSum * inertia - inertias[0] * torque * 2.0f - (inertias[0] * 2.0f + inertia) * coupling) / (inertias[0] * 4.0f + inertia);
		if (fabsf(rightSum - torques[1]) > fabsf(brakes[1]))
			m_unk44 = 0;
		break;
	case 3:
		coupling = 0.0f;
		leftSum = torque * -0.5f;
		rightSum = leftSum;
		if (fabsf(leftSum - torques[0]) > fabsf(brakes[0]))
			m_unk44 = 2;
		if (fabsf(rightSum - torques[1]) > fabsf(brakes[1]))
			m_unk44 ^= 2;
		break;
	}
	float difference = (rightSum - leftSum + coupling) / wheelInertia;
	m_acceleration = (rightSum + leftSum + torque) / totalInertia;
	m_wheelAcceleration[0] = m_acceleration - difference;
	m_wheelAcceleration[1] = m_acceleration + difference;
}

// FUNCTION: FLATOUT 0x00430cf0
// name: community - nya-common-fo1 slot 4 "Process(float)", re-checked: integrates the angular velocity
void Differential::Process(float time)
{
	if (!m_unk48)
	{
		m_angularVelocity += m_angularAcceleration * time;
		for (int i = 0; i < 2; i++)
			m_children[i]->m_angularVelocity = m_angularVelocity;
	}
	else
	{
		m_angularVelocity = (m_children[0]->m_angularVelocity + m_children[1]->m_angularVelocity) * 0.5f;
	}
}

// FUNCTION: FLATOUT 0x00430d30
// name: community - nya-common-fo1 "CarPerformance", re-checked: constructor, called from the Car constructor 0x41c1d0
CarPerformance::CarPerformance()
{
	m_root = &m_engine;
	m_car = 0;
	m_engine.m_performance = this;
	m_engine.SetChild(0, &m_gearbox);
	m_gearbox.m_performance = this;
	m_gearbox.SetChild(0, &m_differential);
	m_differential.m_performance = this;
	m_clutchLocked = 1;
	m_unk264 = 500.0f;
}

// FUNCTION: FLATOUT 0x00430e10
// name: inferred - resets all three parts, called from Car::Reset 0x41ab90
void CarPerformance::Reset()
{
	m_engine.Reset();
	m_gearbox.Reset();
	m_differential.Reset();
	UpdateRatios();
	m_clutchLocked = 1;
	m_unk25C = 0.0f;
	m_unk260 = 0.0f;
	m_unk268 = m_unk264 * m_unk260;
}

// FUNCTION: FLATOUT 0x00430e70
// name: inferred - recalculates total ratio and inertia of the part tree
void CarPerformance::UpdateRatios()
{
	DrivetrainPart *root = m_root;
	root->UpdateTotalRatio();
	root->UpdateTotalInertia();
	m_engineInertia = m_engine.m_inertia;
	m_gearboxInertia = m_gearbox.m_totalInertia;
	m_inertiaSum = m_engineInertia + m_gearboxInertia;
}

// FUNCTION: FLATOUT 0x00430ee0
// name: inferred - throttle, clutch and torque, then the acceleration of all parts from the differential up to the engine
void CarPerformance::CalculateTorque()
{
	float limit = 1.0f;
	float amount = 1.0f;
	float rpm = m_engine.m_rpm;
	float idleRpm = m_engine.m_idleRpm;
	float zeroPowerRpm = m_engine.m_zeroPowerRpm;
	if (rpm < idleRpm)
	{
		limit = (rpm - zeroPowerRpm) / (idleRpm - zeroPowerRpm);
		if (limit < 0.0f)
			limit = 0.0f;
		if (m_car->m_throttle <= 0.001f)
			amount = 0.0f;
	}
	float clutch = m_gearbox.m_clutchState == 0 ? 1.0f : m_gearbox.GetClutch();
	if (clutch < amount)
		amount = clutch;
	m_unk25C = amount;
	float cube = amount * amount * amount;
	m_unk260 = cube * 0.7f + amount * 0.3f;
	m_unk268 = m_unk260 * m_unk264;
	if (!m_gearbox.m_gear)
	{
		m_clutchLocked = 0;
		m_unk268 = 0.0f;
		m_unk25C = 0.0f;
	}
	DrivetrainPart *root = m_root;
	root->CollectTorque();
	if (!m_clutchLocked)
	{
		if (m_gearbox.m_angularVelocity * m_gearbox.m_ratio < m_engine.m_angularVelocity)
			m_unk26C = m_unk268;
		else
			m_unk26C = -m_unk268;
	}
	float torque = m_clutchLocked ? root->m_torque : m_unk26C;
	if (m_clutchLocked)
	{
		m_differential.CalculateAcceleration(torque * root->m_totalRatio, root->m_totalInertia);
		float acceleration = m_differential.m_acceleration;
		for (DrivetrainPart *part = &m_differential; part; part = part->m_parent)
		{
			part->m_angularAcceleration = acceleration;
			acceleration *= part->m_ratio;
		}
	}
	else
	{
		m_differential.CalculateAcceleration(torque * root->m_totalRatio, m_differential.m_totalInertia);
		float acceleration = m_differential.m_acceleration;
		m_engine.m_angularAcceleration = (m_engine.m_torque - limit * m_unk26C) / m_engine.m_inertia;
		for (DrivetrainPart *part = &m_differential; part != &m_engine; part = part->m_parent)
		{
			part->m_angularAcceleration = acceleration;
			acceleration *= part->m_ratio;
		}
	}
}

// FUNCTION: FLATOUT 0x004310e0
// name: inferred - moves the three parts and lets the clutch lock when both sides turn equally fast
void CarPerformance::Process(float time)
{
	float speed = m_gearbox.m_angularVelocity * m_gearbox.m_ratio;
	float before = m_engine.m_angularVelocity - speed;
	if (m_clutchLocked && fabsf(before) > 2.0f)
		m_clutchLocked = 0;
	DrivetrainPart *part = &m_engine;
	part->Process(time);
	part = &m_gearbox;
	part->Process(time);
	part = &m_differential;
	part->Process(time);
	m_gearbox.m_angularVelocity = m_differential.m_angularVelocity * m_differential.m_ratio;
	if (!m_clutchLocked)
	{
		speed = m_gearbox.m_angularVelocity * m_gearbox.m_ratio;
		float after = m_engine.m_angularVelocity - speed;
		if (fabsf(after) < 0.001f || before > 0.0f && after < 0.0f || before < 0.0f && after > 0.0f)
		{
			m_clutchLocked = 1;
			m_engine.m_angularVelocity = speed;
		}
	}
}
