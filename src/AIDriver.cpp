// File name: inferred, see AIDriver.h.
#include "AIDriver.h"
#include "Car.h"
#include "FloatToInt.h"
#include "Game.h"
#include "LuaTable.h"
#include "Race.h"
#include "Random.h"
#include <math.h>
#include <stdio.h>

// FUNCTION: FLATOUT 0x00406420
// name: inferred - constructor, stores the vtable 0x65d428
AIDriver::AIDriver(int index, int a, int b) : Player(index)
{
	m_unk668 = a;
	m_unk66C = b;
	m_unk4D4 = 0;
	m_unk4D0 = false;
	m_unk33C = 0;
	m_unk350 = 0;
	m_unk340 = 0;
	LoadParameters();
	m_unk2C8 = m_unk500[m_unk66C].m_skin;
	SetCharacter(m_unk500[m_unk66C].m_characterType, m_unk500[m_unk66C].m_characterSkin);
	m_mode = 7;
	m_unk688 = 0;
	m_unk2C4 = m_unk500[m_unk66C].m_carNumber - 1;
	m_unk328 = 4;
	m_manoeuvre.Init(this);
}

// FUNCTION: FLATOUT 0x00406530
// name: inferred - reads the three profiles of the driver from "data/drivers/aiprof%i.ini"
void AIDriver::LoadParameters()
{
	LuaState lua("unnamed");
	char path[256];
	sprintf(path, "data/drivers/aiprof%i.ini", m_unk668);
	lua.RunFile(path, 0);
	for (int i = 0; i < 3; i++)
	{
		AIDriverEntry &entry = m_unk500[i];
		LuaStackGuard guard(lua.m_state);
		LuaValue profile = lua["Profile"][i + 1];
		entry.m_carNumber = profile.GetInt("CarNum");
		entry.m_skin = profile.GetInt("Skin");
		entry.m_characterType = profile.GetInt("CharacterType");
		entry.m_characterSkin = profile.GetInt("CharacterSkinId");
		entry.m_aggression = profile.GetFloat("Aggression");
		entry.m_bumpAggression = profile.GetFloat("BumpAggression");
		entry.m_blockAggression = profile.GetFloat("BlockAggression");
		entry.m_overtakeAggression = profile.GetFloat("OvertakeAggression");
		entry.m_throttleLimit = profile.GetFloat("ThrottleLimit");
		entry.m_unk24[0] = profile.GetFloat("HandicapRacing");
		entry.m_unk24[1] = profile.GetFloat("HandicapOffTrack");
		entry.m_unk24[2] = profile.GetFloat("HandicapAirborne");
		entry.m_unk30[0] = profile.GetFloat("CatchUpRacing");
		entry.m_unk30[1] = profile.GetFloat("CatchUpOffTrack");
		entry.m_unk30[2] = profile.GetFloat("CatchUpAirborne");
		entry.m_lookAheadMin = profile.GetFloat("LookAheadMin");
		entry.m_lookAheadMax = profile.GetFloat("LookAheadMax");
		entry.m_lookAheadModifier = profile.GetFloat("LookAheadModifier");
		entry.m_underSteerRange = profile.GetFloat("UnderSteerRange");
		entry.m_overSteerRange = profile.GetFloat("OverSteerRange");
		entry.m_spinOutRange = profile.GetFloat("SpinOutRange");
		entry.m_neutralSlide = profile.GetFloat("NeutralSlide");
		entry.m_neutralBrakeTime = profile.GetFloat("NeutralBrakeTime");
		entry.m_minBrakeTime = profile.GetFloat("MinBrakeTime");
		entry.m_maxBrakeTime = profile.GetFloat("MaxBrakeTime");
		entry.m_slideFrictionScale = profile.GetFloat("SlideFrictionScale");
		entry.m_brakeFrictionScale = profile.GetFloat("BrakeFrictionScale");
		entry.m_frictionAdjust = profile.GetFloat("FrictionAdjust");
	}
}

// FUNCTION: FLATOUT 0x00406c00
// name: inferred - slot 4 of the vtable, prepares the car for an update
void AIDriver::Unk10(int a, int timeStep)
{
	if (m_car)
		m_car->Unk418120(a, timeStep);
}

// FUNCTION: FLATOUT 0x00406c20
// name: inferred - slot 5 of the vtable, the same two calls as in Player::Unk14
void AIDriver::Unk14(PhysicsWorld *world, int b)
{
	if (m_car)
	{
		Unk447ba0();
		Unk448050();
	}
}

// FUNCTION: FLATOUT 0x00406c40
// name: inferred - slot 6 of the vtable, updates the steering of a driver with a car
void AIDriver::Unk18(PhysicsWorld *world, int b)
{
	if (m_car)
	{
		m_steering.Unk40a360(this);
		m_steering.Unk40aef0(this);
	}
}

