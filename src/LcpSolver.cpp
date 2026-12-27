// File name: inferred, see LcpSolver.h.
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
#include <string.h>
#include <math.h>
#include "LcpSolver.h"
#include "Joint.h"
#include "LinearSolver.h"

// name: inferred - 0x4b6b70 swaps floats in integer registers; an inline function with references gives other addressing than the exe
#define SWAP_DWORDS(a, b) { int tmp = *(int *)&(a); *(int *)&(a) = *(int *)&(b); *(int *)&(b) = tmp; }

// FUNCTION: FLATOUT 0x004b6b70
// name: sdk - ODE 0.5 "swapProblem", swaps two rows and columns, i1 <= i2
// origin: ODE 0.5 ode/src/lcp.cpp swapProblem and swapRowsAndCols (without row pointers), changed: a member, rows of 8 floats, own code for
// the first three rows, elements are swapped one by one instead of memcpy, findex is always there, the states are bytes
void LcpSolver::SwapProblem(int i1, int i2)
{
	if (i1 == i2)
		return;
	if (i2 < 3)
	{
		switch (i1 | i2)
		{
		case 1:
			SWAP_DWORDS(m_A[0], m_A[SOLVER_ROW + 1]);
			SWAP_DWORDS(m_A[2 * SOLVER_ROW], m_A[2 * SOLVER_ROW + 1]);
			break;
		case 2:
			SWAP_DWORDS(m_A[2 * SOLVER_ROW + 1], m_A[SOLVER_ROW]);
			SWAP_DWORDS(m_A[0], m_A[2 * SOLVER_ROW + 2]);
			break;
		default:
			SWAP_DWORDS(m_A[SOLVER_ROW], m_A[2 * SOLVER_ROW]);
			SWAP_DWORDS(m_A[SOLVER_ROW + 1], m_A[2 * SOLVER_ROW + 2]);
			break;
		}
	}
	else
	{
		int i;
		for (i = 0; i < i1; i++)
			SWAP_DWORDS(m_A[i1 * SOLVER_ROW + i], m_A[i2 * SOLVER_ROW + i]);

		for (i = i1 + 1; i < i2; i++)
			SWAP_DWORDS(m_A[i2 * SOLVER_ROW + i], m_A[i * SOLVER_ROW + i1]);

		SWAP_DWORDS(m_A[i1 * SOLVER_ROW + i1], m_A[i2 * SOLVER_ROW + i2]);
		for (i = i2 + 1; i < m_n; i++)
			SWAP_DWORDS(m_A[i * SOLVER_ROW + i1], m_A[i * SOLVER_ROW + i2]);

	}
	SWAP_DWORDS(m_x[i1], m_x[i2]);
	SWAP_DWORDS(m_b[i1], m_b[i2]);
	SWAP_DWORDS(m_w[i1], m_w[i2]);
	SWAP_DWORDS(m_lo[i1], m_lo[i2]);
	SWAP_DWORDS(m_hi[i1], m_hi[i2]);
	SWAP_DWORDS(m_p[i1], m_p[i2]);
	bool state = m_state[i1];
	m_state[i1] = m_state[i2];
	m_state[i2] = state;
	SWAP_DWORDS(m_findex[i1], m_findex[i2]);
}

// FUNCTION: FLATOUT 0x004b6d30
// name: sdk - ODE 0.5 "dLCP::transfer_i_to_C", adds row i to the factorization, m_ell and m_Dell are those of the last solution
// origin: ODE 0.5 ode/src/lcp.cpp dLCP::transfer_i_to_C, changed: rows of 8 floats, own code for up to two rows
void LcpSolver::TransferToC(int i)
{
	switch (m_nC)
	{
	case 0:
		m_d[0] = 1.0f / m_A[i * SOLVER_ROW + i];
		break;
	case 1:
		m_L[SOLVER_ROW] = m_ell[0];
		m_d[1] = 1.0f / (m_A[i * SOLVER_ROW + i] - m_ell[0] * m_Dell[0]);
		break;
	case 2:
		m_L[2 * SOLVER_ROW] = m_ell[0];
		m_L[2 * SOLVER_ROW + 1] = m_ell[1];
		m_d[2] = 1.0f / (m_A[i * SOLVER_ROW + i] - (m_ell[0] * m_Dell[0] + m_ell[1] * m_Dell[1]));
		break;
	default:
		{
			float *l = m_L + m_nC * SOLVER_ROW;
			float sum = 0.0f;
			int j;
			for (j = 0; j < m_nC; j++)
				l[j] = m_ell[j];
			for (j = 0; j < m_nC; j++)
				sum += m_ell[j] * m_Dell[j];
			m_d[m_nC] = 1.0f / (m_A[i * SOLVER_ROW + i] - sum);
		}
		break;
	}
	SwapProblem(m_nC, i);
	m_C[m_nC] = m_nC;
	m_nC++;
}

