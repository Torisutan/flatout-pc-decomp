// File name: inferred (functions 0x4ffed0..0x5005b0 in address order).
#include "ForceFeedback.h"

LPDIRECTINPUT8 g_directInput;
HWND g_inputWindow;
bool g_unk6BF350[MAX_JOYSTICKS];
bool g_unk6BF354[MAX_JOYSTICKS];
bool g_unk6BF358[MAX_JOYSTICKS];
bool g_unk6BF35C[MAX_JOYSTICKS];
int g_numForceAxes[MAX_JOYSTICKS];
LPDIRECTINPUTDEVICE8 g_foundDevices[MAX_JOYSTICKS];

static BOOL CALLBACK EnumDevicesCallback(LPCDIDEVICEINSTANCE instance, LPVOID context);	// 0x005001a0
static BOOL CALLBACK EnumForceAxesCallback(LPCDIDEVICEOBJECTINSTANCE instance, LPVOID context);	// 0x005001c0

// FUNCTION: FLATOUT 0x004ffed0
// name: inferred - clears all device data before DirectInput8Create in 0x4fb640
void Joysticks::Reset()
{
	g_numForceAxes[0] = 0;
	g_numForceAxes[1] = 0;
	g_foundDevices[0] = NULL;
	g_foundDevices[1] = NULL;
	ZeroMemory(g_unk6BF350, sizeof(g_unk6BF350));
	ZeroMemory(g_unk6BF354, sizeof(g_unk6BF354));
	ZeroMemory(g_unk6BF358, sizeof(g_unk6BF358));
	ZeroMemory(g_unk6BF35C, sizeof(g_unk6BF35C));
	for (int i = 0; i < MAX_JOYSTICKS; i++)
	{
		m_devices[i] = NULL;
		m_unk2680[i] = false;
		m_autoCenter[i] = false;
		m_numForceAxes[i] = 0;
		m_unk2448[i] = false;
		m_unk244A[i] = false;
		m_unk244C[i] = false;
	}
	ZeroMemory(m_state, sizeof(m_state));
	ZeroMemory(m_unk2460, sizeof(m_unk2460));
	ZeroMemory(m_unk220, sizeof(m_unk220));
	ZeroMemory(m_names, sizeof(m_names));
	ZeroMemory(m_productGuids, sizeof(m_productGuids));
}

// FUNCTION: FLATOUT 0x004fffa0
// name: inferred - finds the game controllers with EnumDevices and counts their force feedback axes
HRESULT Joysticks::OpenDevices()
{
	HRESULT hr = g_directInput->EnumDevices(DI8DEVCLASS_GAMECTRL, EnumDevicesCallback, this, DIEDFL_ATTACHEDONLY);
	if (FAILED(hr))
		return hr;
	for (int i = 0; i < MAX_JOYSTICKS; i++)
	{
		m_unk2448[i] = g_unk6BF35C[i];
		m_unk244A[i] = g_unk6BF358[i];
		m_unk244C[i] = g_unk6BF354[i];
	}
	if (g_foundDevices[0])
	{
		m_devices[0] = g_foundDevices[0];
		hr = m_devices[0]->EnumObjects(EnumForceAxesCallback, &g_numForceAxes[0], DIDFT_AXIS);
		if (FAILED(hr))
			return hr;
		m_numForceAxes[0] = g_numForceAxes[0];
		DIDEVCAPS caps;
		ZeroMemory(&caps, sizeof(caps));
		caps.dwSize = sizeof(DIDEVCAPS);
		g_foundDevices[0]->GetCapabilities(&caps);
		if (g_foundDevices[1])
		{
			m_devices[1] = g_foundDevices[1];
			hr = m_devices[1]->EnumObjects(EnumForceAxesCallback, &g_numForceAxes[1], DIDFT_AXIS);
			if (FAILED(hr))
				return hr;
			m_numForceAxes[1] = g_numForceAxes[1];
		}
	}
	return DI_OK;
}

