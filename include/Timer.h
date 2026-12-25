// Clock of the menu, the videos and the windows.
// File name: inferred (0x4ef2d0 and 0x4ef390 are neighbours and share this class).
#ifndef TIMER_H
#define TIMER_H

#include <windows.h>
#include <mmsystem.h>

// name: inferred - measures the time between two calls in milliseconds, 0x4ef390
class Timer
{
public:
	Timer();		// 0x004ef2d0
	~Timer()
	{
		if (--s_numTimers == 0)
			timeEndPeriod(s_period);
	}

	void Update();	// 0x004ef390
	void Reset();	// 0x004ef470
	// name: inferred - 0x462930 and 0x463250 load the value on its own before they add it, 0x4629cb and 0x46332f
	unsigned int GetFrameTime() const { return m_frameTime; }

	static int s_numTimers;					// 0x006c008c
	static unsigned __int64 s_frequency;	// 0x006c0090, 0 without a performance counter
	static unsigned int s_period;			// 0x006943e8, of the multimedia timer

	unsigned __int64 m_lastCount;	// +0x00
	unsigned __int64 m_remainder;	// +0x08
	unsigned int m_time;			// +0x10
	unsigned int m_frameTime;		// +0x14
	float m_frameSeconds;			// +0x18
};

#endif