// FUNCTION: FLATOUT 0x00406c70
// name: inferred - slot 7 of the vtable, updates the driver unless the car is in the state 2
void AIDriver::Unk1C(PhysicsWorld *world, int b)
{
	if (m_car && m_car->m_recorderState != 2)
		Update(world->m_milliseconds);
}

// FUNCTION: FLATOUT 0x00406ca0
// name: inferred - slot 8 of the vtable, passes a value of the race on to slot 1
void AIDriver::Unk20(PhysicsWorld *world, int b)
{
	if (m_car && m_car->m_recorderState != 2)
		Unk4(world->m_seconds);
}

// FUNCTION: FLATOUT 0x00406cd0
// name: inferred - slot 10 of the vtable, passes the call on to the car
void AIDriver::Unk28()
{
	if (m_car)
		m_car->Unk418290();
}

// FUNCTION: FLATOUT 0x00406cf0
// name: inferred - slot 1 of the vtable, passes the inputs to the car and changes the gears
void AIDriver::Unk4(float time)
{
	Car *car = m_car;
	if (m_unk33C)
	{
		car->m_steering = 0.0f;
		car->m_throttle = 0.0f;
		car->m_unk12B4 = 0.2f;
		car->SetBrake(0.2f);
		Gearbox &gearbox = car->m_performance.m_gearbox;
		int current = gearbox.m_gear;
		if (current != 0)
			gearbox.ShiftGear(0);
		return;
	}
	car->m_steering = m_behaviour.m_unk14;
	float throttle = m_behaviour.m_unk18;
	if (m_mode >= 2 && m_mode <= 5 && throttle > m_unk67C)
		throttle = m_unk67C;
	car->SetThrottle(throttle, m_behaviour.m_unk20);
	car->SetBrake(m_unk4A0 & 1 ? 1.0f : m_behaviour.m_unk1C);
	Gearbox &gearbox = car->m_performance.m_gearbox;
	int current = gearbox.m_gear;
	if (m_unk4A0 & 2)
	{
		if (current != 0)
			gearbox.ShiftGear(0);
		m_unk4A4 = 0.0f;
		m_unk4A8 = 0.0f;
		return;
	}
	m_unk4A4 -= time;
	m_unk4A8 -= time;
	if (m_behaviour.m_unk0 && car->m_body.m_speed.LengthSquared() < 100.0f)
	{
		gearbox.ShiftGear(-1);
		m_unk4A4 = 0.0f;
		m_unk4A8 = 0.0f;
	}
	if (!m_behaviour.m_unk0)
	{
		int gear = gearbox.GetGearForSpeed();
		if (gear != current)
		{
			if (gear > current)
			{
				if (m_unk4A4 <= 0.0f)
				{
					gearbox.ShiftGear(gear);
					m_unk4A8 = 1.2f;
				}
			}
			else if (m_unk4A8 <= 0.0f)
			{
				gearbox.ShiftGear(gear);
				m_unk4A4 = 1.2f;
			}
		}
	}
	if (m_unk4A4 < 0.0f)
		m_unk4A4 = 0.0f;
	if (m_unk4A8 < 0.0f)
		m_unk4A8 = 0.0f;
}

// FUNCTION: FLATOUT 0x00406f20
// name: inferred - slot 14 of the vtable, only this class has it. Sets the driver back to its first state.
void AIDriver::Unk38(RaceLoop *loop)
{
	m_unk674 = g_game->m_eventType == 1;
	m_behaviour.Clear();
	SetMode(0);
	m_unk1C = 0.0f;
	m_unk350 = 0;
	m_unk340 = 0;
	m_stuckTime = 0;
	m_stuckPosition.Clear();
	m_unk678 = 1.0f;
	m_unk688 = 0;
	m_unk67C = 1.0f;
}

