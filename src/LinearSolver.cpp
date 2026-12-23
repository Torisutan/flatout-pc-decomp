// File name: inferred (functions 0x502d90..0x5030c0).
// Not written: 0x502f00 SolveLDLT, the loop between its two calls is inline assembly (sub ecx,2 / jb / cmp ecx,-2, paired fxch).
// The algorithm is the one of dFactorLDLT and dSolveLDLT of the Open Dynamics Engine, for matrices of at most 6 rows.
#include "LinearSolver.h"

// FUNCTION: FLATOUT 0x00502d90
// name: inferred - forward substitution, the diagonal of L is 1
void SolveL(const float *L, float *b, int n)
{
	for (int i = 1; i < n; i++)
	{
		const float *l = L + i * SOLVER_ROW;
		float *p = b;
		float sum = 0.0f;
		for (int j = i; j > 0; j--)
			sum += *l++ * *p++;
		*p -= sum;
	}
}

// FUNCTION: FLATOUT 0x00502e30
// name: inferred - backward substitution with the transposed matrix
void SolveLTransposed(const float *L, float *b, int n)
{
	const float *diagonal = L + (n - 1) * (SOLVER_ROW + 1);
	b += n - 1;
	for (int i = 1; i < n; i++)
	{
		const float *l = diagonal - i;
		float *p = b;
		float sum = 0.0f;
		for (int j = i; j > 0; j--)
		{
			sum += *l * *p;
			l -= SOLVER_ROW;
			p--;
		}
		*p -= sum;
	}
}

// FUNCTION: FLATOUT 0x00502f70
// name: inferred - forward substitution of one row in FactorLDLT, n is 0, 2 or 4
static void SolveRow(const float *L, float *b, int n)
{
	if (n >= 2)
	{
		float b1 = b[1] - L[SOLVER_ROW] * b[0];
		b[1] = b1;
		if (n == 4)
		{
			float b0 = b[0];
			float z2 = L[2 * SOLVER_ROW] * b0;
			float z3 = L[3 * SOLVER_ROW] * b0;
			z2 += L[2 * SOLVER_ROW + 1] * b1;
			float b2 = b[2] - z2;
			b[2] = b2;
			z3 += L[3 * SOLVER_ROW + 1] * b1;
			b[3] = b[3] - z3 - L[3 * SOLVER_ROW + 2] * b2;
		}
	}
}

// FUNCTION: FLATOUT 0x00502fd0
// name: inferred - forward substitution of two rows in FactorLDLT, n is 0, 2 or 4
static void SolveTwoRows(const float *L, float *b, int n)
{
	if (n >= 2)
	{
		float l = L[SOLVER_ROW];
		float b1 = b[1] - l * b[0];
		b[1] = b1;
		float c1 = b[SOLVER_ROW + 1] - l * b[SOLVER_ROW];
		b[SOLVER_ROW + 1] = c1;
		if (n == 4)
		{
			float l2 = L[2 * SOLVER_ROW];
			float b0 = b[0];
			float c0 = b[SOLVER_ROW];
			float l3 = L[3 * SOLVER_ROW];
			float zb2 = l2 * b0;
			float zc2 = l2 * c0;
			float zb3 = l3 * b0;
			float zc3 = l3 * c0;
			l2 = L[2 * SOLVER_ROW + 1];
			l3 = L[3 * SOLVER_ROW + 1];
			zb2 += l2 * b1;
			float b2 = b[2] - zb2;
			b[2] = b2;
			zc2 += l2 * c1;
			float c2 = b[SOLVER_ROW + 2] - zc2;
			b[SOLVER_ROW + 2] = c2;
			zb3 += l3 * b1;
			zc3 += l3 * c1;
			l3 = L[3 * SOLVER_ROW + 2];
			b[3] = b[3] - zb3 - l3 * b2;
			b[SOLVER_ROW + 3] = b[SOLVER_ROW + 3] - zc3 - l3 * c2;
		}
	}
}

// FUNCTION: FLATOUT 0x005030c0
// name: inferred - A = L D L^T two rows at a time, d receives 1 / D
void FactorLDLT(float *A, float *d, int n)
{
	if (n < 1)
		return;
	int i;
	for (i = 0; i <= n - 2; i += 2)
	{
		float *l = A + i * SOLVER_ROW;
		SolveTwoRows(A, l, i);
		float z11 = 0.0f;
		float z21 = 0.0f;
		float z22 = 0.0f;
		float *p = d;
		for (int j = i; j > 0; j--)
		{
			float p1 = l[0];
			float p2 = l[SOLVER_ROW];
			float dd = *p;
			float q1 = p1 * dd;
			float q2 = p2 * dd;
			l[0] = q1;
			l[SOLVER_ROW] = q2;
			z11 += p1 * q1;
			z21 += p2 * q1;
			z22 += p2 * q2;
			l++;
			p++;
		}
		z21 = l[SOLVER_ROW] - z21;
		z22 = l[SOLVER_ROW + 1] - z22;
		d[i] = 1.0f / (l[0] - z11);
		float q = z21 * d[i];
		d[i + 1] = 1.0f / (z22 - z21 * q);
		l[SOLVER_ROW] = q;
	}
	if (n & 1)
	{
		float *l = A + i * SOLVER_ROW;
		SolveRow(A, l, i);
		float z = 0.0f;
		float *p = d;
		for (int j = i; j > 0; j -= 2)
		{
			float p1 = l[0];
			float q1 = p1 * p[0];
			float p2 = l[1];
			float q2 = p2 * p[1];
			l[0] = q1;
			l[1] = q2;
			z += p1 * q1;
			z += p2 * q2;
			l += 2;
			p += 2;
		}
		d[i] = 1.0f / (l[0] - z);
	}
}
