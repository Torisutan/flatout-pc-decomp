// File name: inferred (functions 0x433880..0x433a80 in address order).
#include "Drivetrain.h"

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
	// Incomplete: retail ends with a call of 0x40fdf0 on the car's member at +0x37F8.
	if (m_gear != gear)
	{
		m_gear = gear;
		SetInertia(m_gearInertias[gear + 1]);
		SetRatio(m_gearRatios[gear + 1]);
		m_performance->UpdateRatios();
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
