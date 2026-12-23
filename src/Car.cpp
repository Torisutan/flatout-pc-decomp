// File name: inferred, see Car.h.
#include "Car.h"
#include "Settings.h"

// FUNCTION: FLATOUT 0x00418120
// name: inferred - before each update: limits the inputs, takes over the time step and keeps the old speed
void Car::Unk418120(int a, int timeStep)
{
	if (m_throttle < 0.0f)
		m_throttle = 0.0f;
	if (m_throttle > 1.0f)
		m_throttle = 1.0f;
	if (m_brake < 0.0f)
		m_brake = 0.0f;
	if (m_brake > 1.0f)
		m_brake = 1.0f;
	if (m_unk12B4 < 0.0f)
		m_unk12B4 = 0.0f;
	if (m_unk12B4 > 1.0f)
		m_unk12B4 = 1.0f;
	if (m_steering < -1.0f)
		m_steering = -1.0f;
	if (m_steering > 1.0f)
		m_steering = 1.0f;
	if (m_unk3790)
		m_unk3794 += timeStep;
	if (m_unk3798)
	{
		m_unk379C += timeStep;
		m_unk37A0 = g_settings.m_unk38;
	}
	m_unk37BC = a;
	m_unk37C8 = a;
	m_timeStep = timeStep;
	m_timeStepSeconds = timeStep * 0.001f;
	m_previousSpeed = m_body.m_speed;
	m_unk4FD8 = m_unk4FD4;
}

// FUNCTION: FLATOUT 0x0041b9d0
// name: inferred - callback that 0x41d6a0 stores at Car+0x2F8, counts the objects by their number at +0x174
void CountCarContact(const CarContactObject *object, Car *car)
{
	unsigned int type = object->m_unk174;
	if (type < 10 && car->m_player->m_unk328 == 1)
		car->m_unk0[type]++;
}
