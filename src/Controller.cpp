// Common part of the input devices, and the keyboard.
// File name: inferred - see Controller.h.
#include "Controller.h"
#include "ForceFeedback.h"
#include "File.h"
#include "Memory.h"
#include "RenderDevice.h"
#include <stdio.h>
#include <string.h>
#include <stdexcept>

const unsigned char g_defaultMenuButtons[MAX_MENU_BUTTONS] = { 12, 13, 10, 11, 0, 18, 19, 4, 1, 3, 5, 9 };

const unsigned char *g_menuButtonMaps[MAX_LAYOUTS] = { g_defaultMenuButtons };

ActionBinding g_defaultActionMap[MAX_ACTIONS + 1] =
{
	{ CONTROLLER_BUTTON_A, VK_SPACE },
	{ CONTROLLER_BUTTON_B, VK_CONTROL },
	{ CONTROLLER_BUTTON_X, 0 },
	{ CONTROLLER_BUTTON_Y, 'C' },
	{ CONTROLLER_BUTTON_EXTRA1, 'B' },
	{ CONTROLLER_BUTTON_EXTRA2, 'R' },
	{ CONTROLLER_BUTTON_EXTRA3, VK_END },
	{ CONTROLLER_BUTTON_EXTRA4, 0 },
	{ CONTROLLER_BUTTON_START, VK_RETURN },
	{ CONTROLLER_BUTTON_SELECT, VK_ESCAPE },
	{ CONTROLLER_BUTTON_UP, VK_UP },
	{ CONTROLLER_BUTTON_DOWN, VK_DOWN },
	{ CONTROLLER_BUTTON_LEFT, VK_LEFT },
	{ CONTROLLER_BUTTON_RIGHT, VK_RIGHT },
	{ 14, 0 },
	{ 15, 0 },
	{ 16, 0 },
	{ 17, 0 },
	{ CONTROLLER_BUTTON_LEFT_TRIGGER, 'Z' },
	{ CONTROLLER_BUTTON_RIGHT_TRIGGER, 'A' },
	{ -1, -1 }
};

KeyName g_keyNames[31] =
{
	{ 0, "---" },
	{ VK_SPACE, "SPACE" },
	{ VK_CONTROL, "CONTROL" },
	{ VK_RETURN, "RETURN" },
	{ VK_ESCAPE, "ESCAPE" },
	{ VK_UP, "UP" },
	{ VK_DOWN, "DOWN" },
	{ VK_LEFT, "LEFT" },
	{ VK_RIGHT, "RIGHT" },
	{ VK_SHIFT, "SHIFT" },
	{ VK_HOME, "HOME" },
	{ VK_END, "END" },
	{ VK_PRIOR, "PAGE UP" },
	{ VK_NEXT, "PAGE DOWN" },
	{ VK_INSERT, "INSERT" },
	{ VK_DELETE, "DELETE" },
	{ VK_MULTIPLY, "*" },
	{ VK_ADD, "+" },
	{ VK_SUBTRACT, "-" },
	{ VK_DECIMAL, "," },
	{ VK_DIVIDE, "%" },
	{ VK_NUMPAD0, "NUMPAD 0" },
	{ VK_NUMPAD1, "NUMPAD 1" },
	{ VK_NUMPAD2, "NUMPAD 2" },
	{ VK_NUMPAD3, "NUMPAD 3" },
	{ VK_NUMPAD4, "NUMPAD 4" },
	{ VK_NUMPAD5, "NUMPAD 5" },
	{ VK_NUMPAD6, "NUMPAD 6" },
	{ VK_NUMPAD7, "NUMPAD 7" },
	{ VK_NUMPAD8, "NUMPAD 8" },
	{ VK_NUMPAD9, "NUMPAD 9" },
};

const char *g_axisNames[8] = { "X-AXIS", "Y-AXIS", "Z-AXIS", "RX-AXIS", "RY-AXIS", "RZ-AXIS", "U-AXIS", "V-AXIS" };