// FUNCTION: FLATOUT 0x00407030
// name: inferred - puts the car back on the track where no other car is near. With 0 as argument it returns 0 while the car is from 30 behind to 200 ahead
// of the first local player, or would come between 10 behind and 150 ahead.
// The original has inline assembly for the products, written in C++, stays OPEN
int AIDriver::Unk34(int a)
{
	float lead = m_trackPosition.m_unk28 - g_race->GetLocalPlayer(0)->m_trackPosition.m_unk28;
	float length = g_driverList->m_length;
	float half = length * 0.5f;
	if (lead > half)
		lead -= length;
	if (lead < -half)
		lead += length;
	if (!a && lead >= -30.0f && lead < 200.0f)
		return 0;
	m_behaviour.Clear();
	m_steering.Reset();
	m_unk350 = 0;
	m_unk340 = 0;
	m_unk33C = 0;
	m_trackPosition.m_unk2C = 0;
	m_motion.m_unk48.Clear();
	m_motion.m_unk3C.Clear();
	TrackSection *section = m_trackPosition.m_unk8;
	if (section)
	{
		Player *players[8];
		float distances[8];
		int count = 0;
		int numPlayers = g_race->GetNumPlayers();
		for (int i = 0; i < numPlayers; i++)
		{
			Player *player = g_race->GetPlayer(i);
			if (player != this && player->m_trackPosition.m_section)
			{
				players[count] = player;
				distances[count] = player->m_trackPosition.m_unk28;
				count++;
			}
		}
		Vector3 center = m_car->m_body.m_box.m_center;
		Vector3 halfSize = m_car->m_body.m_box.m_halfSize;
		halfSize.x += 0.75f;
		halfSize.y += 3.5f;
		halfSize.z += 0.75f;
		CenterBox box;
		box.m_center = center;
		box.m_halfSize = halfSize;
		int tries = 2;
		for (;;)
		{
			while (!section->m_canReset)
				section = section->m_previous;
			float distance = section->m_distance;
			int other = -1;
			for (int i = 0; i < count; i++)
			{
				float d = distance - distances[i];
				if (d > half)
					d -= length;
				if (d < -half)
					d += length;
				if (d < 40.0f && d > -15.0f)
				{
					other = i;
					break;
				}
			}
			if (other != -1)
			{
				section = players[other]->m_trackPosition.m_section->m_previous;
				if (other != count - 1)
				{
					players[other] = players[count - 1];
					distances[other] = distances[count - 1];
				}
				count--;
				continue;
			}
			int occupied = 0;
			if (tries)
			{
				Vector3 position;
				position.SetScaledSum(section->m_unk50, 0.2f, section->m_unk44);
				position.y = GetGroundHeight(position) + 0.4f;
				Matrix matrix;
				matrix.SetIdentity();
				*(Vector3 *)matrix.m[2] = section->m_unk50;
				*(Vector3 *)matrix.m[0] = Vector3(matrix.m[2][2], 0.0f, -matrix.m[2][0]);
				SetCross(*(Vector3 *)matrix.m[1], *(const Vector3 *)matrix.m[2], *(const Vector3 *)matrix.m[0]);
				matrix.SetPosition(position);
				if (g_scene->m_physics->IsOccupied(box, matrix, 29, m_car->m_body.m_shape.m_group))
					occupied = 1;
				tries--;
			}
			if (!occupied)
				break;
			section = section->m_previous;
		}
		if (!a && lead >= -10.0f && lead < 150.0f)
			return 0;
		Vector3 position;
		position.SetScaledSum(section->m_unk50, 0.2f, section->m_unk44);
		position.y = GetGroundHeight(position) + 0.5f;
		Matrix matrix;
		matrix.SetIdentity();
		*(Vector3 *)matrix.m[2] = section->m_unk50;
		*(Vector3 *)matrix.m[0] = Vector3(matrix.m[2][2], 0.0f, -matrix.m[2][0]);
		SetCross(*(Vector3 *)matrix.m[1], *(const Vector3 *)matrix.m[2], *(const Vector3 *)matrix.m[0]);
		m_car->Unk41ab90(position, matrix);
		m_trackPosition.m_section = section;
	}
	else
	{
		const RaceTrack *track = m_car->m_track;
		m_car->Unk41ab90(track->m_startPlaces[m_index].m_position, track->m_startPlaces[m_index].m_matrix);
	}
	Unk447ba0();
	Unk448050();
	m_stuckTime = 0;
	m_stuckPosition = m_motion.m_position;
	m_unk688 = 0;
	return 1;
}

// FUNCTION: FLATOUT 0x00407980
// name: inferred - counts the times and calls the update of the current mode
void AIDriver::Update(int time)
{
	m_modeTime += time;
	m_stuckTime += time;
	m_unk688 -= time;
	if (m_unk688 < 0)
		m_unk688 = 0;
	m_unk670 = 0;
	switch (m_mode)
	{
	case 0:
		UpdateMode0();
		break;
	case 2:
		UpdateMode2();
		break;
	case 4:
		UpdateMode4();
		break;
	case 3:
		UpdateMode3();
		break;
	case 5:
		UpdateMode5();
		break;
	case 6:
		UpdateMode6();
		break;
	}
	Unk408830();
	if (m_unk33C)
		m_unk340 += time;
	if (m_car->m_ragdoll.m_isSimulated && !m_unk33C)
	{
		m_unk33C = 1;
		m_unk340 = 0;
	}
	if (!m_unk674 && m_unk340 > 8000)
		Unk34(1);
}

