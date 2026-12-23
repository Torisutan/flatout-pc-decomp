// Helpers for positions between points.
// File name: inferred (both are expanded in 0x40b9f0).
#ifndef CURVE_H
#define CURVE_H

// name: inferred - limits a float by comparing the bits, correct for positive limits, expanded in 0x40b9f0
inline void ClampBits(float &value, float low, float high)
{
	int &bits = *(int *)&value;
	if (bits < *(int *)&low)
		bits = *(int *)&low;
	else if (bits > *(int *)&high)
		bits = *(int *)&high;
}

// name: inferred - cubic curve through b and c, expanded three times in 0x40b9f0
inline float InterpolateCubic(float a, float b, float c, float d, float t)
{
	float cubic = -0.5f * a + 1.5f * b - 1.5f * c + 0.5f * d;
	float square = a - 2.5f * b + 2.0f * c - 0.5f * d;
	float linear = -0.5f * a + 0.5f * c;
	return cubic * (t * t * t) + square * (t * t) + linear * t + b;
}

// name: inferred - the same curve with its factors worked out once, expanded in 0x40bd30 for x and z
struct CubicCurve
{
	CubicCurve(float a, float b, float c, float d)
	{
		m_cubic = -0.5f * a + 1.5f * b - 1.5f * c + 0.5f * d;
		m_square = a - 2.5f * b + 2.0f * c - 0.5f * d;
		m_linear = -0.5f * a + 0.5f * c;
		m_start = b;
	}
	float GetValue(float t) const
	{
		float t2 = t * t;
		float t3 = t2 * t;
		return m_cubic * t3 + m_square * t2 + m_linear * t + m_start;
	}

	float m_cubic;
	float m_square;
	float m_linear;
	float m_start;
};

#endif
