// File name: inferred (functions 0x4fd480..0x4fea30 in address order, vtable 0x667578).
#include "ForceFeedback.h"
#include <string.h>

GUID g_actionMapGuid = { 0x9f1145b0, 0xd3d1, 0x467a, { 0x90, 0xfb, 0x4b, 0xd3, 0xb0, 0x21, 0x10, 0xa3 } };

DIACTION g_deviceActions[NUM_DEVICE_ACTIONS] =
{
	{ 0, DIAXIS_DRIVINGR_STEER, 0, "Steer" },
	{ 1, DIAXIS_DRIVINGR_ACCEL_AND_BRAKE, 0, "Accelerate/Brake" },
	{ 2, DIAXIS_DRIVINGR_ACCELERATE, 0, "Accelerate" },
	{ 3, DIAXIS_DRIVINGR_BRAKE, 0, "Brake" },
	{ 4, DIBUTTON_DRIVINGR_BRAKE, 0, "Handbrake" },
	{ 5, DIBUTTON_DRIVINGR_BOOST, 0, "Nitro / Eject" },
	{ 6, DIBUTTON_DRIVINGR_VIEW, 0, "Change View" },
	{ 7, DIBUTTON_DRIVINGR_SHIFTUP, 0, "Shift Up" },
	{ 8, DIBUTTON_DRIVINGR_SHIFTDOWN, 0, "Shift Down" },
	{ 9, DIBUTTON_ANY(0), 0, "Reverse Camera" },
	{ 10, DIBUTTON_ANY(1), 0, "Reset" },
	{ 11, DIBUTTON_DRIVINGR_PAUSE, 0, "Pause" }
};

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

// FUNCTION: FLATOUT 0x004fd5a0
// name: inferred - vtable slot 0xD0, takes name and GUID of the joystick and reads its bindings
int JoystickController::Init(int index)
{
	m_index = index;
	strcpy(m_name, m_forceFeedback->m_joysticks.m_names[m_joystick]);
	m_guid = m_forceFeedback->m_joysticks.m_productGuids[m_joystick];
	m_initialized = 1;
	m_active = true;
	if (!LoadActionMap())
	{
		ResetActionMap();
		SaveActionMap();
	}
	m_forceFeedback->SetSensitivity(m_joystick, 100 - m_sensitivity);
	m_forceFeedback->m_joysticks.SetDeadZone(m_joystick, m_deadZone * 10);
	for (int i = 0; i < MAX_ACTIONS; i++)
		UpdateBindingName(i);
	memset(m_axisDown, 0, sizeof(m_axisDown));
	memset(m_axisPressed, 0, sizeof(m_axisPressed));
	return 1;
}

// FUNCTION: FLATOUT 0x004fd6e0
// name: inferred - vtable slot 0xD4, lets go of the shared ForceFeedback object, also expanded in the destructor 0x4fd550
void JoystickController::Release()
{
	if (m_initialized)
	{
		m_forceFeedback = NULL;
		m_initialized = 0;
		m_active = false;
	}
}

// FUNCTION: FLATOUT 0x004fd700
// name: inferred - vtable slot 0x04, takes over the options of the Control settings
void JoystickController::ClearInput()
{
	SetLayout(g_selectedController.m_layout);
	m_sensitivity = g_selectedController.m_sensitivity;
	m_deadZone = g_selectedController.m_deadzone;
	m_unk13C = g_selectedController.m_saturation;
	m_forceFeedback->SetSensitivity(m_joystick, 100 - m_sensitivity);
	m_forceFeedback->m_joysticks.SetDeadZone(m_joystick, m_deadZone * 10);
	ClearPressed();
	Unk08();
}

// FUNCTION: FLATOUT 0x004fd7a0
// name: inferred - vtable slot 0x08, stops the forces and takes over the force options
void JoystickController::Unk08()
{
	if (m_hasForces)
	{
		StopSurface0();
		ResumeForces();
		StopSpring();
		StopConstant();
		StopDamper();
		StopSurfaces();
		m_forcesEnabled = g_selectedController.m_forceFeedback && g_controllerManager->m_unk14;
		if (m_forcesEnabled)
		{
			SetAutoCenter(0);
			SetGain(g_selectedController.m_forceMagnitude);
		}
		else
			SetAutoCenter(1);
	}
	else
		m_forcesEnabled = 0;
}

