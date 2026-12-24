// Input devices: the common base of keyboard and joystick, and their owner.
// File name: string - "KeyboardController::Unable to hook keyboard" 0x66754c names one of the two derived classes.
#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <windows.h>
#include <deque>
#include "KeyInput.h"

class ForceFeedback;

// functions of the runtime library's exception that the exe keeps as separate copies, thrown in 0x4fae10
// INSTANCE: FLATOUT 0x00420b90 ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ABV12@II@Z
// INSTANCE: FLATOUT 0x00420f00 ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z
// INSTANCE: FLATOUT 0x00420b30 ?_Tidy@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@IAEX_NI@Z
// INSTANCE: FLATOUT 0x00420e90 ??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
// INSTANCE: FLATOUT 0x00420ed0 ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBD@Z
// INSTANCE: FLATOUT 0x00420ff0 ??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// INSTANCE: FLATOUT 0x00420c80 ?erase@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@II@Z
// INSTANCE: FLATOUT 0x00420d00 ?_Copy@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@IAEXII@Z
// INSTANCE: FLATOUT 0x0062ecb0 __ehhandler$?_Copy@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@IAEXII@Z
// INSTANCE: FLATOUT 0x004faf30 ??0runtime_error@std@@QAE@ABV01@@Z
// INSTANCE: FLATOUT 0x004fb4b0 ??_Gruntime_error@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004fb500 ?what@runtime_error@std@@UBEPBDXZ
// INSTANCE: FLATOUT 0x004fb510 ??1runtime_error@std@@UAE@XZ
// INSTANCE: FLATOUT 0x004fb550 ??0runtime_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z

enum
{
	ACTION_MAP_FILE_SIZE = 0x150,	// name: inferred - version, three settings and the bindings, 0x4f2bf0
	MAX_ACTIONS = 20,			// name: inferred - entries of the action map cleared in 0x4f2e20
	MAX_MENU_BUTTONS = 12,		// name: inferred - bytes copied in 0x4f2eb0
	NUM_KEYS = 256,				// name: inferred - size of the key arrays cleared in 0x4fae10
	MAX_LAYOUTS = 1,			// name: inferred - only layout 0 passes the test in 0x4f2eb0
	MAX_INPUT_DEVICES = 3		// name: inferred - keyboard and two joysticks, 0x4f1360
};

// name: inferred - what an action is bound to, tested in 0x4f2af0
enum BindingType
{
	BINDING_KEY = 0,
	BINDING_AXIS = 1,
	BINDING_BUTTON = 2
};

// name: string - "CONTROLLER_TYPE_KEYBOARD" and the others are set in the Lua table Input in 0x461740; the enum name is ours
enum ControllerType
{
	CONTROLLER_TYPE_NONE = 0,
	CONTROLLER_TYPE_GAMEPAD = 1,
	CONTROLLER_TYPE_KEYBOARD = 2,
	CONTROLLER_TYPE_WHEEL = 3,
	CONTROLLER_TYPE_JOYSTICK = 4
};

// name: string - "CONTROLLER_BUTTON_A" and the others are set in the same table; they are the indices of the action map
enum ControllerButton
{
	CONTROLLER_BUTTON_A = 0,
	CONTROLLER_BUTTON_B = 1,
	CONTROLLER_BUTTON_X = 2,
	CONTROLLER_BUTTON_Y = 3,
	CONTROLLER_BUTTON_EXTRA1 = 4,
	CONTROLLER_BUTTON_EXTRA2 = 5,
	CONTROLLER_BUTTON_EXTRA3 = 6,
	CONTROLLER_BUTTON_EXTRA4 = 7,
	CONTROLLER_BUTTON_START = 8,
	CONTROLLER_BUTTON_SELECT = 9,
	CONTROLLER_BUTTON_UP = 10,
	CONTROLLER_BUTTON_DOWN = 11,
	CONTROLLER_BUTTON_LEFT = 12,
	CONTROLLER_BUTTON_RIGHT = 13,
	CONTROLLER_BUTTON_LEFT_TRIGGER = 18,
	CONTROLLER_BUTTON_RIGHT_TRIGGER = 19
};

