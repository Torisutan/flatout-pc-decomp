// File name: inferred (functions 0x4fb640..0x4fd300 in address order).
#include "ForceFeedback.h"
#include <math.h>
#include <sys/timeb.h>

// FUNCTION: FLATOUT 0x004fb640
// name: inferred - constructor, called in 0x4f1360
ForceFeedback::ForceFeedback(HWND window)
{
	ResetForces();
	EnumObjects(window);
	BuildSineTable();
}

// FUNCTION: FLATOUT 0x004fb6c0
// name: inferred - clears the effects and the saved force parameters
void ForceFeedback::ResetForces()
{
	struct _timeb now;
	_ftime(&now);
	for (int effect = 0; effect < MAX_EFFECTS; effect++)
	{
		for (int i = 0; i < MAX_JOYSTICKS; i++)
		{
			m_conditions.m_effects[i][effect] = NULL;
			m_conditions.m_started[i][effect] = false;
			m_constants.m_effects[i][effect] = NULL;
			m_constants.m_started[i][effect] = false;
			m_surfaces.m_effects[i][effect] = NULL;
			m_surfaces.m_started[i][effect] = false;
			m_unk49E8.m_effects[i][effect] = NULL;
			m_unk49E8.m_started[i][effect] = false;
		}
	}
	for (int i = 0; i < MAX_JOYSTICKS; i++)
	{
		m_resumeDamper[i] = false;
		m_resumeSpring[i] = false;
		m_paused[i] = false;
		m_unk4FF0[i] = now.time;
		m_unk4FF8[i] = now.millitm;
		m_unk5000[i] = now.time;
		m_unk5008[i] = now.millitm;
		m_unk5010[i] = 0;
		m_unk5018[i] = 0;
		ZeroMemory(m_wasPlaying[i], sizeof(m_wasPlaying[i]));
	}
}

// FUNCTION: FLATOUT 0x004fb7a0
// name: inferred - prepares the devices and sets the range of their axes with EnumObjects
void ForceFeedback::EnumObjects(HWND window)
{
	InitDevices(window);
	for (int i = 0; i < MAX_JOYSTICKS; i++)
	{
		if (m_joysticks.m_devices[i] && !g_unk6BF350[i] && g_foundDevices[i])
		{
			if (SUCCEEDED(g_foundDevices[i]->EnumObjects(EnumRangeCallback, g_foundDevices[i], DIDFT_ALL)))
				m_joysticks.m_devices[i] = g_foundDevices[i];
		}
	}
}

// FUNCTION: FLATOUT 0x004fb800
// name: inferred - sine of 0 to 359 degrees times 1000
void ForceFeedback::BuildSineTable()
{
	for (int i = 0; i < 360; i++)
		m_sineTable[i] = (int)(sin((i * (double)3.1415927f) * (1.0 / 180.0)) * 1000.0);
}

// FUNCTION: FLATOUT 0x004fb850
// name: inferred - reads every joystick and copies their states
void ForceFeedback::Read()
{
	for (int i = 0; i < MAX_JOYSTICKS; i++)
	{
		if (m_joysticks.m_devices[i] && !g_unk6BF350[i])
			m_joysticks.Read(i);
	}
	memcpy(m_state, m_joysticks.m_state, sizeof(m_state));
}