// FUNCTION: FLATOUT 0x004fd850
// name: inferred - vtable slot 0x0C, see KeyboardController::ClearPressed
void JoystickController::ClearPressed()
{
	memset(m_axisPressed, 0, sizeof(m_axisPressed));
}

// FUNCTION: FLATOUT 0x004fd870
// name: inferred - vtable slot 0x14, turns the positions of the axes into pressed actions
int JoystickController::Poll()
{
	if (!m_forceFeedback->m_joysticks.m_devices[m_joystick])
	{
		m_active = false;
		return 0;
	}
	if (g_unk6BF350[m_joystick])
	{
		m_active = false;
		return 0;
	}
	m_active = true;
	for (int i = 0; i < MAX_ACTIONS; i++)
	{
		if (m_actionMap[i].m_type == BINDING_AXIS)
		{
			bool pressed = false;
			bool down = false;
			if (GetBindingValue(m_actionMap[i]) > 0.5f)
			{
				down = true;
				if (!m_axisDown[i])
					pressed = true;
			}
			m_axisDown[i] = down;
			m_axisPressed[i] = pressed;
		}
		else
		{
			m_axisDown[i] = false;
			m_axisPressed[i] = false;
		}
	}
	return 1;
}

// FUNCTION: FLATOUT 0x004fd920
// name: inferred - vtable slot 0x2C, the key of the keyboard counts too unless this device uses it for something
int JoystickController::IsActionDown(int action)
{
	unsigned char down = 0;
	Controller *keyboard = g_controllerManager->m_controllers[0];
	int key = keyboard->m_actionMap[action].m_code;
	if (!IsKeyBound(key))
		down = keyboard->IsActionDown(action);
	const ActionBinding &binding = m_actionMap[action];
	switch (binding.m_type)
	{
	case BINDING_KEY:
		down |= IsKeyDown(binding.m_code);
		break;
	case BINDING_AXIS:
		down |= m_axisDown[action];
		break;
	case BINDING_BUTTON:
		down |= m_forceFeedback->m_joysticks.IsButtonDown(m_joystick, binding.m_code);
		break;
	}
	return down;
}

// FUNCTION: FLATOUT 0x004fd9f0
// name: inferred - vtable slot 0x28, like IsActionDown for the moment of pressing
unsigned char JoystickController::IsActionPressed(int action)
{
	unsigned char pressed = 0;
	Controller *keyboard = g_controllerManager->m_controllers[0];
	int key = keyboard->m_actionMap[action].m_code;
	if (!IsKeyBound(key))
		pressed = keyboard->IsActionPressed(action);
	const ActionBinding &binding = m_actionMap[action];
	switch (binding.m_type)
	{
	case BINDING_KEY:
		pressed |= KeyboardController::IsKeyPressed(binding.m_code);
		break;
	case BINDING_AXIS:
		pressed |= m_axisPressed[action];
		break;
	case BINDING_BUTTON:
		pressed |= m_forceFeedback->m_joysticks.IsButtonPressed(m_joystick, binding.m_code);
		break;
	}
	return pressed;
}

// FUNCTION: FLATOUT 0x004fdad0
// name: inferred - vtable slot 0x38, the menu buttons of the keyboard count too
int JoystickController::IsMenuButtonPressed(int button)
{
	unsigned char action = m_menuButtons[button];
	Controller *keyboard = g_controllerManager->m_controllers[0];
	unsigned char keyboardAction = keyboard->m_menuButtons[button];
	int pressed = 0;
	if (keyboardAction != 0xFF)
	{
		int key = keyboard->m_actionMap[keyboardAction].m_code;
		if (!IsKeyBound(key))
			pressed = keyboard->IsActionPressed(keyboardAction);
	}
	if (action != 0xFF)
		pressed |= IsActionPressed(action);
	return pressed;
}

// FUNCTION: FLATOUT 0x004fdb50
// name: inferred - vtable slot 0x3C, like IsMenuButtonPressed
int JoystickController::IsMenuButtonDown(int button)
{
	unsigned char action = m_menuButtons[button];
	Controller *keyboard = g_controllerManager->m_controllers[0];
	unsigned char keyboardAction = keyboard->m_menuButtons[button];
	int down = 0;
	if (keyboardAction != 0xFF)
	{
		int key = keyboard->m_actionMap[keyboardAction].m_code;
		if (!IsKeyBound(key))
			down = keyboard->IsActionDown(keyboardAction);
	}
	if (action != 0xFF)
		down |= IsActionDown(action);
	return down;
}