// name: string - "CONTROLLER_REMAP_DONE" and the others are set in the same table
enum RemapResult
{
	CONTROLLER_REMAP_ERROR = -1,
	CONTROLLER_REMAP_PENDING = 0,
	CONTROLLER_REMAP_DONE = 1
};

// name: inferred - entry of the action map that LoadActionMap and SaveActionMap transfer
struct ActionBinding
{
	int m_action;				// +0x00
	int m_code;					// +0x04, key, axis or button number
	int m_type;					// +0x08
	short m_restPosition;		// +0x0C
	short m_position;			// +0x0E
};

// name: inferred - text for a virtual key code
struct KeyName
{
	int m_key;					// +0x00
	const char *m_name;			// +0x04
};

extern const unsigned char g_defaultMenuButtons[MAX_MENU_BUTTONS];	// 0x0065d360
extern const unsigned char *g_menuButtonMaps[MAX_LAYOUTS];		// 0x006943ec
extern ActionBinding g_defaultActionMap[MAX_ACTIONS + 1];	// 0x006943f8
extern KeyName g_keyNames[31];							// 0x00694548
extern const char *g_axisNames[8];						// 0x00694640
extern int g_bindableKeys[28];							// 0x00694690

// INSTANCE: FLATOUT 0x004fb590 ??_GController@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00667390
// name: community - nya-common-fo1 "Controller"; the exe has the name of the derived KeyboardController
// Names of virtual functions come from the script functions that call them, or from what the derived classes do.
class Controller
{
public:
	Controller();
	virtual ~Controller() {}
	virtual void ClearInput() {}
	virtual void Unk08() {}
	virtual void ClearPressed() {}
	virtual int Unk10(int a, int b);
	virtual int Poll() { return 1; }
	virtual int IsActive();
	// INSTANCE: FLATOUT 0x00484cb0 ?Unk1C@Controller@@UAEHXZ
	virtual int Unk1C() { return 1; }
	virtual int GetUnk798();
	virtual unsigned char IsMenuActionPressed(int action);
	virtual unsigned char IsActionPressed(int action);
	virtual int IsActionDown(int action) { return 0; }
	// INSTANCE: FLATOUT 0x00484cb0 ?Unk30@Controller@@UAEHXZ
	virtual int Unk30() { return 1; }
	virtual void SetLayout(int layout);
	virtual int IsMenuButtonPressed(int button) = 0;
	virtual int IsMenuButtonDown(int button) = 0;
	virtual int GetAxis(int axis, float *value);
	virtual float Unk44();
	virtual float Unk48() { return 0.0f; }
	virtual float Unk4C() { return 0.0f; }
	// INSTANCE: FLATOUT 0x004fb5c0 ?Unk50@Controller@@UAEMXZ
	virtual float Unk50() { return 0.0f; }
	// INSTANCE: FLATOUT 0x004fb5c0 ?Unk54@Controller@@UAEMXZ
	virtual float Unk54() { return 0.0f; }
	// INSTANCE: FLATOUT 0x004fb5c0 ?Unk58@Controller@@UAEMXZ
	virtual float Unk58() { return 0.0f; }
	virtual void ResetActionMap();
	virtual void RemapBegin(int action) {}
	virtual int Remap() { return CONTROLLER_REMAP_DONE; }
	// INSTANCE: FLATOUT 0x0044b5a0 ?RemapEnd@Controller@@UAEXXZ
	virtual void RemapEnd() {}
	virtual int GetSensitivity();
	virtual void SetSensitivity(int sensitivity);
	virtual int GetDeadZone();
	virtual void SetDeadZone(int deadZone);
	virtual int GetUnk13C();
	virtual void SetUnk13C(int value);
	// INSTANCE: FLATOUT 0x005df660 ?Unk84@Controller@@UAEXH@Z
	virtual void Unk84(int a) {}
	virtual void SetGain(DWORD percent) {}
	virtual void SetAutoCenter(int enable) {}
	// INSTANCE: FLATOUT 0x00484c50 ?PlaySpring@Controller@@UAEXHHH@Z
	virtual void PlaySpring(int offset, int saturation, int coefficient) {}
	// INSTANCE: FLATOUT 0x00448f60 ?PlayConstantAt@Controller@@UAEXHH@Z
	virtual void PlayConstantAt(int magnitude, int angle) {}
	virtual void PlayConstant(int magnitude) {}
	virtual void PlayDamper(int coefficient) {}
	virtual void PauseForces() {}
	virtual void PlaySquare0(int magnitude) {}
	virtual void PlaySurface(int force, int magnitude, int period) {}
	virtual void StopSpring() {}
	virtual void StopConstant() {}
	virtual void StopDamper() {}
	virtual void ResumeForces() {}
	virtual void StopSurfaces() {}
	virtual void StopSurface0() {}
	virtual int IsPaused() { return 0; }
	virtual int UnkC8() { return 0; }
	// INSTANCE: FLATOUT 0x0044b5a0 ?SetVibration@Controller@@UAEXXZ
	virtual void SetVibration() {}
	virtual int Init(int index) = 0;
	virtual void Release() = 0;
	virtual ActionBinding *GetActionMap();