// FUNCTION: FLATOUT 0x004fb8a0
// name: inferred - stops one of the forces 0 to 8, or resumes a paused joystick
void ForceFeedback::StopForce(int joystick, int force)
{
	switch (force)
	{
	case FORCE_SPRING:
		if (m_conditions.IsPlaying(joystick, CONDITION_SPRING))
			m_conditions.Stop(m_joysticks.m_devices[joystick], joystick, CONDITION_SPRING);
		break;
	case FORCE_CONSTANT:
		if (m_constants.IsPlaying(joystick, 0))
			m_constants.Stop(m_joysticks.m_devices[joystick], joystick, 0);
		break;
	case FORCE_DAMPER:
		if (m_conditions.IsPlaying(joystick, CONDITION_DAMPER))
			m_conditions.Stop(m_joysticks.m_devices[joystick], joystick, CONDITION_DAMPER);
		break;
	case FORCE_UNK3:
		if (m_constants.IsPlaying(joystick, 1))
			m_constants.Stop(m_joysticks.m_devices[joystick], joystick, 1);
		break;
	case FORCE_UNK4:
		if (m_surfaces.IsPlaying(joystick, SURFACE_UNK0))
			m_surfaces.Stop(m_joysticks.m_devices[joystick], joystick, SURFACE_UNK0);
		break;
	case FORCE_SINE:
		if (m_surfaces.IsPlaying(joystick, SURFACE_SINE))
			m_surfaces.Stop(m_joysticks.m_devices[joystick], joystick, SURFACE_SINE);
		break;
	case FORCE_SQUARE:
		if (m_surfaces.IsPlaying(joystick, SURFACE_SQUARE))
			m_surfaces.Stop(m_joysticks.m_devices[joystick], joystick, SURFACE_SQUARE);
		break;
	case FORCE_CONDITION2:
		if (m_conditions.IsPlaying(joystick, CONDITION_UNK2))
			m_conditions.Stop(m_joysticks.m_devices[joystick], joystick, CONDITION_UNK2);
		if (m_resumeDamper[joystick])
		{
			PlayDamper(joystick, m_damper[joystick]);
			m_conditions.m_started[joystick][CONDITION_DAMPER] = true;
			m_resumeDamper[joystick] = false;
		}
		if (m_resumeSpring[joystick])
		{
			PlaySpring(joystick, m_spring[joystick][0], m_spring[joystick][1], m_spring[joystick][2]);
			m_conditions.m_started[joystick][CONDITION_SPRING] = true;
			m_resumeSpring[joystick] = false;
		}
		break;
	case FORCE_PERIODIC:
		if (m_surfaces.IsPlaying(joystick, SURFACE_PERIODIC))
			m_surfaces.Stop(m_joysticks.m_devices[joystick], joystick, SURFACE_PERIODIC);
		break;
	case FORCE_PAUSED:
		if (m_paused[joystick] == true)
		{
			m_paused[joystick] = false;
			if (m_wasPlaying[joystick][FORCE_SPRING] == true)
				PlaySpring(joystick, m_spring[joystick][0], m_spring[joystick][1], m_spring[joystick][2]);
			if (m_wasPlaying[joystick][FORCE_CONSTANT] == true)
				PlayConstantAt(joystick, m_constant[joystick][0], m_constant[joystick][1]);
			if (m_wasPlaying[joystick][FORCE_DAMPER] == true)
				PlayDamper(joystick, m_damper[joystick]);
			if (m_wasPlaying[joystick][FORCE_SINE] == true)
				PlaySine(joystick, m_sine[joystick]);
			if (m_wasPlaying[joystick][FORCE_SQUARE] == true)
				PlaySquare(joystick, m_square[joystick]);
			if (m_wasPlaying[joystick][FORCE_CONDITION2] == true)
				PlayCondition2(joystick, m_condition2[joystick]);
			if (m_wasPlaying[joystick][FORCE_PERIODIC] == true)
				PlayPeriodic(joystick, m_periodic[joystick][0], m_periodic[joystick][1], m_periodic[joystick][2]);
			ZeroMemory(m_wasPlaying[joystick], sizeof(m_wasPlaying[joystick]));
		}
		break;
	}
}

