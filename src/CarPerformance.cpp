// File name: inferred (functions 0x430670..0x431280 in address order).
#include "Drivetrain.h"

// FUNCTION: FLATOUT 0x00430670
// name: inferred - slot 1 of every drivetrain vtable, clears the motion state
void Differential::Reset()
{
	DrivetrainPart::Reset();
	m_unk44 = 0;
}

// FUNCTION: FLATOUT 0x00430cf0
// name: community - nya-common-fo1 slot 4 "Process(float)", re-checked: integrates the angular velocity
void Differential::Process(float time)
{
	if (!m_unk48)
	{
		m_angularVelocity += m_angularAcceleration * time;
		m_children[0]->m_angularVelocity = m_angularVelocity;
		m_children[1]->m_angularVelocity = m_angularVelocity;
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
	m_engine.m_children[0] = &m_gearbox;
	m_gearbox.m_parent = &m_engine;
	m_gearbox.m_performance = this;
	m_gearbox.m_children[0] = &m_differential;
	m_differential.m_parent = &m_gearbox;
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
