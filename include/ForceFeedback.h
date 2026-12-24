// DirectInput joysticks and their force feedback effects.
// File name: inferred (functions 0x4fb640..0x5010d0 share these classes).
#ifndef FORCEFEEDBACK_H
#define FORCEFEEDBACK_H

#define DIRECTINPUT_VERSION 0x0800
#include <windows.h>
#include "FloatToInt.h"
#include "Controller.h"
#include <dinput.h>

// name: sdk - dinput.h declares these, the addresses are where the exe holds the same 16 bytes
extern "C" const GUID GUID_Damper;	// 0x0065726c
extern "C" const GUID GUID_Spring;	// 0x0065727c
extern "C" const GUID GUID_SawtoothDown;	// 0x0065728c
extern "C" const GUID GUID_SawtoothUp;	// 0x0065729c
extern "C" const GUID GUID_Triangle;	// 0x006572ac
extern "C" const GUID GUID_Sine;	// 0x006572bc
extern "C" const GUID GUID_Square;	// 0x006572cc
extern "C" const GUID GUID_ConstantForce;	// 0x006572dc
extern "C" const GUID GUID_Button;	// 0x006572fc
extern "C" const GUID GUID_Slider;	// 0x0065730c
extern "C" const GUID GUID_RzAxis;	// 0x0065731c
extern "C" const GUID GUID_RyAxis;	// 0x0065732c
extern "C" const GUID GUID_RxAxis;	// 0x0065733c
extern "C" const GUID GUID_ZAxis;	// 0x0065734c
extern "C" const GUID GUID_YAxis;	// 0x0065735c
extern "C" const GUID GUID_XAxis;	// 0x0065736c
extern "C" const GUID IID_IDirectInput8A;	// 0x0065737c
extern "C" const DIDATAFORMAT c_dfDIJoystick2;	// 0x00657254

// name: inferred - array sizes come from the loops in 0x500620 and 0x4ffed0
enum
{
	MAX_JOYSTICKS = 2,
	MAX_EFFECTS = 8
};

// name: inferred - which slot of ForceEffects a force uses, from the effect GUID passed when it is created
enum
{
	CONDITION_SPRING = 0,	// GUID_Spring in 0x4fbc50
	CONDITION_DAMPER = 1,	// GUID_Damper in 0x4fc0e0
	CONDITION_UNK2 = 2,		// GUID_Damper in 0x4fc8b0, replaces the other two while it plays

	SURFACE_UNK0 = 0,		// GUID_Square in 0x4fc2d0
	SURFACE_SINE = 1,		// GUID_Sine in 0x4fc4f0
	SURFACE_SQUARE = 2,		// GUID_Square in 0x4fc6d0
	SURFACE_PERIODIC = 3	// one of five periodic GUIDs in 0x4fcba0
};