// FUNCTION: FLATOUT 0x00500090
// name: inferred - opens an enumerated device in the first free slot, keeps its type, product name and product GUID
BOOL Joysticks::AddDevice(const DIDEVICEINSTANCE *instance)
{
	DIPROPDWORD prop;
	prop.diph.dwSize = sizeof(DIPROPDWORD);
	prop.diph.dwHeaderSize = sizeof(DIPROPHEADER);
	prop.diph.dwObj = 0;
	prop.diph.dwHow = DIPH_DEVICE;
	prop.dwData = DIPROPAUTOCENTER_OFF;
	for (int i = 0; i < MAX_JOYSTICKS; i++)
	{
		if (!g_foundDevices[i])
		{
			if (FAILED(g_directInput->CreateDevice(instance->guidInstance, &g_foundDevices[i], NULL)))
				return DIENUM_CONTINUE;
			switch (GET_DIDEVICE_TYPE(instance->dwDevType))
			{
			case DI8DEVTYPE_JOYSTICK:
				g_unk6BF354[i] = true;
				break;
			case DI8DEVTYPE_GAMEPAD:
				g_unk6BF35C[i] = true;
				break;
			case DI8DEVTYPE_DRIVING:
				g_unk6BF358[i] = true;
				break;
			}
			strcpy(m_names[i], instance->tszProductName);
			m_productGuids[i] = instance->guidProduct;
			g_foundDevices[i]->SetProperty(DIPROP_AUTOCENTER, &prop.diph);
			return DIENUM_CONTINUE;
		}
	}
	return DIENUM_CONTINUE;
}

// FUNCTION: FLATOUT 0x005001a0
// name: inferred - callback of IDirectInput8::EnumDevices in 0x4fffa0
static BOOL CALLBACK EnumDevicesCallback(LPCDIDEVICEINSTANCE instance, LPVOID context)
{
	if (context)
		return ((Joysticks *)context)->AddDevice(instance);
	return DIENUM_STOP;
}

// FUNCTION: FLATOUT 0x005001c0
// name: inferred - callback of EnumObjects in 0x4fffa0, counts at most two force feedback axes
// The exe tests the address of the context parameter, not its value.
static BOOL CALLBACK EnumForceAxesCallback(LPCDIDEVICEOBJECTINSTANCE instance, LPVOID context)
{
	DWORD *&count = (DWORD *&)context;
	if (!&count)
		return DIENUM_STOP;
	if (instance->dwFlags & DIDOI_FFACTUATOR)
		(*count)++;
	if (*count > 2)
		*count = 2;
	return DIENUM_CONTINUE;
}

// FUNCTION: FLATOUT 0x005001f0
// name: inferred - sets data format, saturation and cooperative level of the found devices
HRESULT InitDevices(HWND window)
{
	g_inputWindow = window;
	for (int i = 0; i < MAX_JOYSTICKS; i++)
	{
		if (g_foundDevices[i])
		{
			HRESULT hr = g_foundDevices[i]->SetDataFormat(&c_dfDIJoystick2);
			if (FAILED(hr))
				return hr;
			DIPROPDWORD prop;
			prop.diph.dwSize = sizeof(DIPROPDWORD);
			prop.diph.dwHeaderSize = sizeof(DIPROPHEADER);
			prop.diph.dwObj = 0;
			prop.diph.dwHow = DIPH_DEVICE;
			prop.dwData = 95000;
			g_foundDevices[i]->SetProperty(DIPROP_SATURATION, &prop.diph);
			hr = g_foundDevices[i]->SetCooperativeLevel(window, DISCL_EXCLUSIVE | DISCL_FOREGROUND);
			if (FAILED(hr))
				return hr;
		}
	}
	return DI_OK;
}

// FUNCTION: FLATOUT 0x00500270
// name: inferred - sets DIPROP_RANGE of an axis to -10000..10000
static BOOL SetAxisRange(const DIDEVICEOBJECTINSTANCE *instance, LPDIRECTINPUTDEVICE8 device)
{
	if (device && (instance->dwType & DIDFT_AXIS))
	{
		DIPROPRANGE range;
		range.diph.dwSize = sizeof(DIPROPRANGE);
		range.diph.dwHeaderSize = sizeof(DIPROPHEADER);
		range.diph.dwObj = instance->dwType;
		range.diph.dwHow = DIPH_BYID;
		range.lMin = -10000;
		range.lMax = 10000;
		if (FAILED(device->SetProperty(DIPROP_RANGE, &range.diph)))
			return DIENUM_STOP;
	}
	return DIENUM_CONTINUE;
}

// FUNCTION: FLATOUT 0x005002d0
// name: inferred - callback of EnumObjects in 0x4fb7a0
BOOL CALLBACK EnumRangeCallback(LPCDIDEVICEOBJECTINSTANCE instance, LPVOID context)
{
	if (context)
		return SetAxisRange(instance, (LPDIRECTINPUTDEVICE8)context);
	return DIENUM_STOP;
}

