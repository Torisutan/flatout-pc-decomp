// Solver for small symmetric systems: factors A = L D L^T and solves with it.
// File name: inferred (functions 0x502d90..0x5030c0).
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
#ifndef LINEARSOLVER_H
#define LINEARSOLVER_H

enum
{
	SOLVER_ROW = 8	// name: inferred - floats in a row of a matrix, 0x20 bytes in every function here
};

void FactorLDLT(float *A, float *d, int n);	// 0x005030c0
void SolveL(const float *L, float *b, int n);	// 0x00502d90
void SolveLTransposed(const float *L, float *b, int n);	// 0x00502e30
void LDLTAddTL(float *L, float *d, const float *a, int n, float *W);	// 0x005028f0

// FUNCTION: FLATOUT 0x00502f00
// name: sdk - ODE 0.5 "dSolveLDLT"
// origin: ODE 0.5 ode/src/matrix.cpp dSolveLDLT, changed: rows of 8 floats, the product with d in assembly, two at a time
// evidence: inline assembly - n and b are read from the frame again although registers hold them, a frame that nothing else needs, the FPU code is ordered by hand
// evidence: 0x4b7c00 calls it at 0x4b7c8e and has it expanded at 0x4b7df0
inline void SolveLDLT(const float *L, const float *d, float *b, int n)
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

#endif
