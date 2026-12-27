// Fast conversion of a float to int.
// File name: inferred (one helper, expanded in 23 functions).
#ifndef FLOATTOINT_H
#define FLOATTOINT_H

// name: inferred - truncates a float to int without the FPU, the same sequence is expanded in every function that turns Lua numbers into int
// evidence: 0x0043a240 expands it behind a switch, where the place of the call is above the limit of the compiler. Only likely: a plain form that matches replaces it
__forceinline int FloatToInt(const float &value)
{
	int bits = *(const int *)&value;
	int sign = bits >> 31;
	int mantissa = (bits & 0x7FFFFF) | 0x800000;
	int exponent = ((bits >> 23) & 0xFF) - 127;
	int result = ((unsigned int)mantissa << 8) >> (31 - exponent);
	return ((result ^ sign) - sign) & ~(exponent >> 31);
}

// name: inferred - approximation of a power on the bits of the float, expanded in 0x449cf0. FastSqrt is the same for the power 0.5
inline float FastPower(float base, float exponent)
{
	int bits = *(int *)&base;
	bits -= 0x3F800000;
	bits = (int)(bits * exponent) + 0x3F800000;
	return *(float *)&bits;
}

// name: inferred - one divided by the square root with two steps of Newton's method, expanded in 0x430140
inline float FastInverseSqrt(float value)
{
	float half = value * 0.5f;
	*(unsigned int *)&value = 0x5F3759DF - (*(unsigned int *)&value >> 1);
	value = (1.5f - half * value * value) * value;
	return (1.5f - half * value * value) * value;
}

// name: inferred - compares the bits, right for positive numbers, expanded in 0x42f740
inline bool IsPositiveGreater(const float &a, const float &b)
{
	return *(const int *)&a > *(const int *)&b;
}

// name: inferred - the same test the other way round, expanded in 0x469f80, 0x46e0c0 and 0x479820 for the age of a particle (0x46e1f5 compares the time with the life)
inline bool IsPositiveLess(const float &a, const float &b)
{
	return *(const int *)&a < *(const int *)&b;
}

// name: inferred - looks at the sign bit only, expanded in 0x44a0b0, 0x491b10, 0x417bd0 and 0x408eb0
inline unsigned int IsNegative(const float &value)
{
	return *(unsigned int *)&value & 0x80000000;
}
inline unsigned int HaveDifferentSigns(const float &a, const float &b)
{
	return (*(unsigned int *)&a ^ *(unsigned int *)&b) & 0x80000000;
}

// name: inferred - limits a value to 0..1 by comparing the bits of the float, expanded twice in 0x4fdd10 and in 0x473700
inline void ClampToOne(float &value)
{
	int &bits = *(int *)&value;
	if (bits < 0)
		bits = 0;
	else if (bits > 0x3f800000)
		bits = 0x3f800000;
}

// name: inferred - 0 to 1 as a byte, expanded in 0x42a980
inline unsigned char PackUnit(float value)
{
	value *= 255.0f;
	if (value < 0.0f)
		value = 0.0f;
	else if (value > 255.0f)
		value = 255.0f;
	return (unsigned char)(unsigned int)value;
}

// name: inferred - the opposite, expanded in 0x491d40 and 0x491f20
inline float UnpackUnit(unsigned char value)
{
	return value * (1.0f / 255.0f);
}

#endif