// FUNCTION: FLATOUT 0x00407a80
// name: inferred - also gives one half of the drivers a random value from 40 to 103
void AIDriver::ResetBehaviour()
{
	m_unk67C = 1.0f;
	m_unk688 = 0;
	m_behaviour.Clear();
	m_behaviour.m_unkC = 1.0f;
	m_behaviour.m_unk1C = 1.0f;
	m_unk678 = 1.0f;
	m_manoeuvre.Init(this);
	m_unk330 = 0;
	if ((int)(GetRandom() & 255) < 128)
		m_unk330 = (GetRandom() & 63) + 40;
}

// FUNCTION: FLATOUT 0x00407be0
// name: inferred - before the start, plays with the throttle and leaves the mode some time after the race has begun
void AIDriver::UpdateMode0()
{
	m_behaviour.m_unk8 *= 0.97f;
	const Car *car = m_car;
	if (car->m_performance.m_gearbox.m_unk98[1] * 1.25f > car->m_performance.m_engine.m_rpm)
	{
		if ((GetRandom() & 7) == 0 || car->m_performance.m_gearbox.m_unk98[1] - 1500.0f > car->m_performance.m_engine.m_rpm)
			m_behaviour.m_unk8 = 1.0f;
	}
	if (m_behaviour.m_unk8 < 0.2f)
		m_behaviour.m_unk8 = 0.2f;
	m_trackPosition.m_unk2C = 0;
	m_unk350 = 0;
	if (g_race->m_unk1E254 && g_race->m_unk1E24C > m_unk330)
	{
		if (m_unk674)
			SetMode(6);
		else
			SetMode(2);
	}
}

// FUNCTION: FLATOUT 0x00407d80
// name: inferred - follows the track, or another driver in the events of type 1
void AIDriver::StartDriving()
{
	m_stuckTime = 0;
	m_stuckPosition = m_motion.m_position;
	m_behaviour.m_unk8 = 1.0f;
	m_behaviour.m_unkC = 0.0f;
	if (m_unk674)
		m_manoeuvre.SetState(6);
	else
		m_manoeuvre.SetState(1);
}

// FUNCTION: FLATOUT 0x00407e00
// name: inferred - normal driving along the track
void AIDriver::UpdateMode2()
{
	if (m_trackPosition.m_section)
	{
		m_manoeuvre.Update(10);
		m_unk4D8 = m_manoeuvre.m_unk54;
		Unk408b80();
		Unk4092d0();
		Unk408eb0();
		Unk4099a0();
		Unk409750();
	}
	if (m_trackPosition.m_unk2C >= 8000 && Unk34(0))
		return;
	int found = 0;
	for (int i = 0; i < 4; i++)
	{
		if (m_car->m_wheels[i].m_unk170)
		{
			found = 1;
			break;
		}
	}
	int stuck = IsStuck(1500);
	if (!found)
		SetMode(3);
	else if (!m_trackPosition.m_section)
		SetMode(4);
	else if (stuck)
		SetMode(5);
}

// FUNCTION: FLATOUT 0x00407ff0
// name: inferred - waits until one of the wheels reports something or the driver is stuck
void AIDriver::UpdateMode3()
{
	m_behaviour.m_unk0 = 0;
	m_behaviour.m_unk4 = 0.0f;
	m_behaviour.m_unk8 = 0.8f;
	m_behaviour.m_unkC = 0.0f;
	m_behaviour.m_unk10 = 0.0f;
	int stuck = IsStuck(1500);
	if ((m_modeTime >= 5000 || stuck) && Unk34(0))
	{
		SetMode(2);
		return;
	}
	for (int i = 0; i < 4; i++)
	{
		if (m_car->m_wheels[i].m_unk170)
		{
			if (m_trackPosition.m_section)
				SetMode(2);
			else
				SetMode(4);
			return;
		}
	}
}

// FUNCTION: FLATOUT 0x00408160
// name: inferred - drives back to the track
void AIDriver::UpdateMode4()
{
	if (m_modeTime > 1500 && m_trackPosition.m_unk8)
	{
		m_unk4D4 = m_trackPosition.m_unk8->m_next->m_next;
		m_unk4D8 = m_unk4D4->m_unk44;
	}
	Unk408b80();
	Unk4092d0();
	Unk408eb0();
	Unk4099a0();
	if (m_behaviour.m_unk8 > 0.55f)
		m_behaviour.m_unk8 = 0.55f;
	int stuck = IsStuck(1500);
	if ((m_modeTime >= 10000 || stuck) && Unk34(0))
	{
		SetMode(2);
		return;
	}
	bool onWheels = false;
	for (int i = 0; i < 4; i++)
	{
		if (m_car->m_wheels[i].m_unk170)
		{
			onWheels = true;
			break;
		}
	}
	if (!onWheels)
		SetMode(3);
	else if (m_trackPosition.m_section)
		SetMode(2);
}

