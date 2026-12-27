// File name: inferred (functions 0x502d90..0x5030c0).
// The algorithm is the one of dFactorLDLT and dSolveLDLT of the Open Dynamics Engine, for matrices of at most 6 rows.
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
#include "LinearSolver.h"

// FUNCTION: FLATOUT 0x005028f0
// name: sdk - ODE 0.5 "dLDLTAddTL", brings the factors L and d up to date after a change of the first row and column
// origin: ODE 0.5 ode/src/matrix.cpp dLDLTAddTL, changed: rows of 8 floats, the caller gives the work space W for both vectors, the first
// step scales a in the same loop, the second reads d, k1 and k2 first, both walk along the rows with pointers.
// The second division of dee and gamma2 in front of the loops stand in ODE too, although nothing reads them
void LDLTAddTL(float *L, float *d, const float *a, int n, float *W)
{
	if (n < 2)
		return;
	int j, p;
	float *W1, *W2, W11, W21, alpha1, alpha2, alphanew, gamma1, gamma2, k1, k2, Wp, ell, dee;
	W1 = W;
	W2 = W + SOLVER_ROW;
	W1[0] = 0.0f;
	W2[0] = 0.0f;
	W11 = (0.5f * a[0] + 1.0f) * 0.707106781f;
	W21 = (0.5f * a[0] - 1.0f) * 0.707106781f;
	alpha1 = 1.0f;
	alpha2 = 1.0f;
	dee = d[0];
	alphanew = alpha1 + (W11 * W11) * dee;
	dee /= alphanew;
	gamma1 = W11 * dee;
	dee *= alpha1;
	alpha1 = alphanew;
	alphanew = alpha2 - (W21 * W21) * dee;
	dee /= alphanew;
	gamma2 = W21 * dee;
	alpha2 = alphanew;
	k1 = 1.0f - W21 * gamma1;
	k2 = W21 * gamma1 * W11 - W21;
	float *row = L + SOLVER_ROW;
	for (p = 1; p < n; p++)
	{
		Wp = a[p] * 0.707106781f;
		ell = *row;
		row += SOLVER_ROW;
		W1[p] = Wp - W11 * ell;
		W2[p] = k1 * Wp + k2 * ell;
	}
	row = L + 2 * SOLVER_ROW;
	for (j = 1; j < n; j++)
	{
		dee = d[j];
		k1 = W1[j];
		k2 = W2[j];
		alphanew = alpha1 + k1 * k1 * dee;
		dee /= alphanew;
		gamma1 = k1 * dee;
		dee *= alpha1;
		alpha1 = alphanew;
		alphanew = alpha2 - k2 * k2 * dee;
		dee /= alphanew;
		gamma2 = k2 * dee;
		dee *= alpha2;
		d[j] = dee;
		alpha2 = alphanew;
		float *l = row + j;
		for (p = j + 1; p < n; p++)
		{
			ell = *l;
			Wp = W1[p] - k1 * ell;
			ell += gamma1 * Wp;
			W1[p] = Wp;
			Wp = W2[p] - k2 * ell;
			ell -= gamma2 * Wp;
			W2[p] = Wp;
			*l = ell;
			l += SOLVER_ROW;
		}
		row += SOLVER_ROW;
	}
}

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
// origin: ODE 0.5 ode/src/fastldlt.c dSolveL1_1, changed: rows of 8 floats, n is at most 4, so no loops
static void SolveRow(const float *L, float *b, int n)
{
	float z11, z21, p1, p2, q1, m11, m21;
	if (n >= 2)
	{
		z21 = b[1] - L[SOLVER_ROW] * b[0];
		b[1] = z21;
		if (n == 4)
		{
			p1 = L[2 * SOLVER_ROW];
			q1 = b[0];
			m11 = p1 * q1;
			p2 = L[3 * SOLVER_ROW];
			m21 = p2 * q1;
			z11 = m11;
			z21 = m21;
			p1 = L[2 * SOLVER_ROW + 1];
			q1 = b[1];
			m11 = p1 * q1;
			p2 = L[3 * SOLVER_ROW + 1];
			m21 = p2 * q1;
			z11 += m11;
			z21 += m21;
			z11 = b[2] - z11;
			b[2] = z11;
			p1 = L[3 * SOLVER_ROW + 2];
			z21 = b[3] - z21 - p1 * z11;
			b[3] = z21;
		}
	}
}