int g_bindableKeys[28] =
{
	VK_SPACE,
	VK_CONTROL,
	VK_UP,
	VK_DOWN,
	VK_LEFT,
	VK_RIGHT,
	VK_SHIFT,
	VK_HOME,
	VK_END,
	VK_PRIOR,
	VK_NEXT,
	VK_INSERT,
	VK_DELETE,
	VK_MULTIPLY,
	VK_ADD,
	VK_SUBTRACT,
	VK_DECIMAL,
	VK_DIVIDE,
	VK_NUMPAD0,
	VK_NUMPAD1,
	VK_NUMPAD2,
	VK_NUMPAD3,
	VK_NUMPAD4,
	VK_NUMPAD5,
	VK_NUMPAD6,
	VK_NUMPAD7,
	VK_NUMPAD8,
	VK_NUMPAD9,
};

unsigned char KeyboardController::s_mouseLeftDown;
unsigned char KeyboardController::s_mouseLeftPressed;
unsigned char KeyboardController::s_mouseRightDown;
unsigned char KeyboardController::s_mouseRightPressed;
unsigned char KeyboardController::s_pressed[NUM_KEYS];
unsigned char KeyboardController::s_keys[NUM_KEYS];
HHOOK KeyboardController::s_hook;
int KeyboardController::s_unk6C00B4;
int KeyboardController::s_unk6BEE2C;
int KeyboardController::s_unk6BEE30;
HKL KeyboardController::s_layout;
unsigned char KeyboardController::s_unk6BEE38[NUM_KEYS];
int KeyboardController::s_unk6BEF48;
int KeyboardController::s_unk6C00AC;
int KeyboardController::s_numKeysDown;
int g_actionMapVersion = 0x10002;
ControllerManager *g_controllerManager;
SelectedController g_selectedController;
HWND g_window;

// FUNCTION: FLATOUT 0x004f1360
// name: inferred - creates the keyboard and up to two joysticks, and finds the selected one
int ControllerManager::Init()
{
	m_numControllers = 3;
	m_lastController = 0;
	m_unk8 = 1;

	KeyboardController *keyboard = new KeyboardController;
	keyboard->Init(0);
	m_controllers[0] = keyboard;
	m_numControllers = 1;

	ForceFeedback *forceFeedback = new ForceFeedback(g_window);
	m_forceFeedback = forceFeedback;
	if (forceFeedback->m_joysticks.m_devices[0] && !g_unk6BF350[0])
	{
		JoystickController *joystick = new JoystickController(forceFeedback, 0);
		joystick->Init(1);
		m_controllers[1] = joystick;
		m_numControllers = 2;
		if (forceFeedback->m_joysticks.m_devices[1] && !g_unk6BF350[1])
		{
			joystick = new JoystickController(forceFeedback, 1);
			joystick->Init(2);
			m_controllers[2] = joystick;
			m_numControllers = 3;
		}
	}
	else
	{
		delete forceFeedback;
		m_forceFeedback = NULL;
	}

	unsigned int i;
	for (i = 0; i < m_numControllers; i++)
	{
		if (m_controllers[i]->m_guid == g_selectedController.m_guid)
		{
			g_selectedController.m_index = i;
			break;
		}
	}
	if (i == m_numControllers)
	{
		g_selectedController.m_guid = keyboard->m_guid;
		g_selectedController.m_index = 0;
		strcpy(g_selectedController.m_guidText, GuidToString((const unsigned char *)&g_selectedController.m_guid));
	}
	m_initialized = 1;
	return 1;
}

// FUNCTION: FLATOUT 0x004f1570
// name: inferred - counterpart of Init, deletes the devices
void ControllerManager::Release()
{
	if (!m_initialized)
		return;
	for (unsigned int i = 0; i < m_numControllers; i++)
	{
		m_controllers[i]->Release();
		delete m_controllers[i];
	}
	delete m_forceFeedback;
	m_forceFeedback = NULL;
	m_initialized = 0;
}

