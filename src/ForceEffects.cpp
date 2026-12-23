// File name: inferred (functions 0x500620..0x5010d0 in address order).
#include "ForceFeedback.h"

// FUNCTION: FLATOUT 0x00500620
// name: inferred - constructor, called for five members in 0x4fb640
ForceEffects::ForceEffects()
{
	for (int i = 0; i < MAX_JOYSTICKS; i++)
	{
		for (int j = 0; j < MAX_EFFECTS; j++)
		{
			m_started[i][j] = false;
			m_effects[i][j] = NULL;
		}
	}
}

// FUNCTION: FLATOUT 0x00500650
// name: inferred - acquires the joystick and calls IDirectInputEffect::Start
HRESULT ForceEffects::Start(LPDIRECTINPUTDEVICE8 &device, int joystick, int effect)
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

// FUNCTION: FLATOUT 0x00500690
// name: inferred - acquires the joystick and calls IDirectInputEffect::Stop
HRESULT ForceEffects::Stop(LPDIRECTINPUTDEVICE8 &device, int joystick, int effect)
{
	HRESULT hr = DI_OK;
	if (!m_started[joystick][effect])
		return hr;
	LPDIRECTINPUTEFFECT p = m_effects[joystick][effect];
	if (p)
	{
		device->Acquire();
		hr = p->Stop();
		if (SUCCEEDED(hr))
			m_started[joystick][effect] = false;
	}
	return hr;
}

// FUNCTION: FLATOUT 0x005006d0
// name: inferred - acquires the joystick and calls IDirectInputEffect::Unload
HRESULT ForceEffects::Unload(LPDIRECTINPUTDEVICE8 &device, int joystick, int effect)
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

// FUNCTION: FLATOUT 0x00500710
// name: inferred - IDirectInputEffect::GetEffectStatus reports DIEGES_PLAYING
bool ForceEffects::IsPlaying(int joystick, int effect)
{
	LPDIRECTINPUTEFFECT p = m_effects[joystick][effect];
	if (p)
	{
		DWORD status = 0;
		if (SUCCEEDED(p->GetEffectStatus(&status)))
			return status == DIEGES_PLAYING;
	}
	return false;
}

// FUNCTION: FLATOUT 0x00500750
// name: inferred - sets DIPROP_FFGAIN from a percentage
void ForceEffects::SetGain(LPDIRECTINPUTDEVICE8 &device, DWORD percent)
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

// FUNCTION: FLATOUT 0x005007b0
// name: inferred - destructor, called for the same five members in reverse order in 0x4f1360 and 0x4f1570
ForceEffects::~ForceEffects()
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

// FUNCTION: FLATOUT 0x005007f0
// name: inferred - unloads the old effect and calls CreateEffect with DICONDITION parameters
HRESULT ForceEffects::CreateCondition(LPDIRECTINPUTDEVICE8 &device, int joystick, int effect, DWORD flags, DWORD duration, DWORD samplePeriod, DWORD gain, DWORD triggerButton, DWORD triggerRepeat, DWORD numAxes, DWORD axis0, DWORD axis1, LONG direction0, LONG direction1, LONG offset, LONG positiveCoefficient, LONG negativeCoefficient, DWORD positiveSaturation, DWORD negativeSaturation, LONG deadBand, DWORD startDelay, REFGUID guid)
{
	HRESULT hr = DI_OK;
	Unload(device, joystick, effect);
	if (device)
	{
		DWORD axes[2] = { axis0, axis1 };
		LONG directions[2] = { direction0, direction1 };
		DICONDITION conditions[2] =
		{
			{ offset, positiveCoefficient, negativeCoefficient, positiveSaturation, negativeSaturation, deadBand },
			{ 0, 8000, 8000, 8000, 8000, 500 }
		};
		DIEFFECT params;
		ZeroMemory(&params, sizeof(params));
		params.dwSize = sizeof(DIEFFECT);
		params.dwFlags = flags;
		params.dwDuration = duration;
		params.dwSamplePeriod = samplePeriod;
		params.dwGain = gain;
		params.dwTriggerButton = triggerButton;
		params.dwTriggerRepeatInterval = triggerRepeat;
		params.cAxes = numAxes;
		params.rgdwAxes = axes;
		params.rglDirection = directions;
		params.lpEnvelope = NULL;
		params.cbTypeSpecificParams = numAxes * sizeof(DICONDITION);
		params.lpvTypeSpecificParams = conditions;
		params.dwStartDelay = startDelay;
		hr = device->CreateEffect(guid, &params, &m_effects[joystick][effect], NULL);
		if (FAILED(hr))
			return hr;
	}
	if (!m_effects[joystick][effect])
		return E_FAIL;
	return hr;
}

