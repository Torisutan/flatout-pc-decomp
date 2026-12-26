// Helpers for positions between points.
// File name: inferred (both are expanded in 0x40b9f0).
#ifndef CURVE_H
#define CURVE_H

// name: inferred - a place on a cubic curve with its powers. Four functions keep the square and the cube at the same place, in the last 16 bytes of the stack
// frame, and never touch the last four: 0x409d00, 0x409e10, 0x404c30 and 0x484230 (Spline). The place of m_time is empty too, t is read from elsewhere; only
// in 0x404c30 a later Vector3 lies over it. Not Vector4: that is aligned to 16 bytes, the frames here are not. What the fourth float is stays open.
struct CurveTime
{
	float m_time;		// +0x0
	float m_square;		// +0x4
	float m_cube;		// +0x8
	float m_unkC;		// +0xC, never read
};

// name: inferred - Catmull-Rom curve between b and c, a and d are the points beside them
// evidence: 0x004047c0 and 0x00404f30 expand it, there is no copy of its own that is called
__forceinline float CatmullRom(float a, float b, float c, float d, const CurveTime &time)
{
	float halfA = a * -0.5f;
	float halfD = d * 0.5f;
	return (halfA + b * 1.5f - c * 1.5f + halfD) * time.m_cube
		+ (a - b * 2.5f + c * 2.0f - halfD) * time.m_square
		+ (halfA + c * 0.5f) * time.m_time
		+ b;
}

// name: inferred - limits a float by comparing the bits, correct for positive limits, expanded in 0x40b9f0
inline void ClampBits(float &value, float low, float high)
{
	int &bits = *(int *)&value;
	if (bits < *(int *)&low)
		bits = *(int *)&low;
	else if (bits > *(int *)&high)
		bits = *(int *)&high;
}

// name: inferred - limits a float to 0 to 1 by comparing the bits, as whole numbers in 0x40ff60
inline void ClampBitsToUnit(float &value)
{
	int &bits = *(int *)&value;
	if (bits < 0)
		bits = 0;
	else if (bits > 0x3F800000)
		bits = 0x3F800000;
}

// name: inferred - cubic curve through b and c with its factors worked out once, expanded in 0x40b9f0 for x, y and z and in 0x40bd30 for x and z
struct CubicCurve
{
	CubicCurve(float a, float b, float c, float d)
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
