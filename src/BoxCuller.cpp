// File name: inferred, see BoxCuller.h.
// Not written: 0x4f88d0, which computes the planes, contains inline assembly in the original.
#include "BoxCuller.h"

// FUNCTION: FLATOUT 0x004f9220
// name: inferred - 0 when the box is completely outside of one plane, its smallest corner is followed by its largest one
int BoxCuller::TestBox(const float *box) const
{
	for (int i = 0; i < 6; i++)
	{
		const Vector4 &plane = m_planes[i];
		Vector3 corner(box[m_inside[0][i]], box[m_inside[1][i]], box[m_inside[2][i]]);
		if (plane.x * corner.x + plane.y * corner.y + plane.z * corner.z - plane.w < 0.0f)
			return 0;
	}
	return 1;
}
