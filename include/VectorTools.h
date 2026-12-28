// Small vector helpers of the scene loader.
// File name: inferred. They are apart from VectorMath.h because only 0x4b9250 is known to expand them.
#ifndef VECTOR_TOOLS_H
#define VECTOR_TOOLS_H

#include "VectorMath.h"

// name: inferred - the part of a vector along the surface with this normal, expanded three times in 0x46b370
inline Vector3 GetAlong(Vector3 v, Vector3 normal) { return v - normal * v.Dot(normal); }

// name: inferred - a length from the numbered components. 0x4ca150, which is not optimized, shows the text: each factor is taken by its number and
// kept in a place of its own (0x4cc87c to 0x4cc91a). Expanded in 0x460be0 and 0x4c3290 as well
// evidence: the loader 0x4ca150 is not optimized and calls plain inline functions, but this is expanded in it, as in 0x460be0 and 0x4c3290
__forceinline float GetLength(const Vector3 &v) { return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); }

// name: inferred - expanded three times in 0x4b9250
inline void Normalize(Vector3 &v)
{
	v *= 1.0f / v.Length();
}

// name: inferred - vector at right angles to both
// evidence: inline assembly - the same instructions in the same registers, always expanded: 113 places in 60 functions, 0x004012f0 and 0x00401b80 among them
__forceinline void SetCross(Vector3 &result, const Vector3 &a, const Vector3 &b)
{
	__asm
	{
		mov ecx, a
		mov edx, b
		mov eax, result
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 8]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 4]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 4]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 8]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx]
		fxch st(2)
		fsubp st(5), st
		fsubp st(3), st
		fsubp st(1), st
		fxch st(2)
		fstp dword ptr [eax]
		fstp dword ptr [eax + 4]
		fstp dword ptr [eax + 8]
	}
}

// name: inferred - adds the vector at right angles to both, the torque of a force
// evidence: inline assembly - the same instructions in the same registers, always expanded: 7 places in 5 functions, 0x00418510 and 0x00419b80 among them
__forceinline void AddCross(Vector3 &result, const Vector3 &a, const Vector3 &b)
{
	__asm
	{
		mov ecx, a
		mov edx, b
		mov eax, result
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 8]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 4]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 4]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 8]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx]
		fxch st(2)
		fsubp st(5), st
		fsubp st(3), st
		fsubp st(1), st
		fxch st(2)
		fadd dword ptr [eax]
		fxch st(1)
		fadd dword ptr [eax + 4]
		fxch st(2)
		fadd dword ptr [eax + 8]
		fxch st(1)
		fstp dword ptr [eax]
		fxch st(1)
		fstp dword ptr [eax + 4]
		fstp dword ptr [eax + 8]
	}
}

// name: inferred - takes the vector at right angles to both away, as the macro dCROSS of ODE 0.5 does with the operator -=
// evidence: inline assembly - the same instructions in the same registers: 0x004aba80 and 0x004b60d0
__forceinline void SubtractCross(Vector3 &result, const Vector3 &a, const Vector3 &b)
{
	__asm
	{
		mov ecx, a
		mov edx, b
		mov eax, result
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 8]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 4]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 4]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 8]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx]
		fxch st(2)
		fsubp st(5), st
		fsubp st(3), st
		fsubp st(1), st
		fxch st(2)
		fsubr dword ptr [eax]
		fxch st(1)
		fsubr dword ptr [eax + 4]
		fxch st(2)
		fsubr dword ptr [eax + 8]
		fxch st(1)
		fstp dword ptr [eax]
		fxch st(1)
		fstp dword ptr [eax + 4]
		fstp dword ptr [eax + 8]
	}
}

// name: inferred - moves a point into the space of the matrix, also in place (0x485cb0)
// evidence: inline assembly - the same instructions in the same registers, always expanded: 82 places in 53 functions, 0x00413260 and 0x004133b0 among them
__forceinline void TransformPoint(Vector3 &result, const Vector3 &v, const Matrix &matrix)
{
	__asm
	{
		mov ecx, v
		mov edx, matrix
		mov eax, result
		fld dword ptr [ecx]
		fmul dword ptr [edx]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 4]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 8]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 16]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 20]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 24]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 32]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 36]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 40]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fxch st(2)
		fadd dword ptr [edx + 48]
		fxch st(1)
		fadd dword ptr [edx + 52]
		fxch st(2)
		fadd dword ptr [edx + 56]
		fxch st(1)
		fstp dword ptr [eax]
		fstp dword ptr [eax + 8]
		fstp dword ptr [eax + 4]
	}
}