	bool HasForces() const { return m_hasForces != 0; }
	int LoadActionMap();	// 0x004f2bf0
	int SaveActionMap();	// 0x004f2d20
	void UpdateBindingName(int action);
	void RemoveOtherBindings(int action);

	unsigned int m_type;						// +0x004
	GUID m_guid;								// +0x008
	char m_name[MAX_PATH];						// +0x018
	int m_unk11C;								// +0x11C
	int m_unk120;								// +0x120
	int m_hasForces;							// +0x124
	int m_unk128;								// +0x128
	int m_initialized;							// +0x12C
	bool m_active;								// +0x130
	int m_sensitivity;							// +0x134
	int m_deadZone;								// +0x138
	int m_unk13C;								// +0x13C
	int m_index;								// +0x140
	char m_bindingNames[MAX_ACTIONS][64];		// +0x144
	ActionBinding m_actionMap[MAX_ACTIONS];		// +0x644
	int m_remapAction;							// +0x784, -1 when no action is being bound
	int m_layout;								// +0x788
	unsigned char m_menuButtons[MAX_MENU_BUTTONS];	// +0x78C, action of each menu button, 0xFF for none
	int m_unk798;								// +0x798
};

// FUNCTION: FLATOUT 0x004fb5d0
// name: inferred - base constructor, stores the vtable 0x667390, called by both derived constructors. Both keep this in esi over the call
inline Controller::Controller()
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

// VTABLE: FLATOUT 0x00667470
// INSTANCE: FLATOUT 0x004fadb0 ??_GKeyboardController@@UAEPAXI@Z
// name: string - "KeyboardController::Unable to hook keyboard" 0x66754c
class KeyboardController : public Controller
{
public:
	KeyboardController();
	virtual ~KeyboardController() { Release(); }
	virtual void ClearInput();
	virtual void ClearPressed();
	virtual unsigned char IsMenuActionPressed(int action);
	virtual unsigned char IsActionPressed(int action);
	virtual int IsActionDown(int action);
	virtual int IsMenuButtonPressed(int button);
	virtual int IsMenuButtonDown(int button);
	virtual float Unk54();	// 0x004fb130
	virtual float Unk58();	// 0x004fb150
	virtual void RemapBegin(int action);
	virtual int Remap();
	virtual void RemapEnd();
	virtual int Init(int index);
	virtual void Release();

	static int IsKeyPressed(int key) { return key ? s_pressed[key] : 0; }
	static int FindPressedKey();

	// name: inferred - state of the mouse buttons, joined with two actions in 0x4fb050
	static unsigned char s_mouseLeftDown;	// 0x006bef4c
	static unsigned char s_mouseLeftPressed;	// 0x006bef4d
	static unsigned char s_mouseRightDown;	// 0x006bef4e
	static unsigned char s_mouseRightPressed;	// 0x006bef4f
	static unsigned char s_pressed[NUM_KEYS];	// 0x006bef50
	static unsigned char s_keys[NUM_KEYS];		// 0x006bf050
	static HHOOK s_hook;						// 0x006c00b0
	static int s_unk6C00B4;						// 0x006c00b4
	static int s_unk6BEE2C;						// 0x006bee2c, only read, no function that writes it is known
	static int s_unk6BEE30;						// 0x006bee30
	static HKL s_layout;						// 0x006bee34
	static unsigned char s_unk6BEE38[NUM_KEYS];	// 0x006bee38
	static int s_unk6BEF48;						// 0x006bef48
	static int s_unk6C00AC;						// 0x006c00ac, repeated key messages count as presses when it is set
	static int s_numKeysDown;					// 0x006c00b8
};