// name: inferred - a group of IDirectInputEffect pointers per joystick, created with CreateEffect in 0x5007f0
class ForceEffects
{
public:
	ForceEffects() { Reset(); }	// expanded for five members in 0x4fb640
	~ForceEffects();
	void Reset();
	HRESULT Start(LPDIRECTINPUTDEVICE8 &device, int joystick, int effect);
	HRESULT Stop(LPDIRECTINPUTDEVICE8 &device, int joystick, int effect);
	HRESULT Unload(LPDIRECTINPUTDEVICE8 &device, int joystick, int effect);
	bool IsPlaying(int joystick, int effect);
	HRESULT CreateCondition(LPDIRECTINPUTDEVICE8 &device, int joystick, int effect, DWORD flags, DWORD duration, DWORD samplePeriod, DWORD gain,
		DWORD triggerButton, DWORD triggerRepeat, DWORD numAxes, DWORD axis0, DWORD axis1, LONG direction0, LONG direction1,
		LONG offset, LONG positiveCoefficient, LONG negativeCoefficient, DWORD positiveSaturation, DWORD negativeSaturation,
		LONG deadBand, DWORD startDelay, REFGUID guid);
	HRESULT SetCondition(int joystick, int effect, DWORD flags, DWORD duration, DWORD samplePeriod, DWORD gain,
		DWORD triggerButton, DWORD triggerRepeat, DWORD numAxes, DWORD axis0, DWORD axis1, LONG direction0, LONG direction1,
		LONG offset, LONG positiveCoefficient, LONG negativeCoefficient, DWORD positiveSaturation, DWORD negativeSaturation,
		LONG deadBand, DWORD startDelay);
	HRESULT CreateConstant(LPDIRECTINPUTDEVICE8 &device, int joystick, int effect, DWORD flags, DWORD duration, DWORD samplePeriod, DWORD gain,
		DWORD triggerButton, DWORD triggerRepeat, DWORD numAxes, DWORD axis0, DWORD axis1, LONG direction0, LONG direction1,
		LONG magnitude, DWORD startDelay, DWORD attackLevel, DWORD attackTime, DWORD fadeLevel, DWORD fadeTime, REFGUID guid);
	HRESULT SetConstant(int joystick, int effect, DWORD flags, DWORD duration, DWORD samplePeriod, DWORD gain,
		DWORD triggerButton, DWORD triggerRepeat, DWORD numAxes, DWORD axis0, DWORD axis1, LONG direction0, LONG direction1,
		LONG magnitude, DWORD startDelay, DWORD attackLevel, DWORD attackTime, DWORD fadeLevel, DWORD fadeTime);
	HRESULT CreatePeriodic(LPDIRECTINPUTDEVICE8 &device, int joystick, int effect, DWORD flags, DWORD duration, DWORD samplePeriod, DWORD gain,
		DWORD triggerButton, DWORD triggerRepeat, DWORD numAxes, DWORD axis0, DWORD axis1, LONG direction0, LONG direction1,
		DWORD magnitude, LONG offset, DWORD phase, DWORD period,
		DWORD startDelay, DWORD attackLevel, DWORD attackTime, DWORD fadeLevel, DWORD fadeTime, REFGUID guid);
	HRESULT SetPeriodic(int joystick, int effect, DWORD flags, DWORD duration, DWORD samplePeriod, DWORD gain,
		DWORD triggerButton, DWORD triggerRepeat, DWORD numAxes, DWORD axis0, DWORD axis1, LONG direction0, LONG direction1,
		DWORD magnitude, LONG offset, DWORD phase, DWORD period,
		DWORD startDelay, DWORD attackLevel, DWORD attackTime, DWORD fadeLevel, DWORD fadeTime);
	void SetGain(LPDIRECTINPUTDEVICE8 &device, DWORD percent);
	void Release()	// no standalone copy in the exe, expanded four times in 0x4fd300
	{
		for (int i = 0; i < MAX_JOYSTICKS; i++)
		{
			for (int j = 0; j < MAX_EFFECTS; j++)
			{
				if (m_effects[i][j])
				{
					m_effects[i][j]->Release();
					m_effects[i][j] = NULL;
				}
			}
		}
	}

	bool m_started[MAX_JOYSTICKS][MAX_EFFECTS];						// +0x00
	LPDIRECTINPUTEFFECT m_effects[MAX_JOYSTICKS][MAX_EFFECTS];		// +0x10
};

// FUNCTION: FLATOUT 0x00500650
// name: inferred - acquires the joystick and calls IDirectInputEffect::Start, expanded in 0x4fbee0 and 0x4fc4f0, called in 0x4fcba0
inline HRESULT ForceEffects::Start(LPDIRECTINPUTDEVICE8 &device, int joystick, int effect)
{
	HRESULT hr = DI_OK;
	LPDIRECTINPUTEFFECT p = m_effects[joystick][effect];
	if (p)
	{
		hr = device->Acquire();
		if (SUCCEEDED(hr))
		{
			hr = p->Start(1, 0);
			if (SUCCEEDED(hr))
				m_started[joystick][effect] = true;
		}
	}
	return hr;
}

// FUNCTION: FLATOUT 0x005006d0
// name: inferred - acquires the joystick and calls IDirectInputEffect::Unload, expanded in 0x5007f0 and 0x500b20, called in 0x4fcba0
inline HRESULT ForceEffects::Unload(LPDIRECTINPUTDEVICE8 &device, int joystick, int effect)
{
	HRESULT hr = DI_OK;
	LPDIRECTINPUTEFFECT p = m_effects[joystick][effect];
	if (p)
	{
		device->Acquire();
		hr = p->Unload();
		if (SUCCEEDED(hr))
		{
			m_started[joystick][effect] = false;
			m_effects[joystick][effect] = NULL;
		}
	}
	return hr;
}

// FUNCTION: FLATOUT 0x00500750
// name: inferred - sets DIPROP_FFGAIN from a percentage, expanded in 0x4fd300, called in 0x4fdf70
inline void ForceEffects::SetGain(LPDIRECTINPUTDEVICE8 &device, DWORD percent)
{
	DIPROPDWORD prop;
	if (percent > 100)
		percent = 100;
	prop.diph.dwSize = sizeof(DIPROPDWORD);
	prop.diph.dwHeaderSize = sizeof(DIPROPHEADER);
	prop.diph.dwObj = 0;
	prop.diph.dwHow = DIPH_DEVICE;
	prop.dwData = percent * DI_FFNOMINALMAX / 100;
	if (device)
		device->SetProperty(DIPROP_FFGAIN, &prop.diph);
}