// FUNCTION: FLATOUT 0x004fbc50
// name: inferred - GUID_Spring, does nothing while condition 2 plays
void ForceFeedback::PlaySpring(int joystick, int offset, int saturation, int coefficient)
{
	if (m_conditions.IsPlaying(joystick, CONDITION_UNK2))
		return;
	if (m_joysticks.m_devices[joystick] && !g_unk6BF350[joystick] && !m_paused[joystick] && m_joysticks.m_numForceAxes[joystick])
	{
		if (m_conditions.IsPlaying(joystick, CONDITION_SPRING))
		{
			if (!IsSameSpring(joystick, offset, saturation, coefficient))
			{
				if (SUCCEEDED(m_conditions.SetCondition(joystick, CONDITION_SPRING, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
							DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 1, offset, coefficient, coefficient, saturation, saturation, 0, 0)))
				{
					m_spring[joystick][0] = offset;
					m_spring[joystick][1] = saturation;
					m_spring[joystick][2] = coefficient;
				}
			}
		}
		else if (!m_conditions.m_effects[joystick][CONDITION_SPRING])
		{
			if (SUCCEEDED(m_conditions.CreateCondition(m_joysticks.m_devices[joystick], joystick, CONDITION_SPRING, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 1, offset, coefficient, coefficient, saturation, saturation, 0, 0, GUID_Spring)))
			{
				m_spring[joystick][0] = offset;
				m_spring[joystick][1] = saturation;
				m_spring[joystick][2] = coefficient;
			}
			m_conditions.Start(m_joysticks.m_devices[joystick], joystick, CONDITION_SPRING);
		}
		else if (IsSameSpring(joystick, offset, saturation, coefficient))
		{
			m_conditions.Start(m_joysticks.m_devices[joystick], joystick, CONDITION_SPRING);
		}
		else
		{
			if (SUCCEEDED(m_conditions.SetCondition(joystick, CONDITION_SPRING, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 1, offset, coefficient, coefficient, saturation, saturation, 0, 0)))
			{
				m_spring[joystick][0] = offset;
				m_spring[joystick][1] = saturation;
				m_spring[joystick][2] = coefficient;
			}
			m_conditions.Start(m_joysticks.m_devices[joystick], joystick, CONDITION_SPRING);
		}
	}
}

// FUNCTION: FLATOUT 0x004fbea0
// name: inferred - compares with the spring parameters saved by 0x4fbc50
bool ForceFeedback::IsSameSpring(int joystick, int offset, int saturation, int coefficient)
{
	return m_spring[joystick][0] == offset && m_spring[joystick][1] == saturation && m_spring[joystick][2] == coefficient;
}

// FUNCTION: FLATOUT 0x004fbee0
// name: inferred - GUID_ConstantForce
void ForceFeedback::PlayConstant(int joystick, int magnitude)
{
	if (m_joysticks.m_devices[joystick] && !g_unk6BF350[joystick] && !m_paused[joystick] && m_joysticks.m_numForceAxes[joystick])
	{
		if (m_constants.IsPlaying(joystick, 0))
		{
			if (m_constant[joystick][0] != magnitude)
			{
				if (SUCCEEDED(m_constants.SetConstant(joystick, 0, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
							DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, 0, 0, 0)))
					m_constant[joystick][0] = magnitude;
			}
		}
		else if (!m_constants.m_effects[joystick][0])
		{
			if (SUCCEEDED(m_constants.CreateConstant(m_joysticks.m_devices[joystick], joystick, 0, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, 0, 0, 0, GUID_ConstantForce)))
				m_constant[joystick][0] = magnitude;
			m_constants.Start(m_joysticks.m_devices[joystick], joystick, 0);
		}
		else if (m_constant[joystick][0] == magnitude)
		{
			m_constants.Start(m_joysticks.m_devices[joystick], joystick, 0);
		}
		else
		{
			if (SUCCEEDED(m_constants.SetConstant(joystick, 0, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, 0, 0, 0)))
				m_constant[joystick][0] = magnitude;
			m_constants.Start(m_joysticks.m_devices[joystick], joystick, 0);
		}
	}
}

// FUNCTION: FLATOUT 0x004fc060
// name: inferred - constant force scaled by the sine of an angle in degrees
void ForceFeedback::PlayConstantAt(int joystick, int magnitude, int angle)
{
	PlayConstant(joystick, magnitude * m_sineTable[angle % 360] / 1000);
}

// FUNCTION: FLATOUT 0x004fc0a0
// name: inferred - stops the effect created with GUID_ConstantForce
void ForceFeedback::StopConstant(int joystick)
{
	if (m_joysticks.m_numForceAxes[joystick])
	{
		if (m_constants.IsPlaying(joystick, 0))
			m_constants.Stop(m_joysticks.m_devices[joystick], joystick, 0);
	}
}

