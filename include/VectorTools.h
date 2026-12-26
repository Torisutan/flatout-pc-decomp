// Small vector helpers of the scene loader.
// File name: inferred. They are apart from VectorMath.h because only 0x4b9250 is known to expand them.
#ifndef VECTOR_TOOLS_H
#define VECTOR_TOOLS_H

#include "VectorMath.h"

// name: inferred - expanded three times in 0x4b9250
inline void Normalize(Vector3 &v)
{
	v *= 1.0f / v.Length();
}

// name: inferred - vector at right angles to both, expanded twice in 0x4b9250. The original has inline assembly here
inline void SetCross(Vector3 &result, const Vector3 &a, const Vector3 &b)
{
	float x = a.y * b.z - a.z * b.y;
	float y = a.z * b.x - a.x * b.z;
	float z = a.x * b.y - a.y * b.x;
	result.x = x;
	result.y = y;
	result.z = z;
}

// name: inferred - moves a point into the space of the matrix, expanded three times in 0x465a50. The original has inline assembly here
// that stores behind the last load: 0x485cb0 moves a point in place. The point comes by value: likely, not proven. With a reference it
// goes wrong in place, and 0x4133b0 and 0x408eb0, which expand these helpers, take this in the register of the exe only this way
inline void TransformPoint(Vector3 &result, const Matrix &matrix, Vector3 v)
{
	float x = v.x * matrix.m[0][0] + v.y * matrix.m[1][0] + v.z * matrix.m[2][0] + matrix.m[3][0];
	float y = v.x * matrix.m[0][1] + v.y * matrix.m[1][1] + v.z * matrix.m[2][1] + matrix.m[3][1];
	float z = v.x * matrix.m[0][2] + v.y * matrix.m[1][2] + v.z * matrix.m[2][2] + matrix.m[3][2];
	result.x = x;
	result.y = y;
	result.z = z;
}

// name: inferred - the same for four floats, the last part stays, expanded twice each in 0x4d1cf0 and 0x4d23c0
inline void TransformPoint(Vector4 &result, const Matrix &matrix, const Vector4 &v)
{
	float x = v.x * matrix.m[0][0] + v.y * matrix.m[1][0] + v.z * matrix.m[2][0] + matrix.m[3][0];
	float y = v.x * matrix.m[0][1] + v.y * matrix.m[1][1] + v.z * matrix.m[2][1] + matrix.m[3][1];
	float z = v.x * matrix.m[0][2] + v.y * matrix.m[1][2] + v.z * matrix.m[2][2] + matrix.m[3][2];
	result.x = x;
	result.y = y;
	result.z = z;
}

Vector3 Refract(Vector3 normal, Vector3 direction, float index);	// 0x004bafa0

// name: inferred - turns a vector without moving it, expanded twice in 0x4ad150. The original has inline assembly here, which stores
// behind the last load: 0x480dc0 turns a vector in place
inline void Rotate(Vector4 &result, const Matrix &matrix, const Vector4 &v)
{
	float x = v.x * matrix.m[0][0] + v.y * matrix.m[1][0] + v.z * matrix.m[2][0];
	float y = v.x * matrix.m[0][1] + v.y * matrix.m[1][1] + v.z * matrix.m[2][1];
	float z = v.x * matrix.m[0][2] + v.y * matrix.m[1][2] + v.z * matrix.m[2][2];
	result.x = x;
	result.y = y;
	result.z = z;
}

// name: inferred - the same for three floats, by value as in TransformPoint, expanded twice in 0x5042e0
inline void Rotate(Vector3 &result, const Matrix &matrix, Vector3 v)
{
	float x = v.x * matrix.m[0][0] + v.y * matrix.m[1][0] + v.z * matrix.m[2][0];
	float y = v.x * matrix.m[0][1] + v.y * matrix.m[1][1] + v.z * matrix.m[2][1];
	float z = v.x * matrix.m[0][2] + v.y * matrix.m[1][2] + v.z * matrix.m[2][2];
	result.x = x;
	result.y = y;
	result.z = z;
}

// name: inferred - the other way round, from the world into the body
inline void RotateInverse(Vector4 &result, const Matrix &matrix, const Vector4 &v)
{
	float x = v.x * matrix.m[0][0] + v.y * matrix.m[0][1] + v.z * matrix.m[0][2];
	float y = v.x * matrix.m[1][0] + v.y * matrix.m[1][1] + v.z * matrix.m[1][2];
	float z = v.x * matrix.m[2][0] + v.y * matrix.m[2][1] + v.z * matrix.m[2][2];
	result.x = x;
	result.y = y;
	result.z = z;
}

// name: inferred - expanded twice in 0x4aca50
inline void RotateInverse(Vector3 &result, const Matrix &matrix, const Vector3 &v)
{
	float x = v.x * matrix.m[0][0] + v.y * matrix.m[0][1] + v.z * matrix.m[0][2];
	float y = v.x * matrix.m[1][0] + v.y * matrix.m[1][1] + v.z * matrix.m[1][2];
	float z = v.x * matrix.m[2][0] + v.y * matrix.m[2][1] + v.z * matrix.m[2][2];
	result.x = x;
	result.y = y;
	result.z = z;
}

// name: inferred - expanded eight times in 0x4b9250
inline void Scale(Vector4 &color, float factor)
{
	color.x *= factor;
	color.y *= factor;
	color.z *= factor;
	color.w *= factor;
}

#endif
