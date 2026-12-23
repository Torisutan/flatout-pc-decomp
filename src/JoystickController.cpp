// File name: inferred (functions 0x4fd480..0x4fea30 in address order, vtable 0x667578).
#include "ForceFeedback.h"
#include <string.h>

char *g_unk6943EC;

// FUNCTION: FLATOUT 0x004fb5d0
// name: inferred - base constructor, stores the vtable 0x667390, called by both derived constructors
Controller::Controller()
{
	m_unk11C = 0;
	m_unk120 = 0;
	m_unk12C = 0;
	m_unk130 = false;
	m_hasForces = 0;
	m_type = 0;
	m_unk128 = 0;
	m_unk798 = 0;
	m_unk784 = -1;
	m_unk788 = 0;
	memcpy(m_unk78C, g_unk6943EC, sizeof(m_unk78C));
}

// FUNCTION: FLATOUT 0x004fd480
// name: inferred - constructor, stores the vtable 0x667578, called twice in 0x4f1360
JoystickController::JoystickController(ForceFeedback *forceFeedback, int joystick)
{
	m_forceFeedback = forceFeedback;
	m_joystick = joystick;
	if (forceFeedback->m_joysticks.m_unk244A[joystick])
		m_type = 3;
	else if (forceFeedback->m_joysticks.m_unk2448[joystick])
		m_type = 4;
	else if (forceFeedback->m_joysticks.m_unk244C[joystick])
		m_type = 1;
	else
		m_type = 0;
	m_hasForces = forceFeedback->HasForces(joystick);
	m_forcesEnabled = 0;
	m_unk8E4 = 0;
	const char *name = forceFeedback->m_joysticks.m_names[joystick];
	if (strstr(name, "Microsoft") && strstr(name, "SideWinder") && strstr(name, "Force"))
		m_unk8E4 = 1;
}

// FUNCTION: FLATOUT 0x004fd6e0
// name: inferred - vtable slot 0xD4, lets go of the shared ForceFeedback object, also expanded in the destructor 0x4fd550
void JoystickController::Release()
{
	if (m_unk12C)
	{
		m_forceFeedback = NULL;
		m_unk12C = 0;
		m_unk130 = false;
	}
}

// FUNCTION: FLATOUT 0x004fdf70
// name: inferred - vtable slot 0x88, passes a percentage to DIPROP_FFGAIN; which ForceEffects member it uses is unproven
void JoystickController::SetGain(DWORD percent)
{
	int joystick = m_joystick;
	ForceFeedback *forceFeedback = m_forceFeedback;
	if (forceFeedback->m_joysticks.m_numForceAxes[joystick])
		forceFeedback->m_conditions.SetGain(forceFeedback->m_joysticks.m_devices[joystick], percent);
}

// FUNCTION: FLATOUT 0x004fdfa0
// name: inferred - vtable slot 0x8C, switches DIPROP_AUTOCENTER
void JoystickController::SetAutoCenter(int enable)
{
	m_forceFeedback->m_joysticks.SetAutoCenter(m_joystick, enable);
}

// FUNCTION: FLATOUT 0x004fdfd0
// name: inferred - vtable slot 0x90, plays the spring effect
void JoystickController::PlaySpring(int offset, int saturation, int coefficient)
{
	if (m_forcesEnabled)
		m_forceFeedback->PlaySpring(m_joystick, offset, saturation, coefficient);
}

// FUNCTION: FLATOUT 0x004fe000
// name: inferred - vtable slot 0x98, plays the constant force
void JoystickController::PlayConstant(int magnitude)
{
	if (m_forcesEnabled)
		m_forceFeedback->PlayConstant(m_joystick, magnitude);
}

// FUNCTION: FLATOUT 0x004fe030
// name: inferred - vtable slot 0x94, constant force from an angle in degrees
void JoystickController::PlayConstantAt(int magnitude, int angle)
{
	if (m_forcesEnabled)
		m_forceFeedback->PlayConstantAt(m_joystick, magnitude, angle);
}

// FUNCTION: FLATOUT 0x004fe080
// name: inferred - vtable slot 0x9C, plays the damper effect
void JoystickController::PlayDamper(int coefficient)
{
	if (m_forcesEnabled)
		m_forceFeedback->PlayDamper(m_joystick, coefficient);
}

// FUNCTION: FLATOUT 0x004fe0b0
// name: inferred - vtable slot 0xA0, pauses all forces of this joystick
void JoystickController::PauseForces()
{
	if (m_forcesEnabled)
		m_forceFeedback->Pause(m_joystick);
}

// FUNCTION: FLATOUT 0x004fe0d0
// name: inferred - vtable slot 0xA4, plays the effect created in 0x4fc2d0
void JoystickController::PlaySquare0(int magnitude)
{
	if (m_forcesEnabled)
		m_forceFeedback->PlaySquare0(m_joystick, magnitude);
}