// FUNCTION: FLATOUT 0x004fc0e0
// name: inferred - GUID_Damper, does nothing while condition 2 plays
void ForceFeedback::PlayDamper(int joystick, int coefficient)
{
	if (m_conditions.IsPlaying(joystick, CONDITION_UNK2))
		return;
	if (m_joysticks.m_devices[joystick] && !g_unk6BF350[joystick] && !m_paused[joystick] && m_joysticks.m_numForceAxes[joystick])
	{
		if (m_conditions.IsPlaying(joystick, CONDITION_DAMPER))
		{
			if (m_damper[joystick] != coefficient)
			{
				if (SUCCEEDED(m_conditions.SetCondition(joystick, CONDITION_DAMPER, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
							DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, 0, coefficient, coefficient, DI_FFNOMINALMAX, DI_FFNOMINALMAX, 0, 0)))
					m_damper[joystick] = coefficient;
			}
		}
		else if (!m_conditions.m_effects[joystick][CONDITION_DAMPER])
		{
			if (SUCCEEDED(m_conditions.CreateCondition(m_joysticks.m_devices[joystick], joystick, CONDITION_DAMPER, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, 0, coefficient, coefficient, DI_FFNOMINALMAX, DI_FFNOMINALMAX, 0, 0, GUID_Damper)))
				m_damper[joystick] = coefficient;
			m_conditions.Start(m_joysticks.m_devices[joystick], joystick, CONDITION_DAMPER);
		}
		else if (m_damper[joystick] == coefficient)
		{
			m_conditions.Start(m_joysticks.m_devices[joystick], joystick, CONDITION_DAMPER);
		}
		else
		{
			if (SUCCEEDED(m_conditions.SetCondition(joystick, CONDITION_DAMPER, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, 0, coefficient, coefficient, DI_FFNOMINALMAX, DI_FFNOMINALMAX, 0, 0)))
				m_damper[joystick] = coefficient;
			m_conditions.Start(m_joysticks.m_devices[joystick], joystick, CONDITION_DAMPER);
		}
	}
}

// FUNCTION: FLATOUT 0x004fc2d0
// name: inferred - GUID_Square for 0.15 s, adds up when repeated within 150 ms
void ForceFeedback::PlaySquare0(int joystick, int magnitude)
{
	struct _timeb now;
	_ftime(&now);
	int seconds = now.time - m_unk4FF0[joystick];
	if ((seconds == 0 && now.millitm - m_unk4FF8[joystick] <= 150) ||
		(seconds == 1 && now.millitm + 1000 - m_unk4FF8[joystick] <= 150))
		magnitude += m_unk5010[joystick];
	if (magnitude > DI_FFNOMINALMAX)
		magnitude = DI_FFNOMINALMAX;
	m_unk4FF0[joystick] = now.time;
	m_unk4FF8[joystick] = now.millitm;
	m_unk5010[joystick] = magnitude;
	if (m_joysticks.m_devices[joystick] && !g_unk6BF350[joystick] && m_joysticks.m_numForceAxes[joystick])
	{
		if (m_surfaces.IsPlaying(joystick, SURFACE_UNK0))
		{
			if (m_square0[joystick] == magnitude)
			{
				m_surfaces.Start(m_joysticks.m_devices[joystick], joystick, SURFACE_UNK0);
			}
			else
			{
				if (SUCCEEDED(m_surfaces.SetPeriodic(joystick, SURFACE_UNK0, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, 150000, 0, DI_FFNOMINALMAX,
							DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, 75000, 0, 0, 0, 0, 19999)))
					m_square0[joystick] = magnitude;
				m_surfaces.Start(m_joysticks.m_devices[joystick], joystick, SURFACE_UNK0);
			}
		}
		else if (!m_surfaces.m_effects[joystick][SURFACE_UNK0])
		{
			if (SUCCEEDED(m_surfaces.CreatePeriodic(m_joysticks.m_devices[joystick], joystick, SURFACE_UNK0, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, 150000, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, 75000, 0, 0, 0, 0, 19999, GUID_Square)))
				m_square0[joystick] = magnitude;
			m_surfaces.Start(m_joysticks.m_devices[joystick], joystick, SURFACE_UNK0);
		}
		else if (m_square0[joystick] == magnitude)
		{
			m_surfaces.Start(m_joysticks.m_devices[joystick], joystick, SURFACE_UNK0);
		}
		else
		{
			if (SUCCEEDED(m_surfaces.SetPeriodic(joystick, SURFACE_UNK0, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, 150000, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, 75000, 0, 0, 0, 0, 19999)))
				m_square0[joystick] = magnitude;
			m_surfaces.Start(m_joysticks.m_devices[joystick], joystick, SURFACE_UNK0);
		}
	}
}

