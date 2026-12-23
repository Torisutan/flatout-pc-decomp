// Clock of the menu, the videos and the windows.
// File name: inferred (see Timer.h).
#include "Timer.h"

int Timer::s_numTimers;
unsigned __int64 Timer::s_frequency;
unsigned int Timer::s_period = 1;

// FUNCTION: FLATOUT 0x004ef2d0
// name: inferred - constructor, the first timer looks for the performance counter and sets the period of the multimedia timer
Timer::Timer()
{
	if (s_numTimers == 0)
	{
		if (!QueryPerformanceFrequency((LARGE_INTEGER *)&s_frequency))
			s_frequency = 0;
		TIMECAPS caps;
		unsigned int period = 1;
		if (timeGetDevCaps(&caps, sizeof(caps)) == TIMERR_NOERROR)
		{
			period = min(max(caps.wPeriodMin, 1), caps.wPeriodMax);
			timeBeginPeriod(period);
		}
		s_period = period;
	}
	s_numTimers++;
	Reset();
}

// FUNCTION: FLATOUT 0x004ef390
// name: inferred - time since the last call, what is left of a millisecond is kept for the next one
void Timer::Update()
{
	if (!s_frequency)
	{
		unsigned int count = timeGetTime();
		m_frameTime = count - (unsigned int)m_lastCount;
		m_time += m_frameTime;
		m_lastCount = count;
		m_frameSeconds = m_frameTime * 0.001f;
	}
	else
	{
		unsigned __int64 count;
		QueryPerformanceCounter((LARGE_INTEGER *)&count);
		unsigned __int64 ticks = (count - m_lastCount) * 1000 + m_remainder;
		m_frameTime = (unsigned int)(ticks / s_frequency);
		m_time += m_frameTime;
		m_remainder = ticks % s_frequency;
		m_lastCount = count;
		m_frameSeconds = m_frameTime * 0.001f;
	}
}

// FUNCTION: FLATOUT 0x004ef470
// name: inferred - starts again at zero, also expanded in the constructor
void Timer::Reset()
{
	if (s_frequency)
		QueryPerformanceCounter((LARGE_INTEGER *)&m_lastCount);
	else
		m_lastCount = timeGetTime();
	m_remainder = 0;
	m_time = 0;
	m_frameTime = 0;
	m_frameSeconds = 0.0f;
}
