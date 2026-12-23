// File name: inferred (0x4b5590..0x4b6b62 step the bodies and joints of the world).
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
// Not written: 0x4b6250, the step of one joint, its products of matrices and vectors are inline assembly in the original.
#include "VectorMath.h"
#include "WorldStep.h"

// FUNCTION: FLATOUT 0x004b5590
// name: sdk - ODE 0.5 "Multiply2_sym_p8p", A = B * C transposed, the result is symmetric, columns 3 and 7 are zero
// origin: ODE 0.5 ode/src/stepfast.cpp Multiply2_sym_p8p, changed: rows of A have 8 floats
void Multiply2Sym(float *A, const float *B, const float *C, int p)
{
	const float *bb = B;
	for (int i = 0; i < p; i++)
	{
		float *ad = A;
		float *aa = A;
		const float *cc = C;
		for (int j = i; j < p; j++)
		{
			float sum = bb[0] * cc[0];
			sum += bb[1] * cc[1];
			sum += bb[2] * cc[2];
			sum += bb[4] * cc[4];
			sum += bb[5] * cc[5];
			sum += bb[6] * cc[6];
			*(aa++) = *ad = sum;
			ad += 8;
			cc += 8;
		}
		bb += 8;
		A += 8 + 1;
		C += 8;
	}
}

// FUNCTION: FLATOUT 0x004b5740
// name: sdk - ODE 0.5 "MultiplyAdd2_sym_p8p", A += B * C transposed
// origin: ODE 0.5 ode/src/stepfast.cpp MultiplyAdd2_sym_p8p, changed: rows of A have 8 floats
void MultiplyAdd2Sym(float *A, const float *B, const float *C, int p)
{
	const float *bb = B;
	for (int i = 0; i < p; i++)
	{
		float *ad = A;
		float *aa = A;
		const float *cc = C;
		for (int j = i; j < p; j++)
		{
			float sum = bb[0] * cc[0];
			sum += bb[1] * cc[1];
			sum += bb[2] * cc[2];
			sum += bb[4] * cc[4];
			sum += bb[5] * cc[5];
			sum += bb[6] * cc[6];
			*(aa++) += sum;
			*ad += sum;
			ad += 8;
			cc += 8;
		}
		bb += 8;
		A += 8 + 1;
		C += 8;
	}
}

// FUNCTION: FLATOUT 0x004b5910
// name: inferred - right side for a joint with one body: rhs = c * k - J * v
// origin: ODE 0.5 ode/src/stepfast.cpp Multiply0_p81, changed: subtracts the product from the scaled vector c
void GetRightSide(float *rhs, const float *J, const float *v, const float *c, float k, int m)
{
	for (int i = 0; i < m; i++)
	{
		float sum = c[i] * k;
		sum -= J[0] * v[0];
		sum -= J[1] * v[1];
		sum -= J[2] * v[2];
		sum -= J[4] * v[4];
		sum -= J[5] * v[5];
		sum -= J[6] * v[6];
		rhs[i] = sum;
		J += 8;
	}
}

// FUNCTION: FLATOUT 0x004b5aa0
// name: inferred - right side for a joint with two bodies: rhs = c * k - J1 * v1 - J2 * v2
// origin: ODE 0.5 ode/src/stepfast.cpp Multiply0_p81, changed: subtracts the products for both bodies from the scaled vector c
void GetRightSide(float *rhs, const float *J1, const float *J2, const float *v, const float *c, float k, int m)
{
	const float *v2 = v + 8;
	for (int i = 0; i < m; i++)
	{
		float sum = c[i] * k;
		sum -= J1[0] * v[0];
		sum -= J1[1] * v[1];
		sum -= J1[2] * v[2];
		sum -= J1[4] * v[4];
		sum -= J1[5] * v[5];
		sum -= J1[6] * v[6];
		sum -= J2[0] * v2[0];
		sum -= J2[1] * v2[1];
		sum -= J2[2] * v2[2];
		sum -= J2[4] * v2[4];
		sum -= J2[5] * v2[5];
		sum -= J2[6] * v2[6];
		rhs[i] = sum;
		J1 += 8;
		J2 += 8;
	}
}

// FUNCTION: FLATOUT 0x004b5d40
// name: sdk - ODE 0.5 "Multiply1_8q1", A = B transposed * C
// origin: ODE 0.5 ode/src/stepfast.cpp Multiply1_8q1, changed: three sums in one loop, the fourth and eighth element become 0
void Multiply1(Vector4 *A, const Vector4 *B, const float *C, int q)
{
	int k;
	Vector4 sum;
	sum.x = sum.y = sum.z = 0.0f;
	for (k = 0; k < q; k++)
	{
		float c = C[k];
		const Vector4 &v = B[k * 2];
		sum.x += v.x * c;
		sum.y += v.y * c;
		sum.z += v.z * c;
	}
	A[0].x = sum.x;
	A[0].y = sum.y;
	A[0].z = sum.z;
	A[0].w = 0.0f;
	sum.x = sum.y = sum.z = 0.0f;
	for (k = 0; k < q; k++)
	{
		float c = C[k];
		const Vector4 &v = B[k * 2 + 1];
		sum.x += v.x * c;
		sum.y += v.y * c;
		sum.z += v.z * c;
	}
	A[1].x = sum.x;
	A[1].y = sum.y;
	A[1].z = sum.z;
	A[1].w = 0.0f;
}