// FUNCTION: FLATOUT 0x004b6e40
// name: sdk - ODE 0.5 "dLCP::transfer_i_from_N_to_C"
// origin: ODE 0.5 ode/src/lcp.cpp dLCP::transfer_i_from_N_to_C, changed: rows of 8 floats, scaling, copy and dot product in one loop
void LcpSolver::TransferFromNToC(int i)
{
	int nC = m_nC;
	if (nC > 0)
	{
		int j;
		const float *aptr = m_A + i * SOLVER_ROW;
		// evidence: copied as whole numbers, see 0x4b7100
		for (j = 0; j < m_nub; j++)
			*(int *)&m_Dell[j] = *(const int *)&aptr[j];
		for (j = m_nub; j < nC; j++)
			*(int *)&m_Dell[j] = *(const int *)&aptr[m_C[j]];
		SolveL(m_L, m_Dell, m_nC);
		float *l = m_L + m_nC * SOLVER_ROW;
		float sum = 0.0f;
		int n = m_nC;
		for (j = 0; j < n; j++)
		{
			float e = m_Dell[j] * m_d[j];
			m_ell[j] = e;
			l[j] = e;
			sum += e * m_Dell[j];
		}
		m_d[m_nC] = 1.0f / (m_A[i * SOLVER_ROW + i] - sum);
	}
	else
		m_d[0] = 1.0f / m_A[i * SOLVER_ROW + i];
	SwapProblem(m_nC, i);
	m_C[m_nC] = m_nC;
	m_nN--;
	m_nC++;
}

// FUNCTION: FLATOUT 0x004b7060
// name: sdk - ODE 0.5 "dLCP::transfer_i_from_C_to_N", takes row i out of the factorization
// origin: ODE 0.5 ode/src/lcp.cpp dLCP::transfer_i_from_C_to_N, changed: dLDLTRemove is a member
void LcpSolver::TransferFromCToN(int i)
{
	for (int j = 0; j < m_nC; j++)
	{
		if (m_C[j] == i)
		{
			RemoveRow(j);
			for (int k = 0; k < m_nC; k++)
			{
				if (m_C[k] == m_nC - 1)
				{
					m_C[k] = m_C[j];
					if (j < m_nC - 1)
						memmove(m_C + j, m_C + j + 1, (m_nC - j - 1) * sizeof(int));
					break;
				}
			}
			break;
		}
	}
	SwapProblem(i, m_nC - 1);
	m_nC--;
	m_nN++;
}