// FUNCTION: FLATOUT 0x00408310
// name: inferred - straight steering for 4 seconds
void AIDriver::StartWaiting()
{
	m_unk688 = 4000;
	m_manoeuvre.SetState(2);
}

// FUNCTION: FLATOUT 0x00408360
// name: inferred - aims for the side of the track with more room
void AIDriver::StartTurn()
{
	m_unk4F4 = 0;
	float side = m_trackPosition.m_side;
	if (side < 0.2f || side > 0.8f)
		m_unk4F8 = 0.5f;
	else if (side < 0.5f)
		m_unk4F8 = 0.9f;
	else
		m_unk4F8 = 0.1f;
	m_manoeuvre.SetState(2);
	m_manoeuvre.SetSide(m_unk4F8);
	TrackSection *section = m_trackPosition.m_section;
	m_unk4FC = section->m_next;
	m_unk4D8 = section->m_previous->m_previous->m_unk44;
	m_behaviour.m_unk0 = 1;
}

// FUNCTION: FLATOUT 0x00408450
// name: inferred - gets the car free: for two seconds to one side, then along the track.
void AIDriver::UpdateMode5()
{
	if (m_modeTime > 2000)
		m_unk4F4 = 1;
	if (m_trackPosition.m_section)
	{
		if (m_unk4F4 == 1)
		{
			m_manoeuvre.Update(10);
			m_unk4D8 = m_manoeuvre.m_unk54;
		}
		if (m_behaviour.m_unk0 && !m_unk4F4)
		{
			Vector3 direction = m_unk4D8 - m_motion.m_position;
			direction.y = 0.0f;
			direction *= 1.0f / direction.Length();
			Vector3 turn;
			SetCross(turn, m_motion.m_unkC, direction);
			m_behaviour.m_unk4 = turn.Length() * 3.0f;
			if (turn.y < 0.0f)
				m_behaviour.m_unk4 = -m_behaviour.m_unk4;
		}
		else
			Unk408b80();
		Unk4092d0();
		Unk408eb0();
		Unk4099a0();
		Unk409750();
		if (!m_unk4F4)
		{
			m_behaviour.m_unk8 = 1.0f;
			if (m_modeTime > 1500)
			{
				m_behaviour.m_unk8 = 0.0f;
				m_behaviour.m_unk4 = 0.0f;
				m_behaviour.m_unkC = 1.0f;
			}
		}
	}
	int stuck = IsStuck(3000);
	if ((m_trackPosition.m_unk2C >= 8000 || stuck) && Unk34(0))
	{
		SetMode(2);
		return;
	}
	int found = 0;
	for (int i = 0; i < 4; i++)
	{
		if (m_car->m_wheels[i].m_unk170)
		{
			found = 1;
			break;
		}
	}
	if (!found)
		SetMode(3);
	else if (!m_trackPosition.m_section)
		SetMode(4);
	if (m_trackPosition.m_section == m_unk4FC)
		SetMode(2);
}

// FUNCTION: FLATOUT 0x00408760
// name: inferred - lets the manoeuvre choose the target, only used in the events of type 1
void AIDriver::UpdateMode6()
{
	m_manoeuvre.Update(10);
	m_unk4D8 = m_manoeuvre.m_unk54;
	Unk408b80();
	if (!m_behaviour.m_unk0)
	{
		m_behaviour.m_unkC = 0.0f;
		m_behaviour.m_unk8 = 1.0f;
		m_behaviour.m_unk10 = 0.0f;
	}
	Unk408eb0();
	Unk4099a0();
	if (m_unk33C)
	{
		SetMode(7);
		m_unk338 = 1;
	}
}

