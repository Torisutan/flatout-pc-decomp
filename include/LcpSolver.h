// Solver for the bounded linear problem of the joints, at most 8 rows.
// File name: inferred (functions 0x4b6b70..0x4b8a08).
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
#ifndef LCPSOLVER_H
#define LCPSOLVER_H

#include "LinearSolver.h"

// name: inferred - element of a symmetric matrix that is only filled below the diagonal, macro GETA of ODE 0.5, expanded in 0x4b85f0
inline float GetElement(const float *A, int i, int j)
{
	int row = i > j ? i : j;
	int column = i < j ? i : j;
	return A[row * SOLVER_ROW + column];
}

// name: inferred - stores the turned sign as a whole number, 0x4b7405 to 0x4b7bea in 0x4b71e0 never load the value into the FPU
inline void SetNegative(float &result, const float &value) { *(int *)&result = *(const int *)&value ^ 0x80000000; }

// name: inferred - these four look at the bits of a float as a whole number, expanded in 0x4b7c00
inline bool IsZero(const float &value) { return (*(const int *)&value & 0x7FFFFFFF) == 0; }
// name: inferred - both at once, 0x4b8178 joins the bits of the two limits with or
inline bool AreZero(const float &a, const float &b) { return ((*(const int *)&a | *(const int *)&b) & 0x7FFFFFFF) == 0; }
inline bool IsBelowZero(const float &value) { return *(const unsigned int *)&value > 0x80000000; }
inline bool IsAboveZero(const float &value) { return *(const int *)&value > 0; }
inline bool IsInfinite(const float &value) { return *(const int *)&value >= 0x7F800000; }

// name: inferred - the sum of the products of two rows, two at a time. Expanded four times in 0x4b71e0 and once in 0x4b85f0
// evidence: inline assembly - the same instructions in the same registers at the five places of 0x004b71e0 and 0x004b85f0, an odd count jumps into the loop, the jump back uses the flags of the count from in front of the last faddp, and the pointers are stored in the frame and read back at once
__forceinline float GetDotProduct(const float *a, const float *b, int count)
{
	float sum;
	__asm
	{
		mov edx, count
		mov sum, 0
		test edx, edx
		je done
		xor ebx, ebx
		mov eax, a
		mov ecx, b
		test edx, 1
		jne odd
		fld sum
		jmp nextPair
	odd:
		fld dword ptr [eax + ebx]
		fmul dword ptr [ecx + ebx]
		add ebx, 4
		dec edx
		je store
	nextPair:
		fld dword ptr [eax + ebx]
		fmul dword ptr [ecx + ebx]
		fld dword ptr [eax + ebx + 4]
		fmul dword ptr [ecx + ebx + 4]
		fxch st(1)
		faddp st(2), st
		add ebx, 8
		sub edx, 2
		faddp st(1), st
		jne nextPair
	store:
		fstp sum
	done:
	}
	return sum;
}

// name: inferred - does the job of dLCP of ODE 0.5: A x = b + w with lo <= x <= hi, the rows are sorted into the sets C (solved) and N (at a limit).
// 0x4b7c00 fills the members, every array lies in a buffer of its caller.
class LcpSolver
{
public:
	void SwapProblem(int i1, int i2);	// 0x004b6b70
	void TransferToC(int i);			// 0x004b6d30
	void TransferFromNToC(int i);		// 0x004b6e40
	void TransferFromCToN(int i);		// 0x004b7060
	void RemoveRow(int r);				// 0x004b85f0
	void SolveRow(int i);				// 0x004b7100
	void Unk4b71e0(float *deltaX, int i, int direction);	// 0x004b71e0, name: inferred - the rest of dLCP::solve1
	bool Solve(int n, int nub, float *A, float *x, float *b, float *w, float *lo, float *hi, int *findex, float *buffer);	// 0x004b7c00

	int m_nub;			// +0x00, rows without limits, they come first
	int m_nC;			// +0x04
	int m_nN;			// +0x08
	int m_n;			// +0x0C
	float *m_A;			// +0x10
	float *m_x;			// +0x14
	float *m_b;			// +0x18
	float *m_w;			// +0x1C
	float *m_lo;		// +0x20
	float *m_hi;		// +0x24
	int *m_findex;		// +0x28
	float *m_tmp;		// +0x2C, same array as m_deltaW
	float *m_L;			// +0x30
	float *m_d;			// +0x34
	float *m_deltaX;	// +0x38
	float *m_deltaW;	// +0x3C
	float *m_Dell;		// +0x40
	float *m_ell;		// +0x44
	float *m_unk48;		// +0x48, work space of 0x4b85f0
	float *m_unk4C;		// +0x4C, work space of 0x4b85f0
	float *m_unk50;		// +0x50
	int *m_p;			// +0x54
	int *m_C;			// +0x58
	bool *m_state;		// +0x5C
};

#endif