// FUNCTION: FLATOUT 0x004b7100
// name: inferred - solves with row i for the rows of C
// origin: ODE 0.5 ode/src/lcp.cpp dLCP::solve1, changed: only the first half, the rest is 0x4b71e0, the product with d in assembly, two at a time
// evidence: inline assembly - the count and three pointers are stored in the frame and read back at once, the FPU code is ordered by hand, the same as in 0x502f00
void LcpSolver::SolveRow(int i)
{
	if (m_nC > 0)
	{
		int j;
		const float *aptr = m_A + i * SOLVER_ROW;
		// evidence: copied as whole numbers, here and in 0x4b71e0 - the exe takes one value per step in loops that only copy, and unrolls loops with products
		for (j = 0; j < m_nub; j++)
			*(int *)&m_Dell[j] = *(const int *)&aptr[j];
		for (j = m_nub; j < m_nC; j++)
			*(int *)&m_Dell[j] = *(const int *)&aptr[m_C[j]];
		SolveL(m_L, m_Dell, m_nC);
		int n = m_nC;
		const float *d = m_d;
		const float *Dell = m_Dell;
		float *ell = m_ell;
		__asm
		{
			mov ecx, n
			mov eax, Dell
			mov ebx, d
			xor esi, esi
			mov edx, ell
			sub ecx, 2
			jb last
		nextPair:
			fld dword ptr [eax + esi]
			fmul dword ptr [ebx + esi]
			fld dword ptr [eax + esi + 4]
			fmul dword ptr [ebx + esi + 4]
			fxch st(1)
			fstp dword ptr [edx + esi]
			fstp dword ptr [edx + esi + 4]
			add esi, 8
			sub ecx, 2
			jae nextPair
		last:
			cmp ecx, -2
			je done
			fld dword ptr [eax + esi]
			fmul dword ptr [ebx + esi]
			fstp dword ptr [edx + esi]
		done:
		}
	}
}

// FUNCTION: FLATOUT 0x004b71e0
// name: inferred - the rest of dLCP::solve1 together with the changes of w in N and in row i.
// origin: ODE 0.5 ode/src/lcp.cpp dLCP::solve1, changed: also computes the changes of w, own code for no, one and two rows in C, the products in assembly
void LcpSolver::Unk4b71e0(float *deltaX, int i, int direction)
{
	// evidence: values that are only copied are copied as whole numbers, see 0x4b7100. The sign is turned as a whole number as well (0x4b7405)
	int j;
	const float *row = m_A + i * SOLVER_ROW;
	float *deltaW;
	const float *aptr;
	switch (m_nC)
	{
	case 0:
		aptr = m_A + (i * SOLVER_ROW + m_nC);
		deltaW = m_deltaW + m_nC;
		if (direction > 0)
		{
			for (j = 0; j < m_nN; j++)
				*(int *)&deltaW[j] = *(const int *)&aptr[j];
			m_deltaW[i] = m_A[i * SOLVER_ROW + i];
		}
		else
		{
			for (j = 0; j < m_nN; j++)
				SetNegative(deltaW[j], aptr[j]);
			SetNegative(m_deltaW[i], m_A[i * SOLVER_ROW + i]);
		}
		break;
	case 1:
		m_Dell[0] = row[m_C[0]];
		m_ell[0] = m_Dell[0] * m_d[0];
		aptr = m_A + (i * SOLVER_ROW + m_nC);
		deltaW = m_deltaW + m_nC;
		if (direction > 0)
		{
			deltaX[m_C[0]] = -m_ell[0];
			for (j = 0; j < m_nN; j++)
				deltaW[j] = m_A[(j + 1) * SOLVER_ROW] * m_deltaX[0] + aptr[j];
			m_deltaW[i] = row[0] * m_deltaX[0] + m_A[i * SOLVER_ROW + i];
		}
		else
		{
			deltaX[m_C[0]] = m_ell[0];
			for (j = 0; j < m_nN; j++)
				deltaW[j] = m_A[(j + 1) * SOLVER_ROW] * m_deltaX[0] - aptr[j];
			m_deltaW[i] = row[0] * m_deltaX[0] - m_A[i * SOLVER_ROW + i];
		}
		break;
	case 2:
		m_Dell[0] = row[m_C[0]];
		m_Dell[1] = row[m_C[1]];
		m_Dell[1] -= m_L[SOLVER_ROW] * m_Dell[0];
		m_tmp[0] = m_ell[0] = m_Dell[0] * m_d[0];
		m_tmp[1] = m_ell[1] = m_Dell[1] * m_d[1];
		// The exe takes the product from the second value (0x4b76d3), not from the first one as the solution would need. The rows of A below start one too
		// early, and for a positive direction the second product is missing (0x4b7770). Kept, because the physics of the exe runs with it
		m_tmp[1] -= m_L[SOLVER_ROW] * m_tmp[1];
		aptr = m_A + (i * SOLVER_ROW + m_nC);
		deltaW = m_deltaW + m_nC;
		if (direction > 0)
		{
			SetNegative(deltaX[m_C[0]], m_tmp[0]);
			SetNegative(deltaX[m_C[1]], m_tmp[1]);
			for (j = 0; j < m_nN; j++)
				deltaW[j] = m_A[(j + 1) * SOLVER_ROW] * m_deltaX[0] + aptr[j];
			m_deltaW[i] = row[0] * m_deltaX[0] + row[1] * m_deltaX[1] + m_A[i * SOLVER_ROW + i];
		}
		else
		{
			deltaX[m_C[0]] = m_tmp[0];
			deltaX[m_C[1]] = m_tmp[1];
			for (j = 0; j < m_nN; j++)
				deltaW[j] = m_A[(j + 1) * SOLVER_ROW] * m_deltaX[0] + m_A[(j + 1) * SOLVER_ROW + 1] * m_deltaX[1] - aptr[j];
			m_deltaW[i] = row[0] * m_deltaX[0] + row[1] * m_deltaX[1] - m_A[i * SOLVER_ROW + i];
		}
		break;
	default:
	{
		int nC = m_nC;
		const int *C = m_C;
		float *ell = m_ell;
		float *Dell = m_Dell;
		const float *d = m_d;
		int nN = m_nN;
		for (j = 0; j < m_nub; j++)
			*(int *)&Dell[j] = *(const int *)&row[j];
		for (j = m_nub; j < nC; j++)
			*(int *)&Dell[j] = *(const int *)&row[C[j]];
		SolveL(m_L, Dell, nC);
		for (j = 0; j < nC; j++)
			m_tmp[j] = ell[j] = Dell[j] * d[j];
		SolveLTransposed(m_L, m_tmp, nC);
		aptr = m_A + (i * SOLVER_ROW + nC);
		deltaW = m_deltaW + nC;
		if (direction > 0)
		{
			for (j = 0; j < nC; j++)
				SetNegative(deltaX[C[j]], m_tmp[j]);
			for (j = 0; j < nN; j++)
			{
				deltaW[j] = GetDotProduct(m_A + (nC + j) * SOLVER_ROW, m_deltaX, nC) + aptr[j];
			}
			m_deltaW[i] = GetDotProduct(row, m_deltaX, nC) + m_A[i * SOLVER_ROW + i];
		}
		else
		{
			for (j = 0; j < nC; j++)
				*(int *)&deltaX[C[j]] = *(const int *)&m_tmp[j];
			for (j = 0; j < nN; j++)
			{
				deltaW[j] = GetDotProduct(m_A + (nC + j) * SOLVER_ROW, m_deltaX, nC) - aptr[j];
			}
			m_deltaW[i] = GetDotProduct(row, m_deltaX, nC) - m_A[i * SOLVER_ROW + i];
		}
		break;
	}
	}
}