// FUNCTION: FLATOUT 0x00408830
// name: inferred - limits the four values of the driver and makes them change smoothly
void AIDriver::Unk408830()
{
	m_behaviour.m_unk4 = Clamp(m_behaviour.m_unk4, -1.0f, 1.0f);
	m_behaviour.m_unk8 = Clamp(m_behaviour.m_unk8, 0.0f, 1.0f);
	m_behaviour.m_unkC = Clamp(m_behaviour.m_unkC, 0.0f, 1.0f);
	m_behaviour.m_unk10 = Clamp(m_behaviour.m_unk10, 0.0f, 1.0f);
	if (m_unk688 > 0 && m_behaviour.m_unk8 > 0.55f)
		m_behaviour.m_unk8 = 0.55f;

	m_behaviour.m_unk24[m_behaviour.m_unk44] = m_behaviour.m_unk4;
	m_behaviour.m_unk44 = (m_behaviour.m_unk44 + 1) & 7;
	float mean = 0.0f;
	for (int i = 0; i < 8; i++)
		mean += m_behaviour.m_unk24[i] * 0.125f;
	float change = mean - m_behaviour.m_unk14;
	float t = (fabsf(change) - 0.1f) * (1.0f / 0.9f);
	if (t < 0.0f)
		t = 0.0f;
	else if (t > 1.0f)
		t = 1.0f;
	float limit = t * 0.04528f + 0.01f;
	if (change > limit)
		change = limit;
	if (change < -limit)
		change = -limit;
	m_behaviour.m_unk14 += change;
	float new8 = m_behaviour.m_unk8 * 0.6f;
	float newC = m_behaviour.m_unkC * 0.75f;
	m_behaviour.m_unk18 = new8 + m_behaviour.m_unk18 * 0.4f;
	m_behaviour.m_unk1C = newC + m_behaviour.m_unk1C * 0.25f;
	m_behaviour.m_unk20 = m_behaviour.m_unk20 * 0.25f + m_behaviour.m_unk10 * 0.75f;
}

// FUNCTION: FLATOUT 0x00408af0
// name: inferred - true when the car has stayed within one metre for longer than the given time in milliseconds
int AIDriver::IsStuck(int time)
{
	Vector3 d = m_stuckPosition - m_motion.m_position;
	if (d.Dot(d) > 1.0f)
	{
		m_stuckTime = 0;
		m_stuckPosition = m_motion.m_position;
	}
	return m_stuckTime > time;
}

// FUNCTION: FLATOUT 0x00408b80
// name: inferred - steers to the target or past the obstacles that Steering found on one or both sides.
void AIDriver::Unk408b80()
{
	if (m_behaviour.m_unk0)
		return;
	Vector3 direction = m_unk4D8 - m_motion.m_position;
	direction.y = 0.0f;
	Normalize(direction);
	int count = 0;
	if (m_steering.m_unk3A0)
	{
		Vector3 side;
		SetCross(side, m_motion.m_unk30, m_steering.m_unk3B0);
		if (side.y > 0.0f)
		{
			direction = m_steering.m_unk3B0;
			count = 1;
			m_unk670 = 1;
		}
	}
	if (m_steering.m_unk3A4)
	{
		Vector3 side;
		SetCross(side, m_motion.m_unk30, m_steering.m_unk3BC);
		if (side.y < 0.0f)
		{
			direction = m_steering.m_unk3BC;
			count++;
			m_unk670 |= 2;
		}
	}
	if (count == 2)
	{
		direction = m_steering.m_unk3BC + m_steering.m_unk3B0;
		Normalize(direction);
	}
	Vector3 turn;
	SetCross(turn, m_motion.m_unkC, direction);
	m_behaviour.m_unk4 = turn.Length() * 3.0f;
	if (turn.y < 0.0f)
		m_behaviour.m_unk4 = -m_behaviour.m_unk4;
	if (m_steering.m_unk3A0)
		m_behaviour.m_unk4 += m_steering.m_unk3A8 * 0.1f;
	if (m_steering.m_unk3A4)
		m_behaviour.m_unk4 -= m_steering.m_unk3AC * 0.1f;
	if (m_steering.m_unk3CC > 0.0f)
	{
		if (m_behaviour.m_unk4 < 0.0f)
			m_behaviour.m_unk4 -= m_steering.m_unk3CC * 0.5f;
		else
			m_behaviour.m_unk4 += m_steering.m_unk3CC * 0.5f;
	}
}