// FUNCTION: FLATOUT 0x004fe100
// name: inferred - vtable slot 0xA8, replaces the playing surface effect with another
void JoystickController::PlaySurface(int force, int magnitude, int period)
{
	if (!m_forcesEnabled)
		return;
	switch (force)
	{
	case FORCE_SINE:
		if (m_forceFeedback->m_conditions.IsPlaying(m_joystick, CONDITION_UNK2))
			m_forceFeedback->StopCondition2(m_joystick);
		if (m_forceFeedback->m_surfaces.IsPlaying(m_joystick, SURFACE_SQUARE))
			m_forceFeedback->StopSquare(m_joystick);
		if (m_forceFeedback->m_surfaces.IsPlaying(m_joystick, SURFACE_PERIODIC))
			m_forceFeedback->StopPeriodic(m_joystick);
		m_forceFeedback->PlaySine(m_joystick, magnitude);
		break;
	case FORCE_SQUARE:
		if (m_forceFeedback->m_conditions.IsPlaying(m_joystick, CONDITION_UNK2))
			m_forceFeedback->StopCondition2(m_joystick);
		if (m_forceFeedback->m_surfaces.IsPlaying(m_joystick, SURFACE_SINE))
			m_forceFeedback->StopSine(m_joystick);
		if (m_forceFeedback->m_surfaces.IsPlaying(m_joystick, SURFACE_PERIODIC))
			m_forceFeedback->StopPeriodic(m_joystick);
		m_forceFeedback->PlaySquare(m_joystick, magnitude);
		break;
	case FORCE_CONDITION2:
		if (m_forceFeedback->m_surfaces.IsPlaying(m_joystick, SURFACE_SINE))
			m_forceFeedback->StopSine(m_joystick);
		if (m_forceFeedback->m_surfaces.IsPlaying(m_joystick, SURFACE_SQUARE))
			m_forceFeedback->StopSquare(m_joystick);
		if (m_forceFeedback->m_surfaces.IsPlaying(m_joystick, SURFACE_PERIODIC))
			m_forceFeedback->StopPeriodic(m_joystick);
		m_forceFeedback->PlayCondition2(m_joystick, magnitude);
		break;
	default:
		if (m_forceFeedback->m_surfaces.IsPlaying(m_joystick, SURFACE_SINE))
			m_forceFeedback->StopSine(m_joystick);
		if (m_forceFeedback->m_conditions.IsPlaying(m_joystick, CONDITION_UNK2))
			m_forceFeedback->StopCondition2(m_joystick);
		if (m_forceFeedback->m_surfaces.IsPlaying(m_joystick, SURFACE_SQUARE))
			m_forceFeedback->StopSquare(m_joystick);
		m_forceFeedback->PlayPeriodic(m_joystick, force, magnitude, period);
		break;
	}
}

// FUNCTION: FLATOUT 0x004fe310
// name: inferred - vtable slot 0xAC, stops the spring effect
void JoystickController::StopSpring()
{
	if (m_forceFeedback->m_joysticks.m_numForceAxes[m_joystick])
		m_forceFeedback->StopForce(m_joystick, FORCE_SPRING);
}

// FUNCTION: FLATOUT 0x004fe330
// name: inferred - vtable slot 0xB0, stops the constant force
void JoystickController::StopConstant()
{
	m_forceFeedback->StopConstant(m_joystick);
}

// FUNCTION: FLATOUT 0x004fe380
// name: inferred - vtable slot 0xB4, stops the damper effect
void JoystickController::StopDamper()
{
	if (m_forceFeedback->m_joysticks.m_numForceAxes[m_joystick])
		m_forceFeedback->StopForce(m_joystick, FORCE_DAMPER);
}

// FUNCTION: FLATOUT 0x004fe3a0
// name: inferred - vtable slot 0xB8, resumes the paused forces
void JoystickController::ResumeForces()
{
	m_forceFeedback->Resume(m_joystick);
}

// FUNCTION: FLATOUT 0x004fe3c0
// name: inferred - vtable slot 0xBC, stops the four forces that 0x4fe100 starts
void JoystickController::StopSurfaces()
{
	m_forceFeedback->StopPeriodic(m_joystick);
	m_forceFeedback->StopCondition2(m_joystick);
	m_forceFeedback->StopSine(m_joystick);
	m_forceFeedback->StopSquare(m_joystick);
}

// FUNCTION: FLATOUT 0x004fe480
// name: inferred - vtable slot 0xC0, stops the effect created in 0x4fc2d0
void JoystickController::StopSurface0()
{
	if (m_forceFeedback->m_surfaces.IsPlaying(m_joystick, SURFACE_UNK0))
		m_forceFeedback->m_surfaces.Stop(m_forceFeedback->m_joysticks.m_devices[m_joystick], m_joystick, SURFACE_UNK0);
}

// FUNCTION: FLATOUT 0x004fe4c0
// name: inferred - vtable slot 0xC4, returns the pause flag of this joystick
int JoystickController::IsPaused()
{
	return m_forceFeedback->m_paused[m_joystick];
}
