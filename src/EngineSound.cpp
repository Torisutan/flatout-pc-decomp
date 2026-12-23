// File name: inferred, see EngineSound.h.
#include "EngineSound.h"

// FUNCTION: FLATOUT 0x0040fbf0
// name: inferred - starts the bank and the two lasting samples silently
void EngineSound::Start()
{
	Reset();
	m_bank.Start();
	if (!m_unk54)
	{
		int channel = PlaySample(m_unk9B4, 0, -1);
		m_unk9FC = channel;
		ReserveChannel(channel);
		if (m_unkA3C)
			m_unkA40 = PlaySample(m_unkA3C, 0, -1);
		else
			m_unkA40 = 0;
	}
}

// FUNCTION: FLATOUT 0x0040fcd0
// name: inferred - stops everything that 0x40fbf0 started
void EngineSound::Stop()
{
	if (!m_unk54)
	{
		if (m_unkA3C && m_unkA40)
		{
			FSOUND_StopSound(m_unkA40);
			m_unkA40 = 0;
		}
		int channel = m_unk9FC;
		ReleaseChannel(channel);
		StopChannel(channel);
		m_unk9FC = 0;
		m_gearChannel = 0;
		channel = m_loopChannel;
		if (channel)
		{
			FSOUND_SetReserved(channel, false);
			FSOUND_StopSound(channel);
			m_loopChannel = 0;
		}
		m_unkA18 = 0;
	}
	m_bank.Stop();
}

// FUNCTION: FLATOUT 0x0040fd60
// name: inferred - stops the lasting sound and sets the members back
void EngineSound::Reset()
{
	m_unk1C = 0;
	m_unk18 = m_unk28;
	m_unk44 = m_unk28;
	m_unk4C = 0;
	m_gearChannel = 0;
	m_timeSinceGear = 1000;
	if (!m_unk54 && m_loopOn)
	{
		int channel = m_loopChannel;
		ReleaseChannel(channel);
		StopChannel(channel);
		m_loopChannel = 0;
		m_loopOn = false;
	}
	m_unkA18 = 0;
	m_unkA4C = 0.0f;
	m_unkA48 = 0;
	m_unkA24 = (float)m_unkA28;
	m_unkA50 = (float)m_unkA54;
}

// FUNCTION: FLATOUT 0x0040fdf0
// name: inferred - called for every change of the gear, at most once in 100 milliseconds
void EngineSound::PlayGearSound()
{
	if (!m_unk54 && m_timeSinceGear > 100)
	{
		m_gearChannel = PlaySample(m_gearSample, (unsigned int)(m_gearVolume * 255.0f));
		m_timeSinceGear = 0;
		if (m_unkA44)
		{
			m_unkA48 = PlaySample(m_unkA44, (unsigned int)(m_unkA5C * m_unkA4C * m_unkA38 * 255.0f));
			m_unkA50 = 0.0f;
			m_unkA4C = 0.0f;
		}
	}
}

// FUNCTION: FLATOUT 0x004104a0
// name: inferred - starts and stops a lasting sound with an own sample for its start
void EngineSound::SetLoop(bool on)
{
	if (!m_unk54)
	{
		if (on)
		{
			if (!m_loopOn)
			{
				m_loopChannel = PlaySample(m_loopSample, (unsigned int)(m_loopVolume * 255.0f));
				ReserveChannel(m_loopChannel);
				m_loopOn = true;
				if (m_unkA28 <= m_unkA24)
					m_unkA18 = PlaySample(m_unkA14, (unsigned int)(m_unkA2C * 255.0f));
				m_unkA24 = 0.0f;
			}
		}
		else if (m_loopOn)
		{
			int channel = m_loopChannel;
			ReleaseChannel(channel);
			StopChannel(channel);
			m_loopChannel = 0;
			m_loopOn = false;
		}
	}
}