// FUNCTION: FLATOUT 0x00408eb0
// name: inferred - steers against sliding: compares how fast the front and the rear axle move sideways.
void AIDriver::Unk408eb0()
{
	if (m_behaviour.m_unk0)
		return;
	const Car *car = m_car;
	const RigidBody &body = car->m_body;
	Vector3 frontSide;
	Vector3 front(0.0f, 0.0f, 0.0f);
	Vector3 rear(0.0f, 0.0f, 0.0f);
	Vector3 up(0.0f, 1.0f, 0.0f);
	front.z = car->m_wheels[0].m_unk130.z;
	rear.z = car->m_wheels[3].m_unk130.z;
	SetCross(frontSide, up, m_motion.m_unk30);
	Vector3 rearSide = m_motion.m_unk18;

	Vector3 speed;
	GetRelSpeedAt(speed, body, front);
	float frontSlide = speed.Dot(frontSide);
	float frontSpeed = speed.Dot(m_motion.m_unk30);
	GetRelSpeedAt(speed, body, rear);
	float rearSlide = speed.Dot(rearSide);
	float rearSpeed = speed.Dot(m_motion.m_unkC);

	float neutralSlide = m_unk500[m_unk66C].m_neutralSlide;
	if (fabsf(frontSpeed * neutralSlide) > fabsf(frontSlide) && fabsf(rearSlide) < fabsf(rearSpeed * neutralSlide))
		return;
	float underSteerRange = m_unk500[m_unk66C].m_underSteerRange;
	float overSteerRange = m_unk500[m_unk66C].m_overSteerRange;
	float spinOutRange = m_unk500[m_unk66C].m_spinOutRange;
	float correction;
	if (IsNegative(frontSlide) == IsNegative(rearSlide))
	{
		if (fabsf(rearSlide) > fabsf(frontSlide))
		{
			// the rear slides more
			correction = (fabsf(rearSlide) - fabsf(frontSlide)) / overSteerRange;
			if (IsNegative(frontSlide))
				correction = -correction;
			m_behaviour.m_unk4 += correction;
			return;
		}
		correction = fabsf(frontSlide - rearSlide) / underSteerRange;
	}
	else
		correction = fabsf(frontSlide - rearSlide) / spinOutRange;
	if (!IsNegative(frontSlide))
		correction = -correction;
	m_behaviour.m_unk4 += correction;
}

// FUNCTION: FLATOUT 0x004092d0
// name: inferred - throttle and brake, looks at the next ten sections for a curve that is too tight for the speed
void AIDriver::Unk4092d0()
{
	if (m_behaviour.m_unk0)
		return;
	const TrackSection *section = m_trackPosition.m_section;
	if (!section)
	{
		m_behaviour.m_unk8 = 0.7f;
		m_behaviour.m_unkC = 0.0f;
	}
	else if (m_motion.m_unk54 > 3.0f)
	{
		float skill = m_manoeuvre.m_unk30;
		float care = m_manoeuvre.m_unk34;
		int level = m_unk66C;
		float maxTime = m_unk500[level].m_neutralBrakeTime;
		if (care > 0.5f)
			maxTime -= (m_unk500[level].m_neutralBrakeTime - m_unk500[level].m_minBrakeTime) * (care - 0.5f) * 2.0f;
		else if (care < 0.5f)
			maxTime += (m_unk500[level].m_maxBrakeTime - m_unk500[level].m_neutralBrakeTime) * (0.5f - care) * 2.0f;

		const Car *car = m_car;
		float curveGrip = 1.0f;
		float brakeGrip = 1.0f;
		float speedGrip = 0.0f;
		for (int i = 0; i < 4; i++)
		{
			if (car->m_wheels[i].m_unk170)
			{
				const TireDynamics *surface = car->m_wheels[i].m_surface;
				if (surface->m_xFriction.x > curveGrip)
					curveGrip = surface->m_xFriction.x;
				if (surface->m_zFriction.x > brakeGrip)
					brakeGrip = surface->m_zFriction.x;
				if (surface->m_slideControl > speedGrip)
					speedGrip = surface->m_slideControl;
			}
		}

		float change;
		if (skill > 0.5f)
			change = (skill - 0.5f) * m_unk500[level].m_frictionAdjust * 2.0f;
		else
			change = (0.5f - skill) * m_unk500[level].m_frictionAdjust * -2.0f;
		curveGrip *= change + m_unk500[level].m_slideFrictionScale;
		brakeGrip *= change + m_unk500[level].m_brakeFrictionScale;

		float speed = fabsf(car->m_body.GetForwardSpeed());
		float extra = Minimum(1.5f, speedGrip * speed * (0.45f / 9.81f));
		float curveAcceleration = (extra + curveGrip) * 9.81f;
		float brakeAcceleration = (brakeGrip + car->m_brakePower) * 9.81f;

		float length = g_driverList->m_length;
		float factor = 1.0f / speed;
		float brake = 0.0f;
		for (int i = 0; i < 10; i++)
		{
			float distance = section->m_next->m_distance - m_unk1C;
			if (distance > length)
				distance -= length;
			else if (distance < 0.0f)
				distance += length;
			float time = distance * factor;
			if (time < maxTime)
			{
				float maxSpeed = sqrtf(m_unk678 * section->m_unk84 * curveAcceleration);
				if (section->m_unk80 > 1.0f)
				{
					float limit = section->m_unk80 * (1.0f / 3.6f);
					if (limit < maxSpeed)
						maxSpeed = limit;
				}
				if (maxSpeed < speed)
				{
					float needed = (speed - maxSpeed) / (time * brakeAcceleration);
					if (needed > brake)
						brake = needed;
				}
			}
			else
				break;
			section = section->m_next;
		}
		if (brake > 0.2f)
		{
			m_behaviour.m_unkC = FastSqrt(brake);
			if (m_behaviour.m_unkC > 0.75f)
				m_behaviour.m_unk8 = 1.0f - (m_behaviour.m_unkC - 0.75f) * 2.0f;
			else
				m_behaviour.m_unk8 = 1.0f;
		}
		else
		{
			m_behaviour.m_unk8 = 1.0f;
			m_behaviour.m_unkC = 0.0f;
		}
	}
	else
	{
		m_behaviour.m_unk8 = 1.0f;
		m_behaviour.m_unkC = 0.0f;
	}
	m_behaviour.m_unk10 = 0.0f;
	if (m_unk670)
		m_behaviour.m_unk8 *= 0.75f;
}

