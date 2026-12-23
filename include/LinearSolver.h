// Solver for small symmetric systems: factors A = L D L^T and solves with it.
// File name: inferred (functions 0x502d90..0x5030c0).
#ifndef LINEARSOLVER_H
#define LINEARSOLVER_H

enum
{
	SOLVER_ROW = 8	// name: inferred - floats in a row of a matrix, 0x20 bytes in every function here
};

void FactorLDLT(float *A, float *d, int n);	// 0x005030c0
void SolveLDLT(const float *L, const float *d, float *b, int n);	// 0x00502f00
void SolveL(const float *L, float *b, int n);	// 0x00502d90
void SolveLTransposed(const float *L, float *b, int n);	// 0x00502e30
void LDLTAddTL(float *L, float *d, const float *a, int n, float *W);	// 0x005028f0

#endif
