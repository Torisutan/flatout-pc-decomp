// Fast conversion of a float to int.
// File name: inferred (one helper, expanded in 23 functions).
#ifndef FLOATTOINT_H
#define FLOATTOINT_H

// name: inferred - truncates a float to int without the FPU, the same sequence is expanded in every function that turns Lua numbers into int
inline int FloatToInt(float value)
{
	int bits = *(int *)&value;
	int sign = bits >> 31;
	int mantissa = (bits & 0x7FFFFF) | 0x800000;
	int exponent = ((bits >> 23) & 0xFF) - 127;
	int result = ((unsigned int)mantissa << 8) >> (31 - exponent);
	return ((result ^ sign) - sign) & ~(exponent >> 31);
}

#endif