// name: inferred - turns a point by the matrix and adds a vector of its own instead of the place in the matrix
// evidence: inline assembly - the same instructions in the same registers, four pointers go through the frame, the last one in ebx: 0x0046b370, 0x0046ca80 and 0x00481850
__forceinline void TransformPoint(Vector3 &result, const Vector3 &v, const Matrix &matrix, const Vector3 &shift)
{
	__asm
	{
		mov ecx, v
		mov edx, matrix
		mov eax, result
		mov ebx, shift
		fld dword ptr [ecx]
		fmul dword ptr [edx]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 4]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 8]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 16]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 20]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 24]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 32]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 36]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 40]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fxch st(2)
		fadd dword ptr [ebx]
		fxch st(1)
		fadd dword ptr [ebx + 4]
		fxch st(2)
		fadd dword ptr [ebx + 8]
		fxch st(1)
		fstp dword ptr [eax]
		fstp dword ptr [eax + 8]
		fstp dword ptr [eax + 4]
	}
}

// name: inferred - the same for one point in place, a form of its own with two pointers
// evidence: inline assembly - the same instructions in the same registers, the result goes back through ecx: 0x00418290, 0x00413750 and twice in 0x004f88d0
__forceinline void TransformPoint(Vector3 &v, const Matrix &matrix)
{
	__asm
	{
		mov ecx, v
		mov edx, matrix
		fld dword ptr [ecx]
		fmul dword ptr [edx]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 4]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 8]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 16]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 20]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 24]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 32]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 36]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 40]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fxch st(2)
		fadd dword ptr [edx + 48]
		fxch st(1)
		fadd dword ptr [edx + 52]
		fxch st(2)
		fadd dword ptr [edx + 56]
		fxch st(1)
		fstp dword ptr [ecx]
		fstp dword ptr [ecx + 8]
		fstp dword ptr [ecx + 4]
	}
}

// name: inferred - moves a point into the space of the matrix, also in place (0x485cb0), four floats, the last one stays
// evidence: inline assembly - the same instructions in the same registers, always expanded: 82 places in 53 functions, 0x00413260 and 0x004133b0 among them
__forceinline void TransformPoint(Vector4 &result, const Vector4 &v, const Matrix &matrix)
{
	__asm
	{
		mov ecx, v
		mov edx, matrix
		mov eax, result
		fld dword ptr [ecx]
		fmul dword ptr [edx]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 4]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 8]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 16]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 20]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 24]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 32]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 36]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 40]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fxch st(2)
		fadd dword ptr [edx + 48]
		fxch st(1)
		fadd dword ptr [edx + 52]
		fxch st(2)
		fadd dword ptr [edx + 56]
		fxch st(1)
		fstp dword ptr [eax]
		fstp dword ptr [eax + 8]
		fstp dword ptr [eax + 4]
	}
}

Vector3 Refract(Vector3 normal, Vector3 direction, float index);	// 0x004bafa0

// name: inferred - turns a vector without moving it, four floats, the last one stays
// evidence: inline assembly - the same instructions in the same registers, always expanded: 50 places in 21 functions, 0x00408eb0 and 0x004189d0 among them
__forceinline void Rotate(Vector4 &result, const Vector4 &v, const Matrix &matrix)
{
	__asm
	{
		mov ecx, v
		mov edx, matrix
		mov eax, result
		fld dword ptr [ecx]
		fmul dword ptr [edx]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 4]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 8]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 16]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 20]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 24]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 32]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 36]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 40]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fxch st(2)
		fstp dword ptr [eax]
		fstp dword ptr [eax + 4]
		fstp dword ptr [eax + 8]
	}
}

// name: inferred - turns a vector without moving it
// evidence: inline assembly - the same instructions in the same registers, always expanded: 50 places in 21 functions, 0x00408eb0 and 0x004189d0 among them
__forceinline void Rotate(Vector3 &result, const Vector3 &v, const Matrix &matrix)
{
	__asm
	{
		mov ecx, v
		mov edx, matrix
		mov eax, result
		fld dword ptr [ecx]
		fmul dword ptr [edx]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 4]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 8]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 16]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 20]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 24]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 32]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 36]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 40]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fxch st(2)
		fstp dword ptr [eax]
		fstp dword ptr [eax + 4]
		fstp dword ptr [eax + 8]
	}
}