// FUNCTION: FLATOUT 0x004fc4f0
// name: inferred - GUID_Sine with a period of 65 ms
void ForceFeedback::PlaySine(int joystick, int magnitude)
{
	if (m_joysticks.m_devices[joystick] && !g_unk6BF350[joystick] && !m_paused[joystick] && m_joysticks.m_numForceAxes[joystick])
	{
		if (m_surfaces.IsPlaying(joystick, SURFACE_SINE))
		{
			if (m_sine[joystick] != magnitude)
			{
				if (SUCCEEDED(m_surfaces.SetPeriodic(joystick, SURFACE_SINE, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
							DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, 65000, 0, 0, 0, 0, 0)))
					m_sine[joystick] = magnitude;
			}
		}
		else if (!m_surfaces.m_effects[joystick][SURFACE_SINE])
		{
			if (SUCCEEDED(m_surfaces.CreatePeriodic(m_joysticks.m_devices[joystick], joystick, SURFACE_SINE, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, 65000, 0, 0, 0, 0, 0, GUID_Sine)))
				m_sine[joystick] = magnitude;
			m_surfaces.Start(m_joysticks.m_devices[joystick], joystick, SURFACE_SINE);
		}
		else if (m_sine[joystick] == magnitude)
		{
			m_surfaces.Start(m_joysticks.m_devices[joystick], joystick, SURFACE_SINE);
		}
		else
		{
			if (SUCCEEDED(m_surfaces.SetPeriodic(joystick, SURFACE_SINE, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, 65000, 0, 0, 0, 0, 0)))
				m_sine[joystick] = magnitude;
			m_surfaces.Start(m_joysticks.m_devices[joystick], joystick, SURFACE_SINE);
		}
	}
}

// FUNCTION: FLATOUT 0x004fc690
// name: inferred - stops the effect created with GUID_Sine in 0x4fc4f0
void ForceFeedback::StopSine(int joystick)
{
	if (m_joysticks.m_numForceAxes[joystick])
	{
		if (m_surfaces.IsPlaying(joystick, SURFACE_SINE))
			m_surfaces.Stop(m_joysticks.m_devices[joystick], joystick, SURFACE_SINE);
	}
}

// FUNCTION: FLATOUT 0x004fc6d0
// name: inferred - GUID_Square with a period of 100 ms
void ForceFeedback::PlaySquare(int joystick, int magnitude)
{
	if (m_joysticks.m_devices[joystick] && !g_unk6BF350[joystick] && !m_paused[joystick] && m_joysticks.m_numForceAxes[joystick])
	{
		if (m_surfaces.IsPlaying(joystick, SURFACE_SQUARE))
		{
			if (m_square[joystick] != magnitude)
			{
				if (SUCCEEDED(m_surfaces.SetPeriodic(joystick, SURFACE_SQUARE, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
							DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, 100000, 0, 0, 0, 0, 0)))
					m_square[joystick] = magnitude;
			}
		}
		else if (!m_surfaces.m_effects[joystick][SURFACE_SQUARE])
		{
			if (SUCCEEDED(m_surfaces.CreatePeriodic(m_joysticks.m_devices[joystick], joystick, SURFACE_SQUARE, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, 100000, 0, 0, 0, 0, 0, GUID_Square)))
				m_square[joystick] = magnitude;
			m_surfaces.Start(m_joysticks.m_devices[joystick], joystick, SURFACE_SQUARE);
		}
		else if (m_square[joystick] == magnitude)
		{
			m_surfaces.Start(m_joysticks.m_devices[joystick], joystick, SURFACE_SQUARE);
		}
		else
		{
			if (SUCCEEDED(m_surfaces.SetPeriodic(joystick, SURFACE_SQUARE, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, 100000, 0, 0, 0, 0, 0)))
				m_square[joystick] = magnitude;
			m_surfaces.Start(m_joysticks.m_devices[joystick], joystick, SURFACE_SQUARE);
		}
	}
}

// FUNCTION: FLATOUT 0x004fc870
// name: inferred - stops the effect created with GUID_Square in 0x4fc6d0
void ForceFeedback::StopSquare(int joystick)
{
	if (m_joysticks.m_numForceAxes[joystick])
	{
		if (m_surfaces.IsPlaying(joystick, SURFACE_SQUARE))
			m_surfaces.Stop(m_joysticks.m_devices[joystick], joystick, SURFACE_SQUARE);
	}
}