LRESULT CALLBACK KeyboardHook(int code, WPARAM key, LPARAM flags);	// 0x004fb170

// VTABLE: FLATOUT 0x00667010
// INSTANCE: FLATOUT 0x004f1330 ??_GControllerManager@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004f1780 ?push_back@?$deque@UKeyInput@@V?$allocator@UKeyInput@@@std@@@std@@QAEXABUKeyInput@@@Z
// INSTANCE: FLATOUT 0x004f17f0 ?_Tidy@?$deque@UKeyInput@@V?$allocator@UKeyInput@@@std@@@std@@IAEXXZ
// INSTANCE: FLATOUT 0x004f1860 ?_Growmap@?$deque@UKeyInput@@V?$allocator@UKeyInput@@@std@@@std@@IAEXI@Z
// INSTANCE: FLATOUT 0x004f1990 ?_Xlen@?$deque@UKeyInput@@V?$allocator@UKeyInput@@@std@@@std@@IBEXXZ
// name: inferred - owns the input devices, filled in 0x4f1360
class ControllerManager
{
public:
	// name: inferred - constructor, expanded in 0x4a75b0
	ControllerManager()
	{
		m_numControllers = 0;
		m_initialized = 0;
		m_unk8 = 0;
		m_collectKeys = 0;
		m_unk14 = 0;
		m_forceFeedback = NULL;
	}
	virtual ~ControllerManager() {}

	int Init();
	void Release();
	void Poll();
	void ClearPressed();
	void ClearInput();
	// name: inferred - expanded in 0x452470 with 1 and with 0, in 0x461740 with 0
	void SetUnk14(int value)
	{
		if (m_unk14 != value)
		{
			m_unk14 = value;
			for (unsigned int i = 0; i < m_numControllers; i++)
				m_controllers[i]->Unk08();
		}
	}
	// name: inferred - expanded in 0x462010
	void StopTextInput()
	{
		if (m_collectKeys)
			m_collectKeys = 0;
	}
	bool IsConnected(int controller) const { return m_controllers[controller]->IsActive() != 0; }
	int IsMenuActionPressed(int action);
	int IsActionPressed(int action);
	void AddKey(KeyInput key);

	unsigned int m_numControllers;				// +0x04
	int m_unk8;									// +0x08
	int m_initialized;							// +0x0C
	int m_lastController;						// +0x10
	int m_unk14;								// +0x14
	Controller *m_controllers[MAX_INPUT_DEVICES];	// +0x18
	ForceFeedback *m_forceFeedback;				// +0x24
	int m_collectKeys;							// +0x28, text input: keys go to the queue and actions are off
	std::deque<KeyInput> m_keys;				// +0x2C
};

// name: inferred - "am" files that differ in it are not read, 0x4f2bf0
extern int g_actionMapVersion;	// 0x006943f0

extern ControllerManager *g_controllerManager;	// 0x006c5244

// name: inferred - the chosen input device and its options. 0x4f1360 finds the device by comparing GUIDs, the members from m_guidText on
// are named after the entries of the category "Control" in the table 0x68b7e8.
struct SelectedController
{
	GUID m_guid;				// +0x00
	char m_guidText[33];		// +0x10, "ControllerGuid"
	int m_index;				// +0x34, "Controller"
	int m_forceFeedback;		// +0x38
	int m_forceMagnitude;		// +0x3C, percent
	int m_sensitivity;			// +0x40, percent
	int m_deadzone;				// +0x44, percent
	int m_saturation;			// +0x48, percent
	int m_layout;				// +0x4C
	float m_digitalCenteringSpeed;	// +0x50
	float m_digitalSteeringMaxSpeed;	// +0x54
	float m_digitalSteeringMinSpeed;	// +0x58
};

extern SelectedController g_selectedController;	// 0x006bedc8
extern HWND g_window;							// 0x006bffc4

#endif