// FUNCTION: FLATOUT 0x004fdbd0
// name: inferred - vtable slot 0x44, value of the action CONTROLLER_BUTTON_DOWN, an axis goes through the sensitivity curve
float JoystickController::Unk44()
{
	const ActionBinding &binding = m_actionMap[CONTROLLER_BUTTON_DOWN];
	if (binding.m_type == BINDING_AXIS)
	{
		float value = GetBindingValue(binding);
		if (value < 0.0f || value > 1.0f)
			return 0.0f;
		int index = (DWORD)((value + 1.0f) * 511.5f);
		if (index > 1023)
			index = 1023;
		return m_forceFeedback->m_unk220[m_joystick][index] * 0.0001f;
	}
	return GetBindingValue(binding);
}

// FUNCTION: FLATOUT 0x004fdc70
// name: inferred - vtable slot 0x48, the same for CONTROLLER_BUTTON_UP
float JoystickController::Unk48()
{
	const ActionBinding &binding = m_actionMap[CONTROLLER_BUTTON_UP];
	if (binding.m_type == BINDING_AXIS)
	{
		float value = GetBindingValue(binding);
		if (value < 0.0f || value > 1.0f)
			return 0.0f;
		int index = (DWORD)((value + 1.0f) * 511.5f);
		if (index > 1023)
			index = 1023;
		return m_forceFeedback->m_unk220[m_joystick][index] * 0.0001f;
	}
	return GetBindingValue(binding);
}

// FUNCTION: FLATOUT 0x004fdd10
// name: inferred - vtable slot 0x4C, right minus left; Controller +0x13C is the ControllerSaturation of the settings
float JoystickController::Unk4C()
{
	float result = 0.0f;
	if (m_actionMap[CONTROLLER_BUTTON_LEFT].m_type == BINDING_AXIS)
	{
		float value = GetBindingValue(m_actionMap[CONTROLLER_BUTTON_LEFT]);
		if (value <= 1.0f && value >= 0.0f)
		{
			value = (value - 0.5f) / (m_unk13C * 0.01f) + 0.5f;
			ClampToOne(value);
			int index = (DWORD)((value + 1.0f) * 511.5f);
			if (index > 1023)
				index = 1023;
			result = m_forceFeedback->m_unk220[m_joystick][index] * -0.0001f;
		}
	}
	else
		result = -GetBindingValue(m_actionMap[CONTROLLER_BUTTON_LEFT]);
	if (m_actionMap[CONTROLLER_BUTTON_RIGHT].m_type == BINDING_AXIS)
	{
		float value = GetBindingValue(m_actionMap[CONTROLLER_BUTTON_RIGHT]);
		if (value <= 1.0f && value >= 0.0f)
		{
			value = (value - 0.5f) / (m_unk13C * 0.01f) + 0.5f;
			ClampToOne(value);
			int index = (DWORD)((value + 1.0f) * 511.5f);
			if (index > 1023)
				index = 1023;
			result += m_forceFeedback->m_unk220[m_joystick][index] * 0.0001f;
		}
	}
	else
		result += GetBindingValue(m_actionMap[CONTROLLER_BUTTON_RIGHT]);
	return result;
}