// FUNCTION: FLATOUT 0x004fc8b0
// name: inferred - GUID_Damper with a negative coefficient, replaces damper and spring
void ForceFeedback::PlayCondition2(int joystick, int coefficient)
{
	if (m_conditions.IsPlaying(joystick, CONDITION_DAMPER))
	{
		if (m_joysticks.m_numForceAxes[joystick])
			StopForce(joystick, FORCE_DAMPER);
		m_conditions.m_started[joystick][CONDITION_DAMPER] = false;
		m_resumeDamper[joystick] = true;
	}
	if (m_conditions.IsPlaying(joystick, CONDITION_SPRING))
	{
		if (m_joysticks.m_numForceAxes[joystick])
			StopForce(joystick, FORCE_SPRING);
		m_conditions.m_started[joystick][CONDITION_SPRING] = false;
		m_resumeSpring[joystick] = true;
	}
	if (m_joysticks.m_devices[joystick] && !g_unk6BF350[joystick] && !m_paused[joystick] && m_joysticks.m_numForceAxes[joystick])
	{
		if (m_conditions.IsPlaying(joystick, CONDITION_UNK2))
		{
			if (m_condition2[joystick] != coefficient)
			{
				if (SUCCEEDED(m_conditions.SetCondition(joystick, CONDITION_UNK2, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
							DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, 0, -coefficient, -coefficient, DI_FFNOMINALMAX, DI_FFNOMINALMAX, 0, 0)))
					m_condition2[joystick] = coefficient;
			}
		}
		else if (!m_conditions.m_effects[joystick][CONDITION_UNK2])
		{
			if (SUCCEEDED(m_conditions.CreateCondition(m_joysticks.m_devices[joystick], joystick, CONDITION_UNK2, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, 0, -coefficient, -coefficient, DI_FFNOMINALMAX, DI_FFNOMINALMAX, 0, 0, GUID_Damper)))
				m_condition2[joystick] = coefficient;
			m_conditions.Start(m_joysticks.m_devices[joystick], joystick, CONDITION_UNK2);
		}
		else if (m_condition2[joystick] == coefficient)
		{
			m_conditions.Start(m_joysticks.m_devices[joystick], joystick, CONDITION_UNK2);
		}
		else
		{
			if (SUCCEEDED(m_conditions.SetCondition(joystick, CONDITION_UNK2, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, 0, -coefficient, -coefficient, DI_FFNOMINALMAX, DI_FFNOMINALMAX, 0, 0)))
				m_condition2[joystick] = coefficient;
			m_conditions.Start(m_joysticks.m_devices[joystick], joystick, CONDITION_UNK2);
		}
	}
}

// FUNCTION: FLATOUT 0x004fcae0
// name: inferred - stops condition 2 and plays the damper and spring again that it replaced
void ForceFeedback::StopCondition2(int joystick)
{
	if (m_joysticks.m_numForceAxes[joystick])
	{
		if (m_conditions.IsPlaying(joystick, CONDITION_UNK2))
			m_conditions.Stop(m_joysticks.m_devices[joystick], joystick, CONDITION_UNK2);
		if (m_resumeDamper[joystick])
		{
			PlayDamper(joystick, m_damper[joystick]);
			m_conditions.m_started[joystick][CONDITION_DAMPER] = true;
			m_resumeDamper[joystick] = false;
		}
		if (m_resumeSpring[joystick])
		{
			PlaySpring(joystick, m_spring[joystick][0], m_spring[joystick][1], m_spring[joystick][2]);
			m_conditions.m_started[joystick][CONDITION_SPRING] = true;
			m_resumeSpring[joystick] = false;
		}
	}
}