// FUNCTION: FLATOUT 0x004f1620
// name: inferred - polls every device, then reads the joysticks
void ControllerManager::Poll()
{
	for (unsigned int i = 0; i < m_numControllers; i++)
		m_controllers[i]->Poll();
	if (m_forceFeedback)
		m_forceFeedback->Read();
}

// FUNCTION: FLATOUT 0x004f1650
// name: inferred - calls slot 0x0C of every device
void ControllerManager::ClearPressed()
{
	for (unsigned int i = 0; i < m_numControllers; i++)
		m_controllers[i]->ClearPressed();
}

// FUNCTION: FLATOUT 0x004f1670
// name: inferred - calls slot 0x04 of every device and empties the key queue
void ControllerManager::ClearInput()
{
	for (unsigned int i = 0; i < m_numControllers; i++)
		m_controllers[i]->ClearInput();
	while (!m_keys.empty())
		m_keys.pop_front();
}

// FUNCTION: FLATOUT 0x004f16c0
// name: inferred - asks every device and remembers the last one that answered yes
int ControllerManager::IsMenuActionPressed(int action)
{
	int result = 0;
	if (m_collectKeys)
		return 0;
	for (unsigned int i = 0; i < m_numControllers; i++)
	{
		int pressed = m_controllers[i]->IsMenuActionPressed(action);
		if (pressed)
			m_lastController = i;
		result |= pressed;
	}
	return result;
}

// FUNCTION: FLATOUT 0x004f1710
// name: inferred - like IsMenuActionPressed, also while an action is being bound
int ControllerManager::IsActionPressed(int action)
{
	int result = 0;
	if (m_collectKeys)
		return 0;
	for (unsigned int i = 0; i < m_numControllers; i++)
	{
		int pressed = m_controllers[i]->IsActionPressed(action);
		if (pressed)
			m_lastController = i;
		result |= pressed;
	}
	return result;
}

// FUNCTION: FLATOUT 0x004f1760
// name: inferred - called by the keyboard hook 0x4fb170
void ControllerManager::AddKey(KeyInput key)
{
	if (m_collectKeys)
		m_keys.push_back(key);
}

// FUNCTION: FLATOUT 0x004f2a50
// name: inferred - returns the table of bindings, the keyboard always uses the fixed one here
ActionBinding *Controller::GetActionMap()
{
	if (m_type == CONTROLLER_TYPE_KEYBOARD)
		return g_defaultActionMap;
	return m_actionMap;
}

// FUNCTION: FLATOUT 0x004f2a70
// name: inferred - clears every other action that has the same binding
void Controller::RemoveOtherBindings(int action)
{
	UpdateBindingName(action);
	const ActionBinding &binding = m_actionMap[action];
	for (int i = 0; i < MAX_ACTIONS; i++)
	{
		if (i != action && m_actionMap[i].m_code == binding.m_code && m_actionMap[i].m_type == binding.m_type &&
			m_actionMap[i].m_restPosition == binding.m_restPosition && m_actionMap[i].m_position == binding.m_position)
		{
			m_actionMap[i].m_code = 0;
			m_actionMap[i].m_type = BINDING_KEY;
			m_actionMap[i].m_restPosition = 0;
			m_actionMap[i].m_position = 0;
			UpdateBindingName(i);
		}
	}
}

// FUNCTION: FLATOUT 0x004f2af0
// name: inferred - writes the text for a binding, shown by the script function GetButtonName
void Controller::UpdateBindingName(int action)
{
	switch (m_actionMap[action].m_type)
	{
	case BINDING_KEY:
		{
			int key = m_actionMap[action].m_code;
			if ((key >= 'A' && key <= 'Z') || (key >= '0' && key <= '9'))
			{
				sprintf(m_bindingNames[action], "%c", key);
				return;
			}
			for (int i = 0; i < sizeof(g_keyNames) / sizeof(g_keyNames[0]); i++)
			{
				if (g_keyNames[i].m_key == key)
				{
					sprintf(m_bindingNames[action], "%s", g_keyNames[i].m_name);
					return;
				}
			}
			sprintf(m_bindingNames[action], "---");
		}
		break;
	case BINDING_AXIS:
		{
			int axis = m_actionMap[action].m_code;
			int offset = m_actionMap[action].m_position - m_actionMap[action].m_restPosition;
			sprintf(m_bindingNames[action], "%s %s", g_axisNames[axis], offset < 0 ? "LEFT" : "RIGHT");
		}
		break;
	case BINDING_BUTTON:
		sprintf(m_bindingNames[action], "BUTTON %i", m_actionMap[action].m_code + 1);
		break;
	}
}

