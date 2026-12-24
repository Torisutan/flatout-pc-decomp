// File name: inferred (0x4ae4b0..0x4aea86 serve the contacts of two boxes).
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
// Not written: 0x4aea90 CollideBoxes, its products of vectors and matrices are inline assembly in the original.
#include "DynamicObject.h"

// FUNCTION: FLATOUT 0x004ae690
// name: sdk - ODE 0.5 "cullPoints", chooses m of n points of a polygon that lie well around its centre
// origin: ODE 0.5 ode/src/collision_std.cpp cullPoints, changed: returns at once for a single point, angles and marks in one loop, compares angles as float with
// 2 pi and pi, starts the search with the infinity of the joints and keeps the nearest point in a local
void CullPoints(int n, const float p[], int m, int i0, int iret[])
{
	int i, j;
	float a, cx, cy, q;
	if (n == 1)
	{
		iret[0] = 0;
		return;
	}
	if (n == 2)
	{
		cx = 0.5f * (p[0] + p[2]);
		cy = 0.5f * (p[1] + p[3]);
	}
	else
	{
		a = 0.0f;
		cx = 0.0f;
		cy = 0.0f;
		for (i = 0; i < n - 1; i++)
		{
			q = p[i * 2] * p[i * 2 + 3] - p[i * 2 + 2] * p[i * 2 + 1];
			a += q;
			cx += q * (p[i * 2] + p[i * 2 + 2]);
			cy += q * (p[i * 2 + 1] + p[i * 2 + 3]);
		}
		q = p[n * 2 - 2] * p[1] - p[0] * p[n * 2 - 1];
		a = 1.0f / (3.0f * (a + q));
		cx = a * (cx + q * (p[n * 2 - 2] + p[0]));
		cy = a * (cy + q * (p[n * 2 - 1] + p[1]));
	}

	float A[8];
	int avail[8];
	for (i = 0; i < n; i++)
	{
		A[i] = atan2f(p[i * 2 + 1] - cy, p[i * 2] - cx);
		avail[i] = 1;
	}
	avail[i0] = 0;
	iret[0] = i0;
	iret++;
	for (j = 1; j < m; j++)
	{
		a = j * (2.0f * 3.14159265f / m) + A[i0];
		if (a > 3.14159265f)
			a -= 2.0f * 3.14159265f;
		float maxdiff = g_infinity;
		int nearest = 0;
		for (i = 0; i < n; i++)
		{
			if (avail[i])
			{
				float diff = fabsf(A[i] - a);
				if (diff > 3.14159265f)
					diff = 2.0f * 3.14159265f - diff;
				if (diff <= maxdiff)
				{
					maxdiff = diff;
					nearest = i;
				}
			}
		}
		*iret = nearest;
		avail[nearest] = 0;
		iret++;
	}
}