// FUNCTION: FLATOUT 0x005009c0
// name: inferred - calls SetParameters with a new direction and DICONDITION
HRESULT ForceEffects::SetCondition(int joystick, int effect, DWORD flags, DWORD duration, DWORD samplePeriod, DWORD gain, DWORD triggerButton, DWORD triggerRepeat, DWORD numAxes, DWORD axis0, DWORD axis1, LONG direction0, LONG direction1, LONG offset, LONG positiveCoefficient, LONG negativeCoefficient, DWORD positiveSaturation, DWORD negativeSaturation, LONG deadBand, DWORD startDelay)
{
	HRESULT hr = DI_OK;
	if (m_effects[joystick][effect])
	{
		DWORD axes[2] = { axis0, axis1 };
		LONG directions[2] = { direction0, direction1 };
		DICONDITION conditions[2] =
		{
			{ offset, positiveCoefficient, negativeCoefficient, positiveSaturation, negativeSaturation, deadBand },
			{ 0, 8000, 8000, 8000, 8000, 500 }
		};
		DIEFFECT params;
		ZeroMemory(&params, sizeof(params));
		params.dwSize = sizeof(DIEFFECT);
		params.dwFlags = flags;
		params.dwDuration = duration;
		params.dwSamplePeriod = samplePeriod;
		params.dwGain = gain;
		params.dwTriggerButton = triggerButton;
		params.dwTriggerRepeatInterval = triggerRepeat;
		params.cAxes = numAxes;
		params.rgdwAxes = axes;
		params.rglDirection = directions;
		params.lpEnvelope = NULL;
		params.cbTypeSpecificParams = numAxes * sizeof(DICONDITION);
		params.lpvTypeSpecificParams = conditions;
		params.dwStartDelay = startDelay;
		hr = m_effects[joystick][effect]->SetParameters(&params, DIEP_DIRECTION | DIEP_TYPESPECIFICPARAMS);
	}
	return hr;
}

// FUNCTION: FLATOUT 0x00500b20
// name: inferred - unloads the old effect and calls CreateEffect with DICONSTANTFORCE parameters
HRESULT ForceEffects::CreateConstant(LPDIRECTINPUTDEVICE8 &device, int joystick, int effect, DWORD flags, DWORD duration, DWORD samplePeriod, DWORD gain, DWORD triggerButton, DWORD triggerRepeat, DWORD numAxes, DWORD axis0, DWORD axis1, LONG direction0, LONG direction1, LONG magnitude, DWORD startDelay, DWORD attackLevel, DWORD attackTime, DWORD fadeLevel, DWORD fadeTime, REFGUID guid)
{
	HRESULT hr = DI_OK;
	Unload(device, joystick, effect);
	if (device)
	{
		DWORD axes[2] = { axis0, axis1 };
		LONG directions[2] = { direction0, direction1 };
		DICONSTANTFORCE force = { magnitude };
		DIENVELOPE envelope;
		envelope.dwSize = sizeof(DIENVELOPE);
		envelope.dwAttackLevel = attackLevel;
		envelope.dwAttackTime = attackTime;
		envelope.dwFadeLevel = fadeLevel;
		envelope.dwFadeTime = fadeTime;
		DIEFFECT params;
		ZeroMemory(&params, sizeof(params));
		params.dwSize = sizeof(DIEFFECT);
		params.dwFlags = flags;
		params.dwDuration = duration;
		params.dwSamplePeriod = samplePeriod;
		params.dwGain = gain;
		params.dwTriggerButton = triggerButton;
		params.dwTriggerRepeatInterval = triggerRepeat;
		params.cAxes = numAxes;
		params.rgdwAxes = axes;
		params.rglDirection = directions;
		params.lpEnvelope = &envelope;
		params.cbTypeSpecificParams = sizeof(DICONSTANTFORCE);
		params.lpvTypeSpecificParams = &force;
		params.dwStartDelay = startDelay;
		hr = device->CreateEffect(guid, &params, &m_effects[joystick][effect], NULL);
		if (FAILED(hr))
			return hr;
	}
	if (!m_effects[joystick][effect])
		return E_FAIL;
	return hr;
}

// FUNCTION: FLATOUT 0x00500ca0
// name: inferred - calls SetParameters with a new direction and DICONSTANTFORCE
HRESULT ForceEffects::SetConstant(int joystick, int effect, DWORD flags, DWORD duration, DWORD samplePeriod, DWORD gain, DWORD triggerButton, DWORD triggerRepeat, DWORD numAxes, DWORD axis0, DWORD axis1, LONG direction0, LONG direction1, LONG magnitude, DWORD startDelay, DWORD attackLevel, DWORD attackTime, DWORD fadeLevel, DWORD fadeTime)
{
	HRESULT hr = DI_OK;
	if (m_effects[joystick][effect])
	{
		DWORD axes[2] = { axis0, axis1 };
		LONG directions[2] = { direction0, direction1 };
		DICONSTANTFORCE force = { magnitude };
		DIENVELOPE envelope;
		envelope.dwSize = sizeof(DIENVELOPE);
		envelope.dwAttackLevel = attackLevel;
		envelope.dwAttackTime = attackTime;
		envelope.dwFadeLevel = fadeLevel;
		envelope.dwFadeTime = fadeTime;
		DIEFFECT params;
		ZeroMemory(&params, sizeof(params));
		params.dwSize = sizeof(DIEFFECT);
		params.dwFlags = flags;
		params.dwDuration = duration;
		params.dwSamplePeriod = samplePeriod;
		params.dwGain = gain;
		params.dwTriggerButton = triggerButton;
		params.dwTriggerRepeatInterval = triggerRepeat;
		params.cAxes = numAxes;
		params.rgdwAxes = axes;
		params.rglDirection = directions;
		params.lpEnvelope = &envelope;
		params.cbTypeSpecificParams = sizeof(DICONSTANTFORCE);
		params.lpvTypeSpecificParams = &force;
		params.dwStartDelay = startDelay;
		hr = m_effects[joystick][effect]->SetParameters(&params, DIEP_DIRECTION | DIEP_TYPESPECIFICPARAMS);
	}
	return hr;
}