// FUNCTION: FLATOUT 0x004f2bf0
// name: inferred - from the file of this device in the folder Savegame, the opposite of 0x4f2d20
int Controller::LoadActionMap()
{
	char path[MAX_PATH];
	int loaded = 0;
	sprintf(path, "Savegame\\am%s.dat", GuidToString((const unsigned char *)&m_guid));
	if (FileExists(path, FILE_NOT_IN_ARCHIVE))
	{
		{
			File file(path, FILE_NOT_IN_ARCHIVE | FILE_UNK8 | STREAM_READ);
			if (file.GetSize() == ACTION_MAP_FILE_SIZE)
			{
				int version;
				file.Read(&version, sizeof(version));
				if (version == g_actionMapVersion)
				{
					file.Read(&m_sensitivity, sizeof(m_sensitivity));
					file.Read(&m_deadZone, sizeof(m_deadZone));
					file.Read(&m_unk13C, sizeof(m_unk13C));
					file.Read(m_actionMap, sizeof(m_actionMap));
					loaded = 1;
				}
			}
			file.Close();
		}
		if (loaded)
		{
			for (int i = 0; i < MAX_ACTIONS; i++)
				UpdateBindingName(i);
		}
	}
	return loaded;
}

// FUNCTION: FLATOUT 0x004f2d20
// name: inferred - writes the bindings and three settings to the file of this device in the folder Savegame
int Controller::SaveActionMap()
{
	char path[MAX_PATH];
	sprintf(path, "Savegame\\am%s.dat", GuidToString((const unsigned char *)&m_guid));
	File file;
	file.Open(path, FILE_UNK8 | STREAM_WRITE);
	file.Write(&g_actionMapVersion, sizeof(g_actionMapVersion));
	file.Write(&m_sensitivity, sizeof(m_sensitivity));
	file.Write(&m_deadZone, sizeof(m_deadZone));
	file.Write(&m_unk13C, sizeof(m_unk13C));
	file.Write(m_actionMap, sizeof(m_actionMap));
	file.Close();
	return 1;
}

// FUNCTION: FLATOUT 0x004f2e20
// name: inferred - called by the script function ResetActionMap 0x464a40
void Controller::ResetActionMap()
{
	memset(m_actionMap, 0, sizeof(m_actionMap));
	for (int i = 0; g_defaultActionMap[i].m_action != -1 && g_defaultActionMap[i].m_code != -1 && i < MAX_ACTIONS; i++)
	{
		int action = g_defaultActionMap[i].m_action;
		m_actionMap[action].m_action = action;
		m_actionMap[action].m_code = g_defaultActionMap[i].m_code;
		m_actionMap[action].m_type = BINDING_KEY;
	}
	m_sensitivity = 50;
	m_deadZone = 0;
	m_unk13C = 100;
	for (int action = 0; action < MAX_ACTIONS; action++)
		UpdateBindingName(action);
}

// FUNCTION: FLATOUT 0x004f2eb0
// name: inferred - called by the script function SetControllerLayout 0x464ae0
void Controller::SetLayout(int layout)
{
	if (layout < 0 || layout >= MAX_LAYOUTS)
		layout = 0;
	m_layout = layout;
	memcpy(m_menuButtons, g_menuButtonMaps[layout], sizeof(m_menuButtons));
}

// FUNCTION: FLATOUT 0x004f2ef0
// name: inferred - like IsActionPressed, but nothing is pressed while an action is being bound
unsigned char Controller::IsMenuActionPressed(int action)
{
	if (m_remapAction == -1)
		return IsActionPressed(action);
	return 0;
}

