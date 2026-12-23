// Solver for the bounded linear problem of the joints, at most 8 rows.
// File name: inferred (functions 0x4b6b70..0x4b8a08).
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
#ifndef LCPSOLVER_H
#define LCPSOLVER_H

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
