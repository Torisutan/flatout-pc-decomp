// Fade curves of the sound code.
// File name: inferred (inlined in 0x4103c0 and 0x413080).
#ifndef SOUNDMATH_H
#define SOUNDMATH_H

#include <math.h>

#define PI 3.1415927f		// name: inferred - constant 0x667d34
#define HALF_PI 1.5707964f	// name: inferred - constant 0x667ce8

// name: inferred - the exe subtracts pi/2 and uses fcos
inline float Sin(float angle)
{
	return cosf(angle - HALF_PI);
}

// name: string - script table "VolumeFader" with "FadeStart" and "FadeEnd", 0x412530 reads it
class VolumeFader
{
public:
	// name: inferred - 0 up to the start, 1 from the end on
	float GetVolume(float value) const
	{
		if (value < m_fadeStart)
			return 0.0f;
		if (value > m_fadeEnd)
			return 1.0f;
		return (value - m_fadeStart) / (m_fadeEnd - m_fadeStart);
	}

	float m_fadeStart;		// +0x00
	float m_fadeEnd;		// +0x04
};

// name: string - script table "SlideXFader" with "FadeStart", "FadeEnd", "GainRoll" and "GainSlide", 0x412530 reads it
class SlideXFader
{
public:
	// name: inferred - goes from the roll sound to the slide sound between start and end
	void GetVolumes(float slide, float &roll, float &slideVolume) const
	{
		if (slide < m_fadeStart)
		{
			roll = m_gainRoll;
			slideVolume = 0.0f;
		}
		else if (slide > m_fadeEnd)
		{
			roll = 0.0f;
			slideVolume = m_gainSlide;
		}
		else
		{
			float angle = (slide - m_fadeStart) / (m_fadeEnd - m_fadeStart) * PI;
			roll = (Sin(angle + HALF_PI) + 1.0f) * m_gainRoll * 0.5f;
			slideVolume = (Sin(angle - HALF_PI) + 1.0f) * m_gainSlide * 0.5f;
		}
	}

	float m_fadeStart;		// +0x00
	float m_fadeEnd;		// +0x04
	float m_gainRoll;		// +0x08
	float m_gainSlide;		// +0x0C
};

#endif
