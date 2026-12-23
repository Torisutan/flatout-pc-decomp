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

#endif
