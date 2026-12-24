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

// name: inferred - cubic curve through b and c with its factors worked out once, expanded in 0x40b9f0 for x, y and z and in 0x40bd30 for x and z
struct CubicCurve
{
	CubicCurve(const float &a, const float &b, const float &c, const float &d)
	{
		float before = -0.5f * a;
		float after = 0.5f * d;
		m_cubic = 1.5f * b + before - 1.5f * c + after;
		m_square = a - 2.5f * b + 2.0f * c - after;
		m_linear = 0.5f * c + before;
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
