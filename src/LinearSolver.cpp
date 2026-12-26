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

// FUNCTION: FLATOUT 0x00502f00
// name: sdk - ODE 0.5 "dSolveLDLT"
// origin: ODE 0.5 ode/src/matrix.cpp dSolveLDLT, changed: rows of 8 floats, the product with d in assembly, two at a time
// evidence: inline assembly - n and b are read from the frame again although registers hold them, a frame that nothing else needs, the FPU code is ordered by hand
void SolveLDLT(const float *L, const float *d, float *b, int n)
{
	SolveL(L, b, n);
	__asm
	{
		mov ecx, n
		mov eax, b
		mov edx, d
		xor esi, esi
		sub ecx, 2
		jb last
	nextPair:
		fld dword ptr [eax + esi]
		fmul dword ptr [edx + esi]
		fld dword ptr [eax + esi + 4]
		fmul dword ptr [edx + esi + 4]
		fxch st(1)
		fstp dword ptr [eax + esi]
		fstp dword ptr [eax + esi + 4]
		add esi, 8
		sub ecx, 2
		jae nextPair
	last:
		cmp ecx, -2
		je done
		fld dword ptr [eax + esi]
		fmul dword ptr [edx + esi]
		fstp dword ptr [eax + esi]
	done:
	}
	SolveLTransposed(L, b, n);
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