// FUNCTION: FLATOUT 0x004fcba0
// name: inferred - one of five periodic GUIDs with a period of at most 150 ms
void ForceFeedback::PlayPeriodic(int joystick, int type, int magnitude, int period)
{
	const GUID *guid = NULL;
	HRESULT hr;
	if (period > 150)
		period = 150;
	if (m_joysticks.m_devices[joystick] && !g_unk6BF350[joystick] && !m_paused[joystick] && m_joysticks.m_numForceAxes[joystick])
	{
		switch (type)
		{
		case 0:
			guid = &GUID_Sine;
			break;
		case 1:
			guid = &GUID_Square;
			break;
		case 2:
			guid = &GUID_Triangle;
			break;
		case 3:
			guid = &GUID_SawtoothUp;
			break;
		case 4:
			guid = &GUID_SawtoothDown;
			break;
		}
		if (m_surfaces.IsPlaying(joystick, SURFACE_PERIODIC))
		{
			if (IsSamePeriodic(joystick, type, magnitude, period))
				return;
			if (type != m_periodic[joystick][0])
			{
				m_surfaces.Unload(m_joysticks.m_devices[joystick], joystick, SURFACE_PERIODIC);
				hr = m_surfaces.CreatePeriodic(m_joysticks.m_devices[joystick], joystick, SURFACE_PERIODIC, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, period * 1000, 0, 0, 0, 0, 0, *guid);
				m_surfaces.Start(m_joysticks.m_devices[joystick], joystick, SURFACE_PERIODIC);
			}
			else
				hr = m_surfaces.SetPeriodic(joystick, SURFACE_PERIODIC, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, period * 1000, 0, 0, 0, 0, 0);
			if (SUCCEEDED(hr))
			{
				m_periodic[joystick][0] = type;
				m_periodic[joystick][1] = magnitude;
				m_periodic[joystick][2] = period;
			}
		}
		else if (!m_surfaces.m_effects[joystick][SURFACE_PERIODIC])
		{
			hr = m_surfaces.CreatePeriodic(m_joysticks.m_devices[joystick], joystick, SURFACE_PERIODIC, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
					DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, period * 1000, 0, 0, 0, 0, 0, *guid);
			if (SUCCEEDED(hr))
			{
				m_periodic[joystick][0] = type;
				m_periodic[joystick][1] = magnitude;
				m_periodic[joystick][2] = period;
			}
			m_surfaces.Start(m_joysticks.m_devices[joystick], joystick, SURFACE_PERIODIC);
		}
		else if (IsSamePeriodic(joystick, type, magnitude, period))
		{
			m_surfaces.Start(m_joysticks.m_devices[joystick], joystick, SURFACE_PERIODIC);
		}
		else
		{
			if (type != m_periodic[joystick][0])
			{
				m_surfaces.Unload(m_joysticks.m_devices[joystick], joystick, SURFACE_PERIODIC);
				hr = m_surfaces.CreatePeriodic(m_joysticks.m_devices[joystick], joystick, SURFACE_PERIODIC, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, period * 1000, 0, 0, 0, 0, 0, *guid);
			}
			else
				hr = m_surfaces.SetPeriodic(joystick, SURFACE_PERIODIC, DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS, INFINITE, 0, DI_FFNOMINALMAX,
						DIEB_NOTRIGGER, 0, m_joysticks.m_numForceAxes[joystick], DIJOFS_X, DIJOFS_Y, 1, 0, magnitude, 0, 0, period * 1000, 0, 0, 0, 0, 0);
			if (SUCCEEDED(hr))
			{
				m_periodic[joystick][0] = type;
				m_periodic[joystick][1] = magnitude;
				m_periodic[joystick][2] = period;
			}
			m_surfaces.Start(m_joysticks.m_devices[joystick], joystick, SURFACE_PERIODIC);
		}
	}
}

// FUNCTION: FLATOUT 0x004fcf80
// name: inferred - stops the periodic effect created in 0x4fcba0
void ForceFeedback::StopPeriodic(int joystick)
{
	if (m_joysticks.m_numForceAxes[joystick])
	{
		if (m_surfaces.IsPlaying(joystick, SURFACE_PERIODIC))
			m_surfaces.Stop(m_joysticks.m_devices[joystick], joystick, SURFACE_PERIODIC);
	}
}

// FUNCTION: FLATOUT 0x004fcfc0
// name: inferred - compares with the periodic parameters saved by 0x4fcba0
bool ForceFeedback::IsSamePeriodic(int joystick, int type, int magnitude, int period)
{
	return m_periodic[joystick][0] == type && m_periodic[joystick][1] == magnitude && m_periodic[joystick][2] == period;
}