// FUNCTION: FLATOUT 0x004f2f10
// name: inferred - 0 is an analog value, 1 and 2 come from buttons
int Controller::GetAxis(int axis, float *value)
{
	switch (axis)
	{
	case 0:
		*value = Unk4C();
		return 0;
	case 1:
		*value = IsMenuButtonDown(2) ? 1.0f : 0.0f;
		return 0;
	case 2:
		*value = IsMenuButtonDown(3) ? 1.0f : 0.0f;
		return 0;
	}
	*value = 0.0f;
	return 0;
}

// FUNCTION: FLATOUT 0x004fad50
// name: string - KeyboardController, see the class
KeyboardController::KeyboardController()
{
	m_unk11C = 0;
	m_hasForces = 0;
	m_type = CONTROLLER_TYPE_KEYBOARD;
	m_unk120 = 1;
	memset(&m_guid, 0, sizeof(m_guid));
	strcpy(m_name, "Keyboard");
}

// FUNCTION: FLATOUT 0x004fae10
// name: string - KeyboardController, "Unable to hook keyboard" 0x66754c; the function name is ours
int KeyboardController::Init(int index)
{
	m_index = index;
	memset(s_keys, 0, sizeof(s_keys));
	memset(s_pressed, 0, sizeof(s_pressed));
	if (!s_hook)
	{
		s_hook = SetWindowsHookEx(WH_KEYBOARD, KeyboardHook, NULL, GetCurrentThreadId());
		if (!s_hook)
			throw std::runtime_error("KeyboardController::Unable to hook keyboard");
	}
	s_layout = GetKeyboardLayout(0);
	memset(s_unk6BEE38, 0, sizeof(s_unk6BEE38));
	s_unk6BEF48 = 0;
	s_numKeysDown = 0;
	m_initialized = 1;
	m_active = true;
	if (!LoadActionMap())
	{
		ResetActionMap();
		SaveActionMap();
	}
	for (int i = 0; i < MAX_ACTIONS; i++)
		UpdateBindingName(i);
	return 1;
}

// FUNCTION: FLATOUT 0x004faf70
// name: inferred - removes the keyboard hook that 0x4fae10 installs
void KeyboardController::Release()
{
	if (m_initialized)
	{
		if (s_hook)
			UnhookWindowsHookEx(s_hook);
		s_hook = NULL;
		s_unk6C00B4 = 0;
		m_initialized = 0;
		m_active = false;
	}
}

// FUNCTION: FLATOUT 0x004fafb0
// name: inferred - forgets pressed keys and the state of the mouse buttons
void KeyboardController::ClearInput()
{
	memset(s_pressed, 0, sizeof(s_pressed));
	s_mouseLeftDown = s_mouseRightDown = s_mouseLeftPressed = s_mouseRightPressed = 0;
}

// FUNCTION: FLATOUT 0x004fafe0
// name: inferred - forgets pressed keys and mouse buttons
void KeyboardController::ClearPressed()
{
	memset(s_pressed, 0, sizeof(s_pressed));
	s_mouseLeftPressed = s_mouseRightPressed = 0;
}

// FUNCTION: FLATOUT 0x004fb000
// name: inferred - tests the state array of the keys
int KeyboardController::IsActionDown(int action)
{
	int key = m_actionMap[action].m_code;
	int down = key ? s_keys[key] & 0x80 : 0;
	if (action == CONTROLLER_BUTTON_EXTRA3)
		down |= s_mouseLeftDown;
	else if (action == CONTROLLER_BUTTON_EXTRA4)
		down |= s_mouseRightDown;
	return down;
}

// FUNCTION: FLATOUT 0x004fb050
// name: inferred - tests the counters of pressed keys
unsigned char KeyboardController::IsActionPressed(int action)
{
	int key = m_actionMap[action].m_code;
	unsigned char pressed = key ? s_pressed[key] : 0;
	if (action == CONTROLLER_BUTTON_EXTRA3)
		pressed |= s_mouseLeftPressed;
	else if (action == CONTROLLER_BUTTON_EXTRA4)
		pressed |= s_mouseRightPressed;
	return pressed;
}