// name: inferred - created with DirectInput8Create in 0x4fb640
extern LPDIRECTINPUT8 g_directInput;	// 0x006c00bc
// name: inferred - window passed to SetCooperativeLevel in 0x5001f0
extern HWND g_inputWindow;	// 0x006c00c0

// name: inferred - cleared in 0x4ffed0, a joystick with a set flag plays no forces
extern bool g_unk6BF350[MAX_JOYSTICKS];	// 0x006bf350
// name: inferred - filled while the devices are enumerated, copied to Joysticks in 0x4fffa0
extern bool g_unk6BF354[MAX_JOYSTICKS];	// 0x006bf354
extern bool g_unk6BF358[MAX_JOYSTICKS];	// 0x006bf358
extern bool g_unk6BF35C[MAX_JOYSTICKS];	// 0x006bf35c
extern int g_numForceAxes[MAX_JOYSTICKS];	// 0x006bf360
extern LPDIRECTINPUTDEVICE8 g_foundDevices[MAX_JOYSTICKS];	// 0x006bf368

// name: inferred - owns the DirectInput devices, constructor 0x4ffed0
class Joysticks
{
public:
	Joysticks()
	{
		Reset();
		DirectInput8Create(GetModuleHandle(NULL), DIRECTINPUT_VERSION, IID_IDirectInput8, (void **)&g_directInput, NULL);
		OpenDevices();
	}
	~Joysticks() { Close(); }	// expanded in 0x4f1570 behind the five ForceEffects destructors
	void Reset();
	// name: inferred - expanded in 0x4fd920
	unsigned char IsButtonDown(int joystick, int button)
	{
		const DIJOYSTATE2 &state = m_state[joystick];
		return state.rgbButtons[button] & 0x80;
	}
	// name: inferred - down now and not at the previous reading, expanded in 0x4fd9f0
	bool IsButtonPressed(int joystick, int button)
	{
		const DIJOYSTATE2 &state = m_state[joystick];
		const DIJOYSTATE2 &previous = m_unk2460[joystick];
		return !(previous.rgbButtons[button] & 0x80) && (state.rgbButtons[button] & 0x80);
	}
	HRESULT OpenDevices();
	BOOL AddDevice(const DIDEVICEINSTANCE *instance);
	HRESULT Read(int joystick);
	void SetSensitivity(int joystick, int percent);
	void Close();
	void SetAutoCenter(int joystick, int enable);
	void SetDeadZone(int joystick, int deadZone);

	DIJOYSTATE2 m_state[MAX_JOYSTICKS];				// +0x0000
	int m_unk220[MAX_JOYSTICKS][1024];				// +0x0220
	char m_names[MAX_JOYSTICKS][MAX_PATH];			// +0x2220
	GUID m_productGuids[MAX_JOYSTICKS];				// +0x2428
	bool m_unk2448[MAX_JOYSTICKS];					// +0x2448
	bool m_unk244A[MAX_JOYSTICKS];					// +0x244A
	bool m_unk244C[MAX_JOYSTICKS];					// +0x244C
	LPDIRECTINPUTDEVICE8 m_devices[MAX_JOYSTICKS];	// +0x2450
	int m_numForceAxes[MAX_JOYSTICKS];				// +0x2458
	DIJOYSTATE2 m_unk2460[MAX_JOYSTICKS];			// +0x2460
	bool m_unk2680[MAX_JOYSTICKS];					// +0x2680
	bool m_autoCenter[MAX_JOYSTICKS];				// +0x2682
};

HRESULT InitDevices(HWND window);	// 0x005001f0
BOOL CALLBACK EnumRangeCallback(LPCDIDEVICEOBJECTINSTANCE instance, LPVOID context);	// 0x005002d0

// name: inferred - argument of ForceFeedback::StopForce and index of m_wasPlaying, from the switch in 0x4fb8a0
enum
{
	FORCE_SPRING = 0,
	FORCE_CONSTANT = 1,
	FORCE_DAMPER = 2,
	FORCE_UNK3 = 3,
	FORCE_UNK4 = 4,
	FORCE_SINE = 5,
	FORCE_SQUARE = 6,
	FORCE_CONDITION2 = 7,
	FORCE_PERIODIC = 8,
	FORCE_PAUSED = 9
};