// name: inferred - the same for one vector in place, a form of its own with two pointers
// evidence: inline assembly - the same instructions in the same registers, read and written through eax: 5 places in 5 functions, 0x00480dc0 and 0x0042c740 among them
__forceinline void Rotate(Vector3 &v, const Matrix &matrix)
{
	__asm
	{
		mov edx, matrix
		mov eax, v
		fld dword ptr [eax]
		fmul dword ptr [edx]
		fld dword ptr [eax]
		fmul dword ptr [edx + 4]
		fld dword ptr [eax]
		fmul dword ptr [edx + 8]
		fld dword ptr [eax + 4]
		fmul dword ptr [edx + 16]
		fld dword ptr [eax + 4]
		fmul dword ptr [edx + 20]
		fld dword ptr [eax + 4]
		fmul dword ptr [edx + 24]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fld dword ptr [eax + 8]
		fmul dword ptr [edx + 32]
		fld dword ptr [eax + 8]
		fmul dword ptr [edx + 36]
		fld dword ptr [eax + 8]
		fmul dword ptr [edx + 40]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fxch st(2)
		fstp dword ptr [eax]
		fstp dword ptr [eax + 4]
		fstp dword ptr [eax + 8]
	}
}

// name: inferred - the other way round, from the world into the body, four floats, the last one stays
// evidence: inline assembly - the same instructions in the same registers, always expanded: 29 places in 15 functions, 0x00427e90 and 0x0042c680 among them
__forceinline void RotateInverse(Vector4 &result, const Matrix &matrix, const Vector4 &v)
{
	__asm
	{
		mov ecx, v
		mov edx, matrix
		mov eax, result
		fld dword ptr [ecx]
		fmul dword ptr [edx]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 16]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 32]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 4]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 20]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 36]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 8]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 24]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 40]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fxch st(2)
		fstp dword ptr [eax]
		fstp dword ptr [eax + 4]
		fstp dword ptr [eax + 8]
	}
}

// name: inferred - the other way round, from the world into the body
// evidence: inline assembly - the same instructions in the same registers, always expanded: 29 places in 15 functions, 0x00427e90 and 0x0042c680 among them
__forceinline void RotateInverse(Vector3 &result, const Matrix &matrix, const Vector3 &v)
{
	__asm
	{
		mov ecx, v
		mov edx, matrix
		mov eax, result
		fld dword ptr [ecx]
		fmul dword ptr [edx]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 16]
		fld dword ptr [ecx]
		fmul dword ptr [edx + 32]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 4]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 20]
		fld dword ptr [ecx + 4]
		fmul dword ptr [edx + 36]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 8]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 24]
		fld dword ptr [ecx + 8]
		fmul dword ptr [edx + 40]
		fxch st(2)
		faddp st(5), st
		faddp st(3), st
		faddp st(1), st
		fxch st(2)
		fstp dword ptr [eax]
		fstp dword ptr [eax + 4]
		fstp dword ptr [eax + 8]
	}
}

// name: inferred - the largest of three numbers. Expanded in 0x4adb40, 0x4bf450 and 0x4c52e0
// evidence: inline assembly - fcomi and fcmovb, which the compiler does not make for this processor setting, the same eight instructions in 0x004adb40, 0x004bf450 and 0x004c52e0, and the result is stored in the frame and read back at once
__forceinline float GetLargest(float a, float b, float c)
{
	float largest;
	__asm
	{
		fld a
		fld b
		fld c
		fcomi st, st(1)
		fcmovb st, st(1)
		fcomi st, st(2)
		fcmovb st, st(2)
		fstp largest
		fcompp
	}
	return largest;
}

// name: inferred - clears the three signs in place, expanded three times in 0x4b45e0, where the bits are masked with 0x7fffffff
inline void SetAbsolute(Vector3 &v)
{
	*(int *)&v.x &= 0x7fffffff;
	*(int *)&v.y &= 0x7fffffff;
	*(int *)&v.z &= 0x7fffffff;
}

// name: inferred - turns the sign, expanded six times in 0x487940 and three times each in 0x474ea0, 0x40aef0 and 0x4aa010, where the exe has xor with
// 0x80000000. A plain minus gives fchs, which the exe has in 0x487940 as well
inline float Negate(const float &value)
{
	int bits = *(int *)&value ^ 0x80000000;
	return *(float *)&bits;
}

// name: inferred - expanded eight times in 0x4b9250
inline void Scale(Vector4 &color, float factor)
{
	color.x *= factor;
	color.y *= factor;
	color.z *= factor;
	color.w *= factor;
}

// name: inferred - a times one factor plus b times another, expanded twice in 0x4b6250 for the speed a body gets from its own speed and its force. ODE writes it as a loop there
inline void SetScaledSum(Vector3 &result, const Vector3 &a, float scaleA, const Vector3 &b, float scaleB)
{
	result.x = a.x * scaleA + b.x * scaleB;
	result.y = a.y * scaleA + b.y * scaleB;
	result.z = a.z * scaleA + b.z * scaleB;
}

#endif
