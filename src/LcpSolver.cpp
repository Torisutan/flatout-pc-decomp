// File name: inferred, see LcpSolver.h.
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
// Not written: 0x4b7100 and 0x4b71e0 (solve1), 0x4b7c00 (dSolveLCP) and 0x4b85f0 (dLDLTRemove), their products of vectors are inline
// assembly in the original.
#include <string.h>
#include "LcpSolver.h"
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
	if (m_nC > 0)
	{
		int j;
		const float *aptr = m_A + i * SOLVER_ROW;
		for (j = 0; j < m_nub; j++)
			m_Dell[j] = aptr[j];
		for (j = m_nub; j < m_nC; j++)
			m_Dell[j] = aptr[m_C[j]];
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