// FUNCTION: FLATOUT 0x004b7c00
// name: sdk - ODE 0.5 "dSolveLCP", false when no step was possible, the rest of x and w is 0 then
// origin: ODE 0.5 ode/src/lcp.cpp dSolveLCP, changed: rows of 8 floats, the arrays lie in one buffer, the class is filled here, limits are compared as
// whole numbers, at most 2 * n steps for a row. The original counts all steps without using the number
bool LcpSolver::Solve(int n, int nub, float *A, float *x, float *b, float *w, float *lo, float *hi, int *findex, float *buffer)
{
	bool solved = true;
	int i;
	int k;
	float *L = buffer;
	float *d = L + SOLVER_ROW * SOLVER_ROW;
	float *deltaX = d + SOLVER_ROW;
	float *deltaW = deltaX + SOLVER_ROW;
	float *Dell = deltaW + SOLVER_ROW;
	float *ell = Dell + SOLVER_ROW;
	int *p = (int *)(ell + SOLVER_ROW);
	int *C = p + SOLVER_ROW;
	m_L = L;
	m_d = d;
	m_deltaX = deltaX;
	m_deltaW = deltaW;
	m_Dell = Dell;
	m_ell = ell;
	m_p = p;
	m_C = C;
	float *tmp = (float *)(C + SOLVER_ROW);
	m_unk48 = tmp;
	m_unk4C = tmp + SOLVER_ROW;
	m_unk50 = m_unk4C + SOLVER_ROW;
	bool *state = (bool *)(m_unk50 + SOLVER_ROW);
	m_state = state;
	if (nub >= n)
	{
		FactorLDLT(A, w, n);
		SolveLDLT(A, w, b, n);
		for (k = 0; k < SOLVER_ROW; k++)
			x[k] = b[k];
		memset(w, 0, SOLVER_ROW * sizeof(float));
		return true;
	}

	m_n = n;
	m_nub = nub;
	m_nC = 0;
	m_nN = 0;
	m_A = A;
	m_b = b;
	m_lo = lo;
	m_hi = hi;
	m_w = w;
	m_findex = findex;
	m_tmp = deltaW;
	m_x = x;
	memset(x, 0, SOLVER_ROW * sizeof(float));
	for (k = 0; k < n; k++)
		p[k] = k;
	if (nub > 0)
	{
		for (k = 0; k < m_nub; k++)
			memcpy(L + k * SOLVER_ROW, A + k * SOLVER_ROW, (k + 1) * sizeof(float));
		FactorLDLT(L, d, nub);
		for (k = 0; k < m_nub; k++)
		{
			x[k] = b[k];
			w[k] = 0.0f;
			C[k] = k;
		}
		SolveLDLT(L, d, x, nub);
		m_nC = m_nub;
	}

	bool hitFriction = false;
	for (i = m_nub; i < m_n; i++)
	{
		if (!hitFriction && findex[i] >= 0)
		{
			for (k = 0; k < m_n; k++)
				deltaW[p[k]] = x[k];
			for (k = i; k < m_n; k++)
			{
				float limit = deltaW[findex[k]];
				if (limit == 0.0f)
				{
					hi[k] = 0.0f;
					lo[k] = 0.0f;
				}
				else
				{
					hi[k] = fabsf(hi[k] * limit);
					lo[k] = -hi[k];
				}
			}
			hitFriction = true;
		}

		float sum = 0.0f;
		int count = m_nC + m_nN;
		for (k = 0; k < count; k++)
			sum += A[i * SOLVER_ROW + k] * x[k];
		w[i] = sum - m_b[i];
		if (IsZero(lo[i]) && !IsBelowZero(w[i]))
		{
			m_nN++;
			state[i] = false;
		}
		else if (IsZero(hi[i]) && !IsAboveZero(w[i]))
		{
			m_nN++;
			state[i] = true;
		}
		else if (IsZero(w[i]))
		{
			SolveRow(i);
			TransferToC(i);
		}
		else
		{
			int numSteps = 0;
			int command;
			do
			{
				numSteps++;
				int direction;
				float sign;
				if (!IsAboveZero(w[i]))
				{
					direction = 1;
					sign = 1.0f;
				}
				else
				{
					direction = -1;
					sign = -1.0f;
				}
				Unk4b71e0(deltaX, i, direction);

				command = 1;
				int si = 0;
				float s = -w[i] / deltaW[i];
				if (direction > 0)
				{
					if (!IsInfinite(hi[i]))
					{
						float step = hi[i] - x[i];
						if (step < s)
						{
							command = 3;
							s = step;
						}
					}
				}
				else if (lo[i] > g_minusInfinity.m_value)
				{
					float step = x[i] - lo[i];
					if (step < s)
					{
						command = 2;
						s = step;
					}
				}

				for (k = 0; k < m_nN; k++)
				{
					int row = m_nC + k;
					if (AreZero(lo[row], hi[row]))
						continue;
					if ((!state[row] && IsBelowZero(deltaW[row]) && s * deltaW[row] < -w[row])
						|| (state[row] && IsAboveZero(deltaW[row]) && s * deltaW[row] > -w[row]))
					{
						command = 4;
						si = row;
						s = -w[row] / deltaW[row];
					}
				}
				for (k = m_nub; k < m_nC; k++)
				{
					if (IsBelowZero(deltaX[k]) && lo[k] > g_minusInfinity.m_value)
					{
						float step = lo[k] - x[k];
						if (step > s * deltaX[k])
						{
							command = 5;
							si = k;
							s = step / deltaX[k];
						}
					}
					else if (IsAboveZero(deltaX[k]) && hi[k] < g_infinity.m_value)
					{
						float step = hi[k] - x[k];
						if (step < s * deltaX[k])
						{
							command = 6;
							si = k;
							s = step / deltaX[k];
						}
					}
				}

				if (s <= 0.0f || numSteps > m_n * 2)
				{
					if (i < m_n - 1)
					{
						memset(x + i, 0, (m_n - i) * sizeof(float));
						memset(w + i, 0, (m_n - i) * sizeof(float));
					}
					solved = false;
					break;
				}

				int number = m_nC;
				for (k = 0; k < number; k++)
					x[k] += s * deltaX[k];
				x[i] += s * sign;
				number = m_nN;
				for (k = 0; k < number; k++)
					w[m_nC + k] += s * deltaW[m_nC + k];
				w[i] += s * deltaW[i];

				switch (command)
				{
				case 1:
					w[i] = 0.0f;
					TransferToC(i);
					break;
				case 2:
					x[i] = lo[i];
					state[i] = false;
					m_nN++;
					break;
				case 3:
					x[i] = hi[i];
					state[i] = true;
					m_nN++;
					break;
				case 4:
					w[si] = 0.0f;
					TransferFromNToC(si);
					break;
				case 5:
					x[si] = lo[si];
					state[si] = false;
					TransferFromCToN(si);
					break;
				case 6:
					x[si] = hi[si];
					state[si] = true;
					TransferFromCToN(si);
					break;
				default:
					__assume(0);	// evidence: 0x4b83e4 jumps through the table without a check
				}
			} while (command > 3);
			if (!solved)
				break;
		}
	}

	for (k = 0; k < SOLVER_ROW; k++)
		tmp[k] = x[k];
	for (k = 0; k < m_n; k++)
		x[p[k]] = tmp[k];
	return solved;
}