// FUNCTION: FLATOUT 0x004fd000
// name: inferred - stops every playing force and remembers which ones to resume, undone by 0x4fd1c0
void ForceFeedback::Pause(int joystick)
{
	if (m_joysticks.m_devices[joystick] && !g_unk6BF350[joystick] && !m_paused[joystick] && m_joysticks.m_numForceAxes[joystick])
	{
		m_paused[joystick] = true;
		if (m_conditions.IsPlaying(joystick, CONDITION_SPRING))
		{
			StopSpring(joystick);
			m_wasPlaying[joystick][FORCE_SPRING] = true;
		}
		if (m_constants.IsPlaying(joystick, 0))
		{
			StopConstant(joystick);
			m_wasPlaying[joystick][FORCE_CONSTANT] = true;
		}
		if (m_conditions.IsPlaying(joystick, CONDITION_DAMPER))
		{
			StopDamper(joystick);
			m_wasPlaying[joystick][FORCE_DAMPER] = true;
		}
		if (m_surfaces.IsPlaying(joystick, SURFACE_SINE))
		{
			StopSine(joystick);
			m_wasPlaying[joystick][FORCE_SINE] = true;
		}
		if (m_surfaces.IsPlaying(joystick, SURFACE_SQUARE))
		{
			StopSquare(joystick);
			m_wasPlaying[joystick][FORCE_SQUARE] = true;
		}
		if (m_conditions.IsPlaying(joystick, CONDITION_UNK2))
		{
			StopCondition2(joystick);
			m_wasPlaying[joystick][FORCE_CONDITION2] = true;
		}
		if (m_surfaces.IsPlaying(joystick, SURFACE_PERIODIC))
		{
			StopPeriodic(joystick);
			m_wasPlaying[joystick][FORCE_PERIODIC] = true;
		}
	}
}

// FUNCTION: FLATOUT 0x004fd1c0
// name: inferred - plays the forces again that 0x4fd000 stopped
void ForceFeedback::Resume(int joystick)
{
	if (m_joysticks.m_numForceAxes[joystick] && m_paused[joystick] == true)
	{
		m_paused[joystick] = false;
		if (m_wasPlaying[joystick][FORCE_SPRING] == true)
			PlaySpring(joystick, m_spring[joystick][0], m_spring[joystick][1], m_spring[joystick][2]);
		if (m_wasPlaying[joystick][FORCE_CONSTANT] == true)
			PlayConstantAt(joystick, m_constant[joystick][0], m_constant[joystick][1]);
		if (m_wasPlaying[joystick][FORCE_DAMPER] == true)
			PlayDamper(joystick, m_damper[joystick]);
		if (m_wasPlaying[joystick][FORCE_SINE] == true)
			PlaySine(joystick, m_sine[joystick]);
		if (m_wasPlaying[joystick][FORCE_SQUARE] == true)
			PlaySquare(joystick, m_square[joystick]);
		if (m_wasPlaying[joystick][FORCE_CONDITION2] == true)
			PlayCondition2(joystick, m_condition2[joystick]);
		if (m_wasPlaying[joystick][FORCE_PERIODIC] == true)
			PlayPeriodic(joystick, m_periodic[joystick][0], m_periodic[joystick][1], m_periodic[joystick][2]);
		ZeroMemory(m_wasPlaying[joystick], sizeof(m_wasPlaying[joystick]));
	}
}

// FUNCTION: FLATOUT 0x004fd300
// name: inferred - body of the destructor, restores full gain and releases all effects and devices
void ForceFeedback::Close()
{
	for (int i = 0; i < MAX_JOYSTICKS; i++)
	{
		LPDIRECTINPUTDEVICE8 device = m_joysticks.m_devices[i];
		if (device)
		{
			DIPROPDWORD gain;
			gain.diph.dwSize = sizeof(DIPROPDWORD);
			gain.diph.dwHeaderSize = sizeof(DIPROPHEADER);
			gain.diph.dwObj = 0;
			gain.diph.dwHow = DIPH_DEVICE;
			if (FAILED(device->GetProperty(DIPROP_FFGAIN, &gain.diph)) || gain.dwData * 100 / DI_FFNOMINALMAX != 100)
				m_constants.SetGain(device, 100);
		}
	}
	m_constants.Release();
	m_surfaces.Release();
	m_unk49E8.Release();
	m_conditions.Release();
	m_joysticks.Close();
}
