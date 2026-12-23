// A driver in the race, human or computer.
// File name: inferred (functions 0x447680..0x44a5f0).
#include "Car.h"
#include "Player.h"

float g_unk6B0EC8;
float g_unk6B0ECC;
float g_unk6B0ED0;
float g_unk6B0ED4;
float g_unk6B0ED8;

// FUNCTION: FLATOUT 0x00447680
// name: inferred - constructor, stores the vtable 0x660598
Player::Player(int index) : m_unk36C(0xFFF0BDC1)
{
	m_unk4B0 = 0;
	m_unk4B8 = 0.0f;
	Unk4478a0();
	m_index = index;
	m_unk328 = 1;
}

// FUNCTION: FLATOUT 0x00447770
// name: inferred - destructor
// INSTANCE: FLATOUT 0x00447750 ??_GPlayer@@UAEPAXI@Z
Player::~Player()
{
	delete m_car;
}

// FUNCTION: FLATOUT 0x004478a0
// name: inferred - sets most members to 0, called by the constructor
void Player::Unk4478a0()
{
	m_unk2D0 = 0;
	m_unk2D4 = 1;
	m_unk328 = 0;
	m_index = 0;
	m_car = NULL;
	m_unk2C4 = 0;
	m_unk2C8 = 0;
	m_unk2B4 = 1;
	m_unk2B8 = 0;
	m_unk2BC = 0;
	m_unk320 = 1;
	m_unk31C = 0;
	m_unk474.x = 0.0f;
	m_unk474.y = 0.0f;
	m_unk474.z = 0.0f;
	m_unk470 = 0;
	m_unk4A0 = 0;
	Unk449c40();
	m_unk32C = 1;
	m_unk2B0 = 0;
	m_unk338 = 0;
	m_unk33C = 0;
	m_unk340 = 0;
	m_trackPosition.m_section = NULL;
	m_trackPosition.m_unk4 = 0;
	m_trackPosition.m_unk8 = NULL;
	m_unk3D8 = 0;
	m_unk348 = 0;
	m_unk34C = 0;
	m_unk374 = 0;
	m_unk378 = 0;
	m_unk37C = 0.0f;
	m_unk384 = 0;
	m_unk334 = 0;
	m_unk20 = NULL;
	m_unk24 = NULL;
	m_unk2CC = false;
	m_unk2CD = false;
	m_unk330 = 0;
	m_unk4C0 = 0.0f;
}

// FUNCTION: FLATOUT 0x00447b20
// name: inferred - gives back the car, the parts and the pictures; the destructor of the race calls it for every driver
void Player::Free()
{
	delete m_car;
	m_car = NULL;
	for (int i = 0; i < (int)m_unk10.GetCount(); i++)
		delete m_unk10[i];
	FreePictures();
	if (m_unk320)
		delete m_unk4B4;
}

// FUNCTION: FLATOUT 0x00448f90
// name: inferred - adds a part of the nitro maximum to the nitro of the car
void Player::AddNitro(float amount)
{
	Car *car = m_car;
	float highest = car->m_performance.m_engine.m_maxNitro;
	amount = amount * highest + car->m_performance.m_engine.m_nitro;
	if (amount > highest)
		car->m_performance.m_engine.m_nitro = highest;
	else if (amount < 0.0f)
		car->m_performance.m_engine.m_nitro = 0.0f;
	else
		car->m_performance.m_engine.m_nitro = amount;
}

// FUNCTION: FLATOUT 0x00449c40
// name: inferred - called by 0x4478a0
void Player::Unk449c40()
{
	m_unk454.x = 0.0f;
	m_unk454.y = 0.0f;
	m_unk454.z = 0.0f;
	m_unk460.x = 0.0f;
	m_unk460.y = 0.0f;
	m_unk460.z = 0.0f;
	m_unk488.x = 0.0f;
	m_unk488.y = 0.0f;
	m_unk488.z = 0.0f;
	m_unk494.x = 0.0f;
	m_unk494.y = 0.0f;
	m_unk494.z = 0.0f;
	m_unk4AC = 0;
	m_unk4A4 = 0.0f;
	m_unk4A8 = 0.0f;
	m_unk474.x = 0.0f;
	m_unk474.y = 0.0f;
	m_unk474.z = 0.0f;
	g_unk6B0EC8 = 0.5f;
	g_unk6B0ECC = 5.528f;
	g_unk6B0ED0 = 1.0f;
	g_unk6B0ED4 = 0.1f;
	g_unk6B0ED8 = 1.0f;
}

// FUNCTION: FLATOUT 0x0044a5f0
// name: inferred - follows the speed of the car and its nitro slowly, always half when m_unk33C is set
void Player::UpdateNoise()
{
	float amount;
	if (m_unk33C)
		amount = 0.5f;
	else
	{
		amount = m_car->m_body.m_speed.Length() * (1.0f / 30.0f);
		if (amount > 1.0f)
			amount = 1.0f;
		amount = amount * 0.2f + 0.05f;
		if (m_car->m_unk12B0 > 0.01f && m_car->m_performance.m_engine.m_nitro > 0.01f)
			amount += m_car->m_unk12B0 * 0.25f;
	}
	float old = m_unk4C0 * 0.95f;
	m_unk4C0 = old + amount * 0.05f;
}