// FUNCTION: FLATOUT 0x004fdee0
// name: inferred - vtable slot 0x40, returns whether the value comes from an axis
int JoystickController::GetAxis(int axis, float *value)
{
	switch (axis)
	{
	case 0:
		*value = Unk4C();
		return m_actionMap[CONTROLLER_BUTTON_LEFT].m_type == BINDING_AXIS && m_actionMap[CONTROLLER_BUTTON_RIGHT].m_type == BINDING_AXIS;
	case 1:
		*value = Unk48();
		return m_actionMap[CONTROLLER_BUTTON_UP].m_type == BINDING_AXIS;
	case 2:
		*value = Unk44();
		return m_actionMap[CONTROLLER_BUTTON_DOWN].m_type == BINDING_AXIS;
	}
	*value = 0.0f;
	return 0;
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

// FUNCTION: FLATOUT 0x004fe4e0
// name: inferred - vtable slot 0xC8, set in the constructor for the Microsoft SideWinder Force devices
int JoystickController::UnkC8()
{
	return m_unk8E4;
}

// FUNCTION: FLATOUT 0x004fe4f0
// name: inferred - vtable slot 0x5C, asks DirectInput which axes and buttons the maker of the device gives to a racing game
void JoystickController::ResetActionMap()
{
	Controller::ResetActionMap();
	if (m_type == 3)
	{
		m_deadZone = 0;
		m_sensitivity = 90;
		m_unk13C = 90;
	}
	else
	{
		m_deadZone = 50;
		m_sensitivity = 80;
		m_unk13C = 90;
	}
	LPDIRECTINPUTDEVICE8 device = m_forceFeedback->m_joysticks.m_devices[m_joystick];
	if (!device)
		return;
	DIDEVICEINSTANCE deviceInstance;
	deviceInstance.dwSize = sizeof(deviceInstance);
	if (FAILED(device->GetDeviceInfo(&deviceInstance)))
		return;
	DIACTIONFORMAT format;
	memset(&format, 0, sizeof(format));
	format.dwSize = sizeof(format);
	format.dwActionSize = sizeof(DIACTION);
	format.dwDataSize = NUM_DEVICE_ACTIONS * sizeof(DWORD);
	format.dwNumActions = NUM_DEVICE_ACTIONS;
	format.guidActionMap = g_actionMapGuid;
	format.dwGenre = DIVIRTUAL_DRIVING_RACE;
	format.rgoAction = g_deviceActions;
	format.lAxisMin = -10000;
	format.lAxisMax = 10000;
	format.dwBufferSize = 0;
	if (FAILED(device->BuildActionMap(&format, NULL, DIDBAM_HWDEFAULTS)))
		return;
	for (int i = 0; i < NUM_DEVICE_ACTIONS; i++)
	{
		if (g_deviceActions[i].dwHow != DIAH_UNMAPPED && g_deviceActions[i].dwHow != DIAH_ERROR)
		{
			DIDEVICEOBJECTINSTANCE instance;
			instance.dwSize = sizeof(instance);
			if (FAILED(device->GetObjectInfo(&instance, g_deviceActions[i].dwObjID, DIPH_BYID)))
				continue;
			int code = DIDFT_GETINSTANCE(instance.dwType);
			bool isAxis = true;
			if (instance.guidType == GUID_XAxis)
				code = 0;
			else if (instance.guidType == GUID_YAxis)
				code = 1;
			else if (instance.guidType == GUID_ZAxis)
				code = 2;
			else if (instance.guidType == GUID_RxAxis)
				code = 3;
			else if (instance.guidType == GUID_RyAxis)
				code = 4;
			else if (instance.guidType == GUID_RzAxis)
				code = 5;
			else if (instance.guidType == GUID_Slider)
				code = code < 2 ? code + 6 : 6;
			else if (instance.guidType == GUID_Button)
				isAxis = false;
			else
				continue;
			if (isAxis)
			{
				switch (i)
				{
				case 0:
					m_actionMap[CONTROLLER_BUTTON_LEFT].m_code = code;
					m_actionMap[CONTROLLER_BUTTON_LEFT].m_type = BINDING_AXIS;
					m_actionMap[CONTROLLER_BUTTON_LEFT].m_restPosition = 0;
					m_actionMap[CONTROLLER_BUTTON_LEFT].m_position = -10000;
					m_actionMap[CONTROLLER_BUTTON_RIGHT].m_code = code;
					m_actionMap[CONTROLLER_BUTTON_RIGHT].m_type = BINDING_AXIS;
					m_actionMap[CONTROLLER_BUTTON_RIGHT].m_restPosition = 0;
					m_actionMap[CONTROLLER_BUTTON_RIGHT].m_position = 10000;
					break;
				case 2:
					m_actionMap[CONTROLLER_BUTTON_UP].m_code = code;
					m_actionMap[CONTROLLER_BUTTON_UP].m_type = BINDING_AXIS;
					m_actionMap[CONTROLLER_BUTTON_UP].m_restPosition = 10000;
					m_actionMap[CONTROLLER_BUTTON_UP].m_position = -10000;
					break;
				case 3:
					m_actionMap[CONTROLLER_BUTTON_DOWN].m_code = code;
					m_actionMap[CONTROLLER_BUTTON_DOWN].m_type = BINDING_AXIS;
					m_actionMap[CONTROLLER_BUTTON_DOWN].m_restPosition = 10000;
					m_actionMap[CONTROLLER_BUTTON_DOWN].m_position = -10000;
					break;
				case 1:
					m_actionMap[CONTROLLER_BUTTON_UP].m_code = code;
					m_actionMap[CONTROLLER_BUTTON_UP].m_type = BINDING_AXIS;
					m_actionMap[CONTROLLER_BUTTON_UP].m_restPosition = 0;
					m_actionMap[CONTROLLER_BUTTON_UP].m_position = -10000;
					m_actionMap[CONTROLLER_BUTTON_DOWN].m_code = code;
					m_actionMap[CONTROLLER_BUTTON_DOWN].m_type = BINDING_AXIS;
					m_actionMap[CONTROLLER_BUTTON_DOWN].m_restPosition = 0;
					m_actionMap[CONTROLLER_BUTTON_DOWN].m_position = 10000;
					break;
				}
			}
			else
			{
				switch (i)
				{
				case 4:
					m_actionMap[CONTROLLER_BUTTON_A].m_code = code;
					m_actionMap[CONTROLLER_BUTTON_A].m_type = BINDING_BUTTON;
					m_actionMap[CONTROLLER_BUTTON_A].m_restPosition = 0;
					m_actionMap[CONTROLLER_BUTTON_A].m_position = 0;
					break;
				case 5:
					m_actionMap[CONTROLLER_BUTTON_B].m_code = code;
					m_actionMap[CONTROLLER_BUTTON_B].m_type = BINDING_BUTTON;
					m_actionMap[CONTROLLER_BUTTON_B].m_restPosition = 0;
					m_actionMap[CONTROLLER_BUTTON_B].m_position = 0;
					break;
				case 6:
					m_actionMap[CONTROLLER_BUTTON_Y].m_code = code;
					m_actionMap[CONTROLLER_BUTTON_Y].m_type = BINDING_BUTTON;
					m_actionMap[CONTROLLER_BUTTON_Y].m_restPosition = 0;
					m_actionMap[CONTROLLER_BUTTON_Y].m_position = 0;
					break;
				case 7:
					m_actionMap[CONTROLLER_BUTTON_RIGHT_TRIGGER].m_code = code;
					m_actionMap[CONTROLLER_BUTTON_RIGHT_TRIGGER].m_type = BINDING_BUTTON;
					m_actionMap[CONTROLLER_BUTTON_RIGHT_TRIGGER].m_restPosition = 0;
					m_actionMap[CONTROLLER_BUTTON_RIGHT_TRIGGER].m_position = 0;
					break;
				case 8:
					m_actionMap[CONTROLLER_BUTTON_LEFT_TRIGGER].m_code = code;
					m_actionMap[CONTROLLER_BUTTON_LEFT_TRIGGER].m_type = BINDING_BUTTON;
					m_actionMap[CONTROLLER_BUTTON_LEFT_TRIGGER].m_restPosition = 0;
					m_actionMap[CONTROLLER_BUTTON_LEFT_TRIGGER].m_position = 0;
					break;
				case 9:
					m_actionMap[CONTROLLER_BUTTON_EXTRA1].m_code = code;
					m_actionMap[CONTROLLER_BUTTON_EXTRA1].m_type = BINDING_BUTTON;
					m_actionMap[CONTROLLER_BUTTON_EXTRA1].m_restPosition = 0;
					m_actionMap[CONTROLLER_BUTTON_EXTRA1].m_position = 0;
					break;
				case 10:
					m_actionMap[CONTROLLER_BUTTON_EXTRA2].m_code = code;
					m_actionMap[CONTROLLER_BUTTON_EXTRA2].m_type = BINDING_BUTTON;
					m_actionMap[CONTROLLER_BUTTON_EXTRA2].m_restPosition = 0;
					m_actionMap[CONTROLLER_BUTTON_EXTRA2].m_position = 0;
					break;
				case 11:
					m_actionMap[CONTROLLER_BUTTON_SELECT].m_code = code;
					m_actionMap[CONTROLLER_BUTTON_SELECT].m_type = BINDING_BUTTON;
					m_actionMap[CONTROLLER_BUTTON_SELECT].m_restPosition = 0;
					m_actionMap[CONTROLLER_BUTTON_SELECT].m_position = 0;
					break;
				}
			}
		}
	}
	for (int action = 0; action < MAX_ACTIONS; action++)
		UpdateBindingName(action);
}

// FUNCTION: FLATOUT 0x004fe9e0
// name: inferred - vtable slot 0x60, keeps the state of the device to compare it in Remap
void JoystickController::RemapBegin(int action)
{
	ForceFeedback *forceFeedback = m_forceFeedback;
	forceFeedback->Read();
	m_remapAction = action;
	DIJOYSTATE2 *state = &m_remapState;
	*state = forceFeedback->m_state[m_joystick];
	m_unk8B4 = 0;
}

// FUNCTION: FLATOUT 0x004fea30
// name: inferred - vtable slot 0x64, binds the action to the first key, button or axis that is used
int JoystickController::Remap()
{
	int action = m_remapAction;
	if (action == -1)
		return CONTROLLER_REMAP_ERROR;
	int key = KeyboardController::FindPressedKey();
	if (key)
	{
		ActionBinding &binding = m_actionMap[action];
		binding.m_code = key;
		binding.m_type = BINDING_KEY;
		binding.m_restPosition = 0;
		binding.m_position = 0;
		RemoveOtherBindings(m_remapAction);
		m_remapAction = -1;
		return CONTROLLER_REMAP_DONE;
	}
	for (int button = 0; button < 128; button++)
	{
		if (m_forceFeedback->m_joysticks.IsButtonPressed(m_joystick, button))
		{
			ActionBinding &binding = m_actionMap[action];
			binding.m_code = button;
			binding.m_type = BINDING_BUTTON;
			binding.m_restPosition = 0;
			binding.m_position = 0;
			RemoveOtherBindings(m_remapAction);
			m_remapAction = -1;
			return CONTROLLER_REMAP_DONE;
		}
	}
	const DIJOYSTATE2 *state = &m_forceFeedback->m_state[m_joystick];
	const LONG *before = &m_remapState.lX;
	const LONG *now = &state->lX;
	int axis = -1;
	int numMoved = 0;
	for (int i = 0; i < 8; i++)
	{
		if (GetAxisDirection(before[i]) != GetAxisDirection(now[i]))
		{
			if (axis == -1)
				axis = i;
			numMoved++;
		}
	}
	if (numMoved > 1)
	{
		if (m_unk8B4)
			return CONTROLLER_REMAP_ERROR;
		m_remapState = *state;
		m_unk8B4 = 1;
		return CONTROLLER_REMAP_PENDING;
	}
	if (axis == -1)
		return CONTROLLER_REMAP_PENDING;
	ActionBinding &binding = m_actionMap[action];
	binding.m_type = BINDING_AXIS;
	binding.m_code = axis;
	binding.m_restPosition = GetAxisDirection(before[axis]) * 10000;
	if (binding.m_restPosition)
		binding.m_position = -binding.m_restPosition;
	else
		binding.m_position = GetAxisDirection(now[axis]) * 10000;
	RemoveOtherBindings(m_remapAction);
	m_remapAction = -1;
	return CONTROLLER_REMAP_DONE;
}

// FUNCTION: FLATOUT 0x004fed80
// name: inferred - 0..1: key or button up or down, or the way of an axis from its rest position to the bound one
float JoystickController::GetBindingValue(const ActionBinding &binding)
{
	switch (binding.m_type)
	{
	case BINDING_KEY:
		return IsKeyDown(binding.m_code) ? 1.0f : 0.0f;
	case BINDING_AXIS:
		{
			int position = (&m_forceFeedback->m_state[m_joystick].lX)[binding.m_code];
			return (float)(position - binding.m_restPosition) / (binding.m_position - binding.m_restPosition);
		}
	case BINDING_BUTTON:
		if (m_forceFeedback->m_joysticks.m_state[m_joystick].rgbButtons[binding.m_code] & 0x80)
			return 1.0f;
		break;
	default:
		return 0.0f;
	}
	return 0.0f;
}