// FUNCTION: FLATOUT 0x00500dd0
// name: inferred - unloads the old effect and calls CreateEffect with DIPERIODIC parameters
HRESULT ForceEffects::CreatePeriodic(LPDIRECTINPUTDEVICE8 &device, int joystick, int effect, DWORD flags, DWORD duration, DWORD samplePeriod, DWORD gain, DWORD triggerButton, DWORD triggerRepeat, DWORD numAxes, DWORD axis0, DWORD axis1, LONG direction0, LONG direction1, DWORD magnitude, LONG offset, DWORD phase, DWORD period, DWORD startDelay, DWORD attackLevel, DWORD attackTime, DWORD fadeLevel, DWORD fadeTime, REFGUID guid)
{
	HRESULT hr = DI_OK;
	Unload(device, joystick, effect);
	if (device)
	{
		DWORD axes[2] = { axis0, axis1 };
		LONG directions[2] = { direction0, direction1 };
		DIPERIODIC periodic = { magnitude, offset, phase, period };
		DIENVELOPE envelope;
		envelope.dwSize = sizeof(DIENVELOPE);
		envelope.dwAttackLevel = attackLevel;
		envelope.dwAttackTime = attackTime;
		envelope.dwFadeLevel = fadeLevel;
		envelope.dwFadeTime = fadeTime;
		DIEFFECT params;
		ZeroMemory(&params, sizeof(params));
		params.dwSize = sizeof(DIEFFECT);
		params.dwFlags = flags;
		params.dwDuration = duration;
		params.dwSamplePeriod = samplePeriod;
		params.dwGain = gain;
		params.dwTriggerButton = triggerButton;
		params.dwTriggerRepeatInterval = triggerRepeat;
		params.cAxes = numAxes;
		params.rgdwAxes = axes;
		params.rglDirection = directions;
		params.lpEnvelope = &envelope;
		params.cbTypeSpecificParams = sizeof(DIPERIODIC);
		params.lpvTypeSpecificParams = &periodic;
		params.dwStartDelay = startDelay;
		hr = device->CreateEffect(guid, &params, &m_effects[joystick][effect], NULL);
		if (FAILED(hr))
			return hr;
	}
	if (!m_effects[joystick][effect])
		return E_FAIL;
	return hr;
}

// FUNCTION: FLATOUT 0x00500f80
// name: inferred - calls SetParameters with a new direction and DIPERIODIC
HRESULT ForceEffects::SetPeriodic(int joystick, int effect, DWORD flags, DWORD duration, DWORD samplePeriod, DWORD gain, DWORD triggerButton, DWORD triggerRepeat, DWORD numAxes, DWORD axis0, DWORD axis1, LONG direction0, LONG direction1, DWORD magnitude, LONG offset, DWORD phase, DWORD period, DWORD startDelay, DWORD attackLevel, DWORD attackTime, DWORD fadeLevel, DWORD fadeTime)
{
	HRESULT hr = DI_OK;
	if (m_effects[joystick][effect])
	{
		DWORD axes[2] = { axis0, axis1 };
		LONG directions[2] = { direction0, direction1 };
		DIPERIODIC periodic = { magnitude, offset, phase, period };
		DIENVELOPE envelope;
		envelope.dwSize = sizeof(DIENVELOPE);
		envelope.dwAttackLevel = attackLevel;
		envelope.dwAttackTime = attackTime;
		envelope.dwFadeLevel = fadeLevel;
		envelope.dwFadeTime = fadeTime;
		DIEFFECT params;
		ZeroMemory(&params, sizeof(params));
		params.dwSize = sizeof(DIEFFECT);
		params.dwFlags = flags;
		params.dwDuration = duration;
		params.dwSamplePeriod = samplePeriod;
		params.dwGain = gain;
		params.dwTriggerButton = triggerButton;
		params.dwTriggerRepeatInterval = triggerRepeat;
		params.cAxes = numAxes;
		params.rgdwAxes = axes;
		params.rglDirection = directions;
		params.lpEnvelope = &envelope;
		params.cbTypeSpecificParams = sizeof(DIPERIODIC);
		params.lpvTypeSpecificParams = &periodic;
		params.dwStartDelay = startDelay;
		hr = m_effects[joystick][effect]->SetParameters(&params, DIEP_DIRECTION | DIEP_TYPESPECIFICPARAMS);
	}
	return hr;
}