// FUNCTION: FLATOUT 0x004fb090
// name: inferred - as in the base class, with the fixed bindings of GetActionMap
unsigned char KeyboardController::IsMenuActionPressed(int action)
{
	if (m_remapAction != -1)
		return 0;
	int key = GetActionMap()[action].m_code;
	unsigned char pressed = key ? s_pressed[key] : 0;
	if (action == CONTROLLER_BUTTON_EXTRA3)
		pressed |= s_mouseLeftPressed;
	else if (action == CONTROLLER_BUTTON_EXTRA4)
		pressed |= s_mouseRightPressed;
	return pressed;
}

// FUNCTION: FLATOUT 0x004fb0e0
// name: inferred - translates a menu button to its action
int KeyboardController::IsMenuButtonPressed(int button)
{
	unsigned char action = m_menuButtons[button];
	if (action == 0xFF)
		return 0;
	return IsActionPressed(action);
}

// FUNCTION: FLATOUT 0x004fb110
// name: inferred - translates a menu button to its action
int KeyboardController::IsMenuButtonDown(int button)
{
	unsigned char action = m_menuButtons[button];
	if (action == 0xFF)
		return 0;
	return IsActionDown(action);
}

// FUNCTION: FLATOUT 0x004fb130
// name: inferred - vtable slot 0x54, a position on the screen as 1 to -1 from one side to the other
float KeyboardController::Unk54()
{
	return -(s_unk6BEE30 / (g_renderDevice->m_width * 0.5f) - 1.0f);
}

// FUNCTION: FLATOUT 0x004fb150
// name: inferred - vtable slot 0x58, the same for the height
float KeyboardController::Unk58()
{
	return -(s_unk6BEE2C / (g_renderDevice->m_height * 0.5f) - 1.0f);
}

// FUNCTION: FLATOUT 0x004fb170
// name: inferred - installed by 0x4fae10, keeps the state of all keys and passes characters on while text is typed
LRESULT CALLBACK KeyboardHook(int code, WPARAM key, LPARAM flags)
{
	if (code < 0)
		return CallNextHookEx(KeyboardController::s_hook, code, key, flags);
	int virtualKey = key & 0xFF;
	if (flags & 0x80000000)
	{
		if (KeyboardController::s_keys[virtualKey] & 0x80)
			KeyboardController::s_numKeysDown--;
		KeyboardController::s_keys[virtualKey] &= 0x7F;
	}
	else
	{
		if (KeyboardController::s_unk6C00AC || !(flags & 0x40000000))
		{
			if (!(KeyboardController::s_keys[virtualKey] & 0x80))
				KeyboardController::s_numKeysDown++;
			KeyboardController::s_keys[virtualKey] = (KeyboardController::s_keys[virtualKey] ^ 1) | 0x80;
			KeyboardController::s_pressed[virtualKey]++;
		}
		if (g_controllerManager->m_collectKeys)
		{
			WORD characters[8];
			memset(characters, 0, sizeof(characters));
			int count = ToAscii(virtualKey, flags, KeyboardController::s_keys, characters, 0);
			KeyInput input;
			switch (count)
			{
			default:
				for (int i = 0; i < count; i++)
				{
					input.m_character = characters[i];
					input.m_key = 0;
					input.m_flags = 0;
					g_controllerManager->AddKey(input);
				}
				break;
			case 0:
				input.m_character = 0;
				input.m_key = virtualKey;
				input.m_flags = flags;
				g_controllerManager->AddKey(input);
				break;
			case -1:
				input.m_character = characters[0];
				input.m_key = 0;
				input.m_flags = 0;
				g_controllerManager->AddKey(input);
				break;
			}
		}
	}
	return CallNextHookEx(KeyboardController::s_hook, code, key, flags);
}