// FUNCTION: FLATOUT 0x00409750
// name: inferred - steers away from the border that the car will be close to in a quarter of a second
void AIDriver::Unk409750()
{
	if (m_behaviour.m_unk0)
		return;
	Vector3 ahead;
	m_motion.GetPositionAhead(ahead, 0.25f);
	Vector3 point = ahead + m_motion.m_unk48 * (0.5f * 0.25f * 0.25f);
	point.y = 0.0f;
	const TrackSection *section = g_driverList->FindSection(point, m_trackPosition.m_section, 100.0f);
	if (section)
	{
		float left = section->m_unk8.Dot(point - section->m_left);
		float right = section->m_unk14.Dot(point - section->m_right);
		float amount;
		if (left < 1.0f)
		{
			float side = m_motion.m_unk24.Dot(section->m_unk8);
			if (side < 0.0f)
			{
				Vector3 d = section->m_next->m_left - section->m_left;
				amount = 1.0f - left;
				if (d.Dot(m_motion.m_unkC) < 0.0f)
					m_behaviour.m_unk4 -= amount;
				else
					m_behaviour.m_unk4 += amount;
			}
		}
		else if (right < 1.0f)
		{
			float side = m_motion.m_unk24.Dot(section->m_unk14);
			if (side < 0.0f)
			{
				Vector3 d = section->m_next->m_right - section->m_right;
				amount = 1.0f - right;
				if (d.Dot(m_motion.m_unkC) < 0.0f)
					m_behaviour.m_unk4 += amount;
				else
					m_behaviour.m_unk4 -= amount;
			}
		}
	}
	else
	{
		m_behaviour.m_unkC = 1.0f;
		m_behaviour.m_unk8 = 0.0f;
		m_behaviour.m_unk4 = 0.0f;
	}
}

// FUNCTION: FLATOUT 0x004099a0
// name: inferred - turns the car round when it is slow and points away from its target
void AIDriver::Unk4099a0()
{
	Vector3 d = m_unk4D8 - m_motion.m_position;
	d.y = 0.0f;
	d = d * (1.0f / sqrtf(d.Dot(d)));
	float front = d.Dot(m_motion.m_unkC);
	if (m_behaviour.m_unk0)
	{
		if (front > 0.766f)
		{
			m_behaviour.m_unk0 = 0;
			return;
		}
		m_behaviour.m_unk8 = 0.6f;
		m_behaviour.m_unkC = 0.0f;
		return;
	}
	if (front < 0.5f && m_motion.m_unk54 < 5.0f / 3.6f)
	{
		const TrackSection *section = m_trackPosition.m_section;
		if (section)
		{
			float distance;
			Vector3 normal;
			float side = section->m_unk8.Dot(m_motion.m_unkC);
			if (side > 0.0f)
			{
				distance = m_trackPosition.m_unk1C;
				normal = section->m_unk8;
			}
			else
			{
				distance = m_trackPosition.m_unk20;
				normal = section->m_unk14;
			}
			const Matrix &matrix = m_car->m_body.m_matrix;
			float sizeX = fabsf((normal.x * matrix.m[0][0] + normal.y * matrix.m[0][1] + normal.z * matrix.m[0][2]) * m_car->m_body.m_box.m_halfSize.x);
			float sizeZ = fabsf((normal.x * matrix.m[2][0] + normal.y * matrix.m[2][1] + normal.z * matrix.m[2][2]) * m_car->m_body.m_box.m_halfSize.z);
			if (distance - sizeX - sizeZ < 1.5f)
				return;
		}
		m_behaviour.m_unk0 = 1;
		m_behaviour.m_unk8 = 0.6f;
		m_behaviour.m_unkC = 0.0f;
		if (d.Dot(m_motion.m_unk18) > 0.0f)
			m_behaviour.m_unk4 = -1.0f;
		else
			m_behaviour.m_unk4 = 1.0f;
	}
}