// name: inferred - joysticks plus the forces played on them, 0x5098 bytes, constructor 0x4fb640
class ForceFeedback
{
public:
	ForceFeedback(HWND window);
	~ForceFeedback() { Close(); }	// no standalone copy, expanded in 0x4f1360 and 0x4f1570 with the five ForceEffects destructors
	void Close();	// 0x004fd300
	void ResetForces();
	void EnumObjects(HWND window);
	void Read();
	void BuildSineTable();
	void SetSensitivity(int joystick, int percent)	// no standalone copy in the exe, expanded in 0x4fd700
	{
		m_joysticks.SetSensitivity(joystick, percent);
		memcpy(m_unk220, m_joysticks.m_unk220, sizeof(m_unk220));
	}

	void PlaySpring(int joystick, int offset, int saturation, int coefficient);
	void PlayConstant(int joystick, int magnitude);
	void PlayConstantAt(int joystick, int magnitude, int angle);
	void PlayDamper(int joystick, int coefficient);
	void PlaySquare0(int joystick, int magnitude);
	void PlaySine(int joystick, int magnitude);
	void PlaySquare(int joystick, int magnitude);
	void PlayCondition2(int joystick, int coefficient);
	bool IsSameSpring(int joystick, int offset, int saturation, int coefficient);
	bool IsSamePeriodic(int joystick, int type, int magnitude, int period);
	void PlayPeriodic(int joystick, int type, int magnitude, int period);
	void StopForce(int joystick, int force);
	bool HasForces(int joystick) { return m_joysticks.m_numForceAxes[joystick] != 0; }
	// name: inferred - the test of StopForce for the same nine forces, expanded in 0x4fd000 and 0x4fe100
	bool IsForcePlaying(int joystick, int force)
	{
		switch (force)
		{
		case FORCE_SPRING:
			return m_conditions.IsPlaying(joystick, CONDITION_SPRING);
		case FORCE_CONSTANT:
			return m_constants.IsPlaying(joystick, 0);
		case FORCE_DAMPER:
			return m_conditions.IsPlaying(joystick, CONDITION_DAMPER);
		case FORCE_UNK3:
			return m_constants.IsPlaying(joystick, 1);
		case FORCE_UNK4:
			return m_surfaces.IsPlaying(joystick, SURFACE_UNK0);
		case FORCE_SINE:
			return m_surfaces.IsPlaying(joystick, SURFACE_SINE);
		case FORCE_SQUARE:
			return m_surfaces.IsPlaying(joystick, SURFACE_SQUARE);
		case FORCE_CONDITION2:
			return m_conditions.IsPlaying(joystick, CONDITION_UNK2);
		case FORCE_PERIODIC:
			return m_surfaces.IsPlaying(joystick, SURFACE_PERIODIC);
		}
		return false;
	}
	void StopSpring(int joystick)	// no standalone copy in the exe, expanded in 0x4fc8b0 and 0x4fe310
	{
		if (HasForces(joystick))
			StopForce(joystick, FORCE_SPRING);
	}
	void StopDamper(int joystick)	// no standalone copy in the exe, expanded in 0x4fc8b0 and 0x4fe380
	{
		if (HasForces(joystick))
			StopForce(joystick, FORCE_DAMPER);
	}
	void StopConstant(int joystick);
	void StopSine(int joystick);
	void StopSquare(int joystick);
	void StopCondition2(int joystick);
	void StopPeriodic(int joystick);
	void Pause(int joystick);
	void Resume(int joystick);

	DIJOYSTATE2 m_state[MAX_JOYSTICKS];			// +0x0000
	int m_unk220[MAX_JOYSTICKS][1024];			// +0x0220
	bool m_paused[MAX_JOYSTICKS];				// +0x2220
	Joysticks m_joysticks;						// +0x2224
	ForceEffects m_unk48A8;						// +0x48A8
	ForceEffects m_conditions;					// +0x48F8
	ForceEffects m_constants;					// +0x4948
	ForceEffects m_surfaces;					// +0x4998
	ForceEffects m_unk49E8;						// +0x49E8
	bool m_resumeDamper[MAX_JOYSTICKS];			// +0x4A38
	bool m_resumeSpring[MAX_JOYSTICKS];			// +0x4A3A
	bool m_wasPlaying[MAX_JOYSTICKS][10];		// +0x4A3C
	int m_sineTable[360];						// +0x4A50
	int m_unk4FF0[MAX_JOYSTICKS];				// +0x4FF0
	int m_unk4FF8[MAX_JOYSTICKS];				// +0x4FF8
	int m_unk5000[MAX_JOYSTICKS];				// +0x5000
	int m_unk5008[MAX_JOYSTICKS];				// +0x5008
	int m_unk5010[MAX_JOYSTICKS];				// +0x5010
	int m_unk5018[MAX_JOYSTICKS];				// +0x5018
	int m_spring[MAX_JOYSTICKS][3];				// +0x5020
	int m_constant[MAX_JOYSTICKS][2];			// +0x5038
	int m_damper[MAX_JOYSTICKS];				// +0x5048
	int m_unk5050[4];							// +0x5050
	int m_square0[MAX_JOYSTICKS];				// +0x5060
	int m_sine[MAX_JOYSTICKS];					// +0x5068
	int m_square[MAX_JOYSTICKS];				// +0x5070
	int m_condition2[MAX_JOYSTICKS];			// +0x5078
	int m_periodic[MAX_JOYSTICKS][3];			// +0x5080
};

