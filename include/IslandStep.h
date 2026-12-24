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

void GetWorldInertia(const Vector3 &inertia, const Vector3 &inverseInertia, const Matrix &matrix, Matrix &world, Matrix &inverseWorld);	// 0x004b6000
void AddGyroTorque(Vector3 &torque, const Vector3 &angularSpeed, const Matrix &inertia);	// 0x004b60d0
void MultiplyTransposed(Matrix &result, const Matrix &a, const Matrix &b);	// 0x00502680, name: inferred - the first matrix is turned round

#endif
