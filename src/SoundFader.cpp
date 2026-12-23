// File name: inferred (0x4103c0, called five times per frame by the engine sound).
#include <math.h>
#include "Sound.h"
#include "SoundMath.h"

// FUNCTION: FLATOUT 0x004103c0
// name: inferred - volume for a value: 0 outside the range, a smooth curve at both ends, the full gain between them
float SoundFader::GetVolume(float value)
{
	if (value < m_fadeInStart || value > m_fadeOutEnd)
		return 0.0f;
	if (value < m_fadeInEnd)
	{
		float fade = 1.0f - (Sin((value - m_fadeInStart) / (m_fadeInEnd - m_fadeInStart) * PI - HALF_PI) + 1.0f) * 0.5f;
		return (1.0f - fade * fade) * m_gain;
	}
	if (value > m_fadeOutStart)
	{
		float fade = 1.0f - (Sin((value - m_fadeOutStart) / (m_fadeOutEnd - m_fadeOutStart) * PI + HALF_PI) + 1.0f) * 0.5f;
		return (1.0f - fade * fade) * m_gain;
	}
	return m_gain;
}
