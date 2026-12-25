// Step of the bodies that are connected with each other.
// File name: inferred (functions 0x4b6000..0x4b6b62).
#ifndef ISLANDSTEP_H
#define ISLANDSTEP_H

#include "VectorMath.h"

// name: inferred - expanded six times in 0x4b6000
inline void ScaleRow(float *result, const float *row, float factor)
{
	result[0] = factor * row[0];
	result[1] = factor * row[1];
	result[2] = factor * row[2];
}

enum
{
	MAX_JOINT_ROWS = 6	// name: inferred - rows of one joint, 0x4b6250 makes room for as many
};

// name: inferred - expanded four times in 0x4b6250, only the first three floats
inline float GetLengthSquared(const Vector4 &v)
{
	return v.x * v.x + v.y * v.y + v.z * v.z;
}

// name: inferred - expanded twice in 0x4b6250
inline float GetSquare(float value)
{
	return value * value;
}

void GetWorldInertia(const Vector3 &inertia, const Vector3 &inverseInertia, const Matrix &matrix, Matrix &world, Matrix &inverseWorld);	// 0x004b6000
void AddGyroTorque(Vector3 &torque, const Vector3 &angularSpeed, const Matrix &inertia);	// 0x004b60d0
void MultiplyInverseMass(Vector4 *&result, const Vector4 *&J, int rows, float inverseMass, const Matrix &inverseInertia);	// 0x004b6190

#endif