// FUNCTION: FLATOUT 0x00502fd0
// name: inferred - forward substitution of two rows in FactorLDLT, n is 0, 2 or 4
// origin: ODE 0.5 ode/src/fastldlt.c dSolveL1_2, changed: rows of 8 floats, n is at most 4, so no loops
static void SolveTwoRows(const float *L, float *b, int n)
{
	float z11, z12, z21, z22, p1, p2, q1, q2, m11, m12, m21, m22;
	if (n >= 2)
	{
		p1 = L[SOLVER_ROW];
		z21 = b[1] - p1 * b[0];
		b[1] = z21;
		z22 = b[SOLVER_ROW + 1] - p1 * b[SOLVER_ROW];
		b[SOLVER_ROW + 1] = z22;
		if (n == 4)
		{
			p1 = L[2 * SOLVER_ROW];
			q1 = b[0];
			m11 = p1 * q1;
			q2 = b[SOLVER_ROW];
			m12 = p1 * q2;
			p2 = L[3 * SOLVER_ROW];
			m21 = p2 * q1;
			m22 = p2 * q2;
			z11 = m11;
			z12 = m12;
			z21 = m21;
			z22 = m22;
			p1 = L[2 * SOLVER_ROW + 1];
			q1 = b[1];
			m11 = p1 * q1;
			q2 = b[SOLVER_ROW + 1];
			m12 = p1 * q2;
			p2 = L[3 * SOLVER_ROW + 1];
			m21 = p2 * q1;
			m22 = p2 * q2;
			z11 += m11;
			z12 += m12;
			z21 += m21;
			z22 += m22;
			z11 = b[2] - z11;
			b[2] = z11;
			z12 = b[SOLVER_ROW + 2] - z12;
			b[SOLVER_ROW + 2] = z12;
			p1 = L[3 * SOLVER_ROW + 2];
			z21 = b[3] - z21 - p1 * z11;
			b[3] = z21;
			z22 = b[SOLVER_ROW + 3] - z22 - p1 * z12;
			b[SOLVER_ROW + 3] = z22;
		}
	}
}

// FUNCTION: FLATOUT 0x005030c0
// name: inferred - A = L D L^T two rows at a time, d receives 1 / D
// origin: ODE 0.5 ode/src/fastldlt.c dFactorLDLT, changed: rows of 8 floats, at most 6 rows, so the scaling is one plain loop
void FactorLDLT(float *A, float *d, int n)
{
	if (n < 1)
		return;
	int i;
	float dd, p1, p2, q1, q2, z11, m11, z21, m21, z22, m22;
	for (i = 0; i <= n - 2; i += 2)
	{
		float *l = A + i * SOLVER_ROW;
		SolveTwoRows(A, l, i);
		z11 = 0.0f;
		z21 = 0.0f;
		z22 = 0.0f;
		float *p = d;
		for (int j = i; j > 0; j--)
		{
			p1 = l[0];
			p2 = l[SOLVER_ROW];
			dd = p[0];
			q1 = p1 * dd;
			q2 = p2 * dd;
			l[0] = q1;
			l[SOLVER_ROW] = q2;
			m11 = p1 * q1;
			m21 = p2 * q1;
			m22 = p2 * q2;
			z11 += m11;
			z21 += m21;
			z22 += m22;
			l++;
			p++;
		}
		z11 = l[0] - z11;
		z21 = l[SOLVER_ROW] - z21;
		z22 = l[SOLVER_ROW + 1] - z22;
		p = d + i;
		p[0] = 1.0f / z11;
		q1 = z21;
		q2 = q1 * p[0];
		z21 = q2;
		p[1] = 1.0f / (z22 - q1 * q2);
		l[SOLVER_ROW] = z21;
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