// FUNCTION: FLATOUT 0x005002f0
// name: inferred - polls a joystick and reads its state, switches the actuators with the auto center setting
HRESULT Joysticks::Read(int joystick)
{
	HRESULT hr;
	LPDIRECTINPUTDEVICE8 device = m_devices[joystick];
	if (!device)
		return DI_OK;
	if (FAILED(device->Poll()))
	{
		if (FAILED(device->Acquire()))
			return DI_OK;
		if (!m_autoCenter[joystick])
		{
			hr = device->SendForceFeedbackCommand(DISFFC_SETACTUATORSON);
			if (FAILED(hr))
			{
				m_unk2680[joystick] = false;
				return hr;
			}
			m_unk2680[joystick] = true;
		}
		else if (m_unk2680[joystick] && m_numForceAxes[joystick])
		{
			hr = device->SendForceFeedbackCommand(DISFFC_SETACTUATORSOFF);
			if (FAILED(hr))
				return hr;
			m_unk2680[joystick] = false;
		}
		return DI_OK;
	}
	if (!m_autoCenter[joystick])
	{
		if (!m_unk2680[joystick] && m_numForceAxes[joystick])
		{
			hr = device->SendForceFeedbackCommand(DISFFC_SETACTUATORSON);
			if (FAILED(hr))
			{
				m_unk2680[joystick] = false;
				return hr;
			}
			m_unk2680[joystick] = true;
		}
	}
	else if (m_unk2680[joystick] && m_numForceAxes[joystick])
	{
		hr = device->SendForceFeedbackCommand(DISFFC_SETACTUATORSOFF);
		if (FAILED(hr))
			return hr;
		m_unk2680[joystick] = false;
	}
	m_unk2460[joystick] = m_state[joystick];
	hr = m_devices[joystick]->GetDeviceState(sizeof(DIJOYSTATE2), &m_state[joystick]);
	if (FAILED(hr))
	{
		m_state[joystick] = m_unk2460[joystick];
		return hr;
	}
	return DI_OK;
}

// FUNCTION: FLATOUT 0x00500460
// name: inferred - fills the response curve of a joystick, a mix of x and x cubed
void Joysticks::SetSensitivity(int joystick, int percent)
{
	float cubic = percent * 0.01f;
	float linear = 1.0f - cubic;
	for (int i = 0; i < 1023; i++)
	{
		float x = (i - 511.0f) * (1.0f / 511.0f);
		float cube = x * x * x;
		m_unk220[joystick][i] = (DWORD)((cube * cubic + linear * x) * 10000.0f);
	}
	m_unk220[joystick][1023] = m_unk220[joystick][1022];
}

// FUNCTION: FLATOUT 0x005004e0
// name: inferred - releases the devices and DirectInput
void Joysticks::Close()
{
	for (int i = 0; i < MAX_JOYSTICKS; i++)
	{
		LPDIRECTINPUTDEVICE8 device = m_devices[i];
		if (device)
		{
			device->Unacquire();
			device->Release();
			m_devices[i] = NULL;
		}
	}
	if (g_directInput)
	{
		g_directInput->Release();
		g_directInput = NULL;
	}
}

// FUNCTION: FLATOUT 0x00500530
// name: inferred - sets DIPROP_AUTOCENTER
void Joysticks::SetAutoCenter(int joystick, int enable)
{
	if (m_devices[joystick])
	{
		m_devices[joystick]->Unacquire();
		DIPROPDWORD prop;
		prop.diph.dwSize = sizeof(DIPROPDWORD);
		prop.diph.dwHeaderSize = sizeof(DIPROPHEADER);
		prop.diph.dwObj = 0;
		prop.diph.dwHow = DIPH_DEVICE;
		if (enable)
		{
			prop.dwData = DIPROPAUTOCENTER_ON;
			m_autoCenter[joystick] = true;
		}
		else
		{
			prop.dwData = DIPROPAUTOCENTER_OFF;
			m_autoCenter[joystick] = false;
		}
		LPDIRECTINPUTDEVICE8 device = m_devices[joystick];
		device->SetProperty(DIPROP_AUTOCENTER, &prop.diph);
		device->Acquire();
	}
}

// FUNCTION: FLATOUT 0x005005b0
// name: inferred - sets DIPROP_DEADZONE
void Joysticks::SetDeadZone(int joystick, int deadZone)
{
	if (m_devices[joystick])
	{
		m_devices[joystick]->Unacquire();
		DIPROPDWORD prop;
		prop.diph.dwSize = sizeof(DIPROPDWORD);
		prop.diph.dwHeaderSize = sizeof(DIPROPHEADER);
		prop.diph.dwObj = 0;
		prop.diph.dwHow = DIPH_DEVICE;
		prop.dwData = deadZone;
		m_devices[joystick]->SetProperty(DIPROP_DEADZONE, &prop.diph);
		m_devices[joystick]->Acquire();
	}
}