// name: inferred - counterpart of KeyboardController::IsKeyPressed, expanded in 0x4fd920 and 0x4fed80
inline int IsKeyDown(int key) { return key ? KeyboardController::s_keys[key] & 0x80 : 0; }

// name: inferred - which way an axis is pushed at least half, expanded in 0x4fea30
inline int GetAxisDirection(int position)
{
	int direction = 0;
	if (position >= 5000)
		direction = 1;
	else if (position <= -5000)
		direction = -1;
	return direction;
}

// name: inferred - actions the devices are asked for in 0x4fe4f0, uAppData is the index
enum
{
	NUM_DEVICE_ACTIONS = 12
};
extern DIACTION g_deviceActions[NUM_DEVICE_ACTIONS];	// 0x00694700
// name: inferred - guidActionMap of the same call
extern GUID g_actionMapGuid;	// 0x0068b7b0

// name: inferred - a player's joystick, vtable 0x667578, constructor 0x4fd480
// INSTANCE: FLATOUT 0x00667578 ??_7JoystickController@@6B@
// INSTANCE: FLATOUT 0x004fd550 ??_GJoystickController@@UAEPAXI@Z
class JoystickController : public Controller
{
public:
	JoystickController(ForceFeedback *forceFeedback, int joystick);
	virtual ~JoystickController() { Release(); }
	virtual void ClearInput();
	virtual void Unk08();
	virtual void ClearPressed();
	virtual int Poll();
	virtual unsigned char IsActionPressed(int action);
	virtual int IsActionDown(int action);
	virtual int IsMenuButtonPressed(int button);
	virtual int IsMenuButtonDown(int button);
	virtual int GetAxis(int axis, float *value);
	virtual float Unk44();
	virtual float Unk48();
	virtual float Unk4C();
	virtual void ResetActionMap();
	virtual void RemapBegin(int action);
	virtual int Remap();
	// INSTANCE: FLATOUT 0x004fb390 ?RemapEnd@JoystickController@@UAEXXZ
	virtual void RemapEnd() { m_remapAction = -1; }	// evidence: slot 0x68 of 0x667578 is the same function as in the table of the keyboard
	virtual int Init(int index);					// 0x004fd5a0
	virtual void SetGain(DWORD percent);
	virtual void SetAutoCenter(int enable);
	virtual void PlaySpring(int offset, int saturation, int coefficient);
	virtual void PlayConstantAt(int magnitude, int angle);
	virtual void PlayConstant(int magnitude);
	virtual void PlayDamper(int coefficient);
	virtual void PauseForces();
	virtual void PlaySquare0(int magnitude);
	virtual void PlaySurface(int force, int magnitude, int period);
	virtual void StopSpring();
	virtual void StopDamper();
	virtual void ResumeForces();
	virtual void StopConstant();
	virtual void StopSurfaces();
	virtual void StopSurface0();
	virtual int IsPaused();
	virtual int UnkC8();
	virtual void Release();

	float GetBindingValue(const ActionBinding &binding);
	// name: inferred - expanded in 0x4fd920, 0x4fd9f0, 0x4fdad0 and 0x4fdb50
	bool IsKeyBound(int key)
	{
		for (int i = 0; i < MAX_ACTIONS; i++)
		{
			if (m_actionMap[i].m_type == BINDING_KEY && m_actionMap[i].m_code == key)
				return true;
		}
		return false;
	}

	ForceFeedback *m_forceFeedback;		// +0x79C
	int m_joystick;						// +0x7A0
	DIJOYSTATE2 m_remapState;			// +0x7A4, positions when the binding of an action begins
	int m_unk8B4;						// +0x8B4
	int m_forcesEnabled;				// +0x8B8
	bool m_axisDown[MAX_ACTIONS];		// +0x8BC, axis of an action is more than half way
	bool m_axisPressed[MAX_ACTIONS];	// +0x8D0, the same, only until ClearPressed
	int m_unk8E4;						// +0x8E4
};

#endif