// FUNCTION: FLATOUT 0x004fb310
// name: inferred - first pressed key that an action can be bound to
int KeyboardController::FindPressedKey()
{
	int i;
	for (i = 'A'; i <= 'Z'; i++)
	{
		if (IsKeyPressed(i))
			return i;
	}
	for (i = '0'; i <= '9'; i++)
	{
		if (IsKeyPressed(i))
			return i;
	}
	for (i = 0; i < sizeof(g_bindableKeys) / sizeof(g_bindableKeys[0]); i++)
	{
		if (IsKeyPressed(g_bindableKeys[i]))
			return g_bindableKeys[i];
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004fb380
// name: inferred - called by the script function RemapBegin
void KeyboardController::RemapBegin(int action)
{
	m_remapAction = action;
}

// FUNCTION: FLATOUT 0x004fb390
// name: inferred - called by the script function RemapEnd
void KeyboardController::RemapEnd()
{
	m_remapAction = -1;
}

// FUNCTION: FLATOUT 0x004fb3a0
// name: inferred - called by the script function Remap 0x4647f0
int KeyboardController::Remap()
{
	if (m_remapAction == -1)
		return CONTROLLER_REMAP_ERROR;
	int key = FindPressedKey();
	if (key)
	{
		m_actionMap[m_remapAction].m_code = key;
		m_actionMap[m_remapAction].m_type = BINDING_KEY;
		m_actionMap[m_remapAction].m_restPosition = 0;
		m_actionMap[m_remapAction].m_position = 0;
		RemoveOtherBindings(m_remapAction);
		m_remapAction = -1;
		return CONTROLLER_REMAP_DONE;
	}
	return CONTROLLER_REMAP_PENDING;
}

// FUNCTION: FLATOUT 0x004fb420
// name: inferred - slot number or member offset
void Controller::SetUnk13C(int value)
{
	m_unk13C = value;
}

// FUNCTION: FLATOUT 0x004fb430
// name: inferred - slot number or member offset
int Controller::GetUnk13C()
{
	return m_unk13C;
}

// FUNCTION: FLATOUT 0x004fb440
// name: inferred - called by the script function SetDeadZone
void Controller::SetDeadZone(int deadZone)
{
	m_deadZone = deadZone;
}

// FUNCTION: FLATOUT 0x004fb450
// name: inferred - called by the script function GetDeadZone
int Controller::GetDeadZone()
{
	return m_deadZone;
}

// FUNCTION: FLATOUT 0x004fb460
// name: inferred - called by the script function SetSensitivity
void Controller::SetSensitivity(int sensitivity)
{
	m_sensitivity = sensitivity;
}

// FUNCTION: FLATOUT 0x004fb470
// name: inferred - called by the script function GetSensitivity
int Controller::GetSensitivity()
{
	return m_sensitivity;
}

// FUNCTION: FLATOUT 0x004fb480
// name: inferred - slot number or member offset
int Controller::GetUnk798()
{
	return m_unk798;
}

// FUNCTION: FLATOUT 0x004fb490
// name: inferred - the flag set by Init and cleared by Release
int Controller::IsActive()
{
	return m_active;
}

// FUNCTION: FLATOUT 0x004fb4a0
// name: inferred - slot number or member offset
int Controller::Unk10(int a, int b)
{
	return 0;
}

// FUNCTION: FLATOUT 0x004fb5b0
// name: inferred - see KeyboardController
unsigned char Controller::IsActionPressed(int action)
{
	return 0;
}

// FUNCTION: FLATOUT 0x004fb5c0
// name: inferred - slot number, the linker folded slots 0x44 to 0x58
float Controller::Unk44()
{
	return 0.0f;
}

// FUNCTION: FLATOUT 0x004fb5d0
// name: inferred - base constructor, stores the vtable 0x667390, called by both derived constructors
Controller::Controller()
{
	m_unk11C = 0;
	m_unk120 = 0;
	m_initialized = 0;
	m_active = false;
	m_hasForces = 0;
	m_type = CONTROLLER_TYPE_NONE;
	m_unk128 = 0;
	m_unk798 = 0;
	m_remapAction = -1;
	m_layout = 0;
	memcpy(m_menuButtons, g_menuButtonMaps[0], sizeof(m_menuButtons));
}