// FUNCTION: FLATOUT 0x004b85f0
// name: inferred - takes a row out of the factorization of the rows in C
// origin: ODE 0.5 ode/src/matrix.cpp dLDLTRemove and dRemoveRowCol, changed: member with the row alone, rows of 8 floats, the work space lies in the buffer
// of the solver, the dot product in assembly
void LcpSolver::RemoveRow(int r)
{
	int n = m_nC;
	int i;
	if (r == n - 1)
		return;
	if (r == 0)
	{
		for (i = 0; i < n; i++)
			m_unk48[i] = -GetElement(m_A, m_C[i], m_C[0]);
		m_unk48[0] += 1.0f;
		LDLTAddTL(m_L, m_d, m_unk48, n, m_unk4C);
	}
	else
	{
		float *l = m_L + r * SOLVER_ROW;
		float *diagonal = l + r;
		for (i = 0; i < r; i++)
			m_unk4C[i] = l[i] / m_d[i];
		for (i = 0; i < n - r; i++)
		{
			m_unk48[i] = GetDotProduct(l, m_unk4C, r) - GetElement(m_A, m_C[r + i], m_C[r]);
			l += SOLVER_ROW;
		}
		m_unk48[0] += 1.0f;
		LDLTAddTL(diagonal, m_d + r, m_unk48, n - r, m_unk4C);
	}
	if (r < n - 1)
	{
		if (r > 0)
		{
			for (i = 0; i < r; i++)
				memmove(m_L + i * SOLVER_ROW + r, m_L + i * SOLVER_ROW + r + 1, (n - r - 1) * sizeof(float));
			for (i = r; i < n - 1; i++)
				memcpy(m_L + i * SOLVER_ROW, m_L + i * SOLVER_ROW + SOLVER_ROW, r * sizeof(float));
		}
		for (i = r; i < n - 1; i++)
			memcpy(m_L + i * SOLVER_ROW + r, m_L + (i + 1) * SOLVER_ROW + r + 1, (n - r - 1) * sizeof(float));
		memmove(m_d + r, m_d + r + 1, (n - r - 1) * sizeof(float));
	}
}
