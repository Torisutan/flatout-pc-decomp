// File name: inferred (0x4ae4b0..0x4aea86 serve the contacts of two boxes).
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
#include "DynamicObject.h"
#include "BoxBox.h"
#include "VectorTools.h"

// FUNCTION: FLATOUT 0x004ae4b0
// name: sdk - ODE 0.5 "intersectRectQuad", cuts a quadrilateral with a rectangle of half size h, returns the number of points in ret
// origin: ODE 0.5 ode/src/collision_std.cpp intersectRectQuad, unchanged
int IntersectRectQuad(float h[2], float p[8], float ret[16])
{
	int nq = 4, nr;
	float buffer[16];
	float *q = p;
	float *r = ret;
	for (int dir = 0; dir <= 1; dir++)
	{
		for (int sign = -1; sign <= 1; sign += 2)
		{
			float *pq = q;
			float *pr = r;
			nr = 0;
			for (int i = nq; i > 0; i--)
			{
				if (sign * pq[dir] < h[dir])
				{
					pr[0] = pq[0];
					pr[1] = pq[1];
					pr += 2;
					nr++;
					if (nr & 8)
					{
						q = r;
						goto done;	// evidence: ODE has this goto and the function is identical to the one in ODE
					}
				}
				float *nextq = (i > 1) ? pq + 2 : q;
				if ((sign * pq[dir] < h[dir]) ^ (sign * nextq[dir] < h[dir]))
				{
					pr[1 - dir] = pq[1 - dir] + (nextq[1 - dir] - pq[1 - dir]) /
						(nextq[dir] - pq[dir]) * (sign * h[dir] - pq[dir]);
					pr[dir] = sign * h[dir];
					pr += 2;
					nr++;
					if (nr & 8)
					{
						q = r;
						goto done;	// evidence: ODE has this goto and the function is identical to the one in ODE
					}
				}
				pq += 2;
			}
			q = r;
			r = (q == ret) ? buffer : ret;
			nq = nr;
		}
	}
done:
	if (q != ret)
		memcpy(ret, q, nr * 2 * sizeof(float));
	return nr;
}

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
		float maxdiff = g_infinity.m_value;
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

// FUNCTION: FLATOUT 0x004aea90
// name: inferred - contacts of two boxes, does the job of dBoxBox. A member of the world that does not use it, see the unread world and the order of the arguments in 0x4b1000
// origin: ODE 0.5 ode/src/collision_std.cpp dBoxBox, changed: the boxes have a centre of their own in the body, half sizes, four floats for every vector and no
// fudge factor in the tests, an axis along an edge must be 1% better than the best one along a face, codes of the edges leave room for a shift, the depth of a point is measured from
// the face, contacts are the struct of the world. dLineClosestApproach stands in the function, it looks for parallel edges first. The original has inline assembly for the products of vectors and matrices, stays OPEN
int PhysicsWorld::CollideBoxes(const CenterBox &aBox, RigidBody *a, const CenterBox &bBox, RigidBody *b, ContactPoint *contacts, int maxContacts)
{
	Vector4 aCenter(aBox.m_center.x, aBox.m_center.y, aBox.m_center.z, 0.0f);
	Vector4 aSize(aBox.m_halfSize.x, aBox.m_halfSize.y, aBox.m_halfSize.z, 0.0f);
	Vector4 bCenter(bBox.m_center.x, bBox.m_center.y, bBox.m_center.z, 0.0f);
	Vector4 bSize(bBox.m_halfSize.x, bBox.m_halfSize.y, bBox.m_halfSize.z, 0.0f);
	Vector4 pa;
	Vector4 pb;
	TransformPoint(pa, aCenter, a->m_matrix);
	TransformPoint(pb, bCenter, b->m_matrix);

	Vector4 p;
	Vector4 pInA;
	Vector4 pInB;
	p.x = pb.x - pa.x;
	p.y = pb.y - pa.y;
	p.z = pb.z - pa.z;
	RotateInverse(pInA, a->m_matrix, p);

	Matrix R;
	Matrix Q;
	R.SetProductTransposed(b->m_matrix, a->m_matrix);
	for (int row = 0; row < 3; row++)
	{
		Q.m[row][0] = fabsf(R.m[row][0]);
		Q.m[row][1] = fabsf(R.m[row][1]);
		Q.m[row][2] = fabsf(R.m[row][2]);
	}

	float best = g_minusInfinity.m_value;
	const float *faceNormal = NULL;
	Vector3 edgeNormal;
	float edgeLength;
	bool isInverted = false;
	int code = 0;
	float distance;
	float overlap;
	Vector4 reach;

	Rotate(reach, bSize, Q);
	reach.x += aSize.x;
	reach.y += aSize.y;
	reach.z += aSize.z;
	TEST_FACE(pInA.x, reach.x, a->m_matrix.m[0], 1);
	TEST_FACE(pInA.y, reach.y, a->m_matrix.m[1], 2);
	TEST_FACE(pInA.z, reach.z, a->m_matrix.m[2], 3);

	RotateInverse(reach, Q, aSize);
	reach.x += bSize.x;
	reach.y += bSize.y;
	reach.z += bSize.z;
	RotateInverse(pInB, b->m_matrix, p);
	TEST_FACE(pInB.x, reach.x, b->m_matrix.m[0], 4);
	TEST_FACE(pInB.y, reach.y, b->m_matrix.m[1], 5);
	TEST_FACE(pInB.z, reach.z, b->m_matrix.m[2], 6);

	float bound = best * 0.99f;
	TEST_EDGE(pInA.z * R.m[0][1] - pInA.y * R.m[0][2], aSize.y * Q.m[0][2] + aSize.z * Q.m[0][1] + bSize.y * Q.m[2][0] + bSize.z * Q.m[1][0], R.m[0][2] * R.m[0][2] + R.m[0][1] * R.m[0][1], 0.0f, -R.m[0][2], R.m[0][1], 8);
	TEST_EDGE(pInA.z * R.m[1][1] - pInA.y * R.m[1][2], aSize.y * Q.m[1][2] + aSize.z * Q.m[1][1] + bSize.x * Q.m[2][0] + bSize.z * Q.m[0][0], R.m[1][2] * R.m[1][2] + R.m[1][1] * R.m[1][1], 0.0f, -R.m[1][2], R.m[1][1], 9);
	TEST_EDGE(pInA.z * R.m[2][1] - pInA.y * R.m[2][2], aSize.y * Q.m[2][2] + aSize.z * Q.m[2][1] + bSize.x * Q.m[1][0] + bSize.y * Q.m[0][0], R.m[2][2] * R.m[2][2] + R.m[2][1] * R.m[2][1], 0.0f, -R.m[2][2], R.m[2][1], 10);
	TEST_EDGE(pInA.x * R.m[0][2] - pInA.z * R.m[0][0], aSize.x * Q.m[0][2] + aSize.z * Q.m[0][0] + bSize.y * Q.m[2][1] + bSize.z * Q.m[1][1], R.m[0][2] * R.m[0][2] + R.m[0][0] * R.m[0][0], R.m[0][2], 0.0f, -R.m[0][0], 12);
	TEST_EDGE(pInA.x * R.m[1][2] - pInA.z * R.m[1][0], aSize.x * Q.m[1][2] + aSize.z * Q.m[1][0] + bSize.x * Q.m[2][1] + bSize.z * Q.m[0][1], R.m[1][2] * R.m[1][2] + R.m[1][0] * R.m[1][0], R.m[1][2], 0.0f, -R.m[1][0], 13);
	TEST_EDGE(pInA.x * R.m[2][2] - pInA.z * R.m[2][0], aSize.x * Q.m[2][2] + aSize.z * Q.m[2][0] + bSize.x * Q.m[1][1] + bSize.y * Q.m[0][1], R.m[2][2] * R.m[2][2] + R.m[2][0] * R.m[2][0], R.m[2][2], 0.0f, -R.m[2][0], 14);
	TEST_EDGE(pInA.y * R.m[0][0] - pInA.x * R.m[0][1], aSize.x * Q.m[0][1] + aSize.y * Q.m[0][0] + bSize.y * Q.m[2][2] + bSize.z * Q.m[1][2], R.m[0][1] * R.m[0][1] + R.m[0][0] * R.m[0][0], -R.m[0][1], R.m[0][0], 0.0f, 16);
	TEST_EDGE(pInA.y * R.m[1][0] - pInA.x * R.m[1][1], aSize.x * Q.m[1][1] + aSize.y * Q.m[1][0] + bSize.x * Q.m[2][2] + bSize.z * Q.m[0][2], R.m[1][1] * R.m[1][1] + R.m[1][0] * R.m[1][0], -R.m[1][1], R.m[1][0], 0.0f, 17);
	TEST_EDGE(pInA.y * R.m[2][0] - pInA.x * R.m[2][1], aSize.x * Q.m[2][1] + aSize.y * Q.m[2][0] + bSize.x * Q.m[1][2] + bSize.y * Q.m[0][2], R.m[2][1] * R.m[2][1] + R.m[2][0] * R.m[2][0], -R.m[2][1], R.m[2][0], 0.0f, 18);

	Vector3 normal;
	if (faceNormal)
	{
		normal.x = faceNormal[0];
		normal.y = faceNormal[1];
		normal.z = faceNormal[2];
	}
	else
	{
		float scale = 1.0f / edgeLength;
		Rotate(normal, edgeNormal, a->m_matrix);
		normal *= scale;
	}
	if (isInverted)
	{
		FlipSign(normal.x);
		FlipSign(normal.y);
		FlipSign(normal.z);
	}
	float depth = -best;

	const Matrix &aMatrix = a->m_matrix;
	const Matrix &bMatrix = b->m_matrix;
	if (code > 6)
	{
		Vector4 corner;
		Vector4 aPoint;
		Vector4 bPoint;
		corner.x = Dot(normal, aMatrix.m[0]) > 0.0f ? aSize.x : -aSize.x;
		corner.y = Dot(normal, aMatrix.m[1]) > 0.0f ? aSize.y : -aSize.y;
		corner.z = Dot(normal, aMatrix.m[2]) > 0.0f ? aSize.z : -aSize.z;
		Rotate(aPoint, corner, aMatrix);
		aPoint.x += pa.x;
		aPoint.y += pa.y;
		aPoint.z += pa.z;
		corner.x = Dot(normal, bMatrix.m[0]) < 0.0f ? bSize.x : -bSize.x;
		corner.y = Dot(normal, bMatrix.m[1]) < 0.0f ? bSize.y : -bSize.y;
		corner.z = Dot(normal, bMatrix.m[2]) < 0.0f ? bSize.z : -bSize.z;
		Rotate(bPoint, corner, bMatrix);
		bPoint.x += pb.x;
		bPoint.y += pb.y;
		bPoint.z += pb.z;

		const float *aEdge = aMatrix.m[(code - 8) >> 2];
		const float *bEdge = bMatrix.m[code & 3];
		float alpha;
		float beta;
		// the places nearest to each other on both edges, dLineClosestApproach of ODE
		float uaub = Dot(bEdge, aEdge);
		float d = 1.0f - uaub * uaub;
		if (d <= 0.0001f)
		{
			alpha = 0.0f;
			beta = 0.0f;
		}
		else
		{
			Vector4 difference;
			difference.x = bPoint.x - aPoint.x;
			difference.y = bPoint.y - aPoint.y;
			difference.z = bPoint.z - aPoint.z;
			d = 1.0f / d;
			float q1 = Dot(difference, aEdge);
			float q2 = -Dot(difference, bEdge);
			alpha = (q1 + uaub * q2) * d;
			beta = (uaub * q1 + q2) * d;
		}
		aPoint.x += alpha * aEdge[0];
		aPoint.y += alpha * aEdge[1];
		aPoint.z += alpha * aEdge[2];
		bPoint.x += beta * bEdge[0];
		bPoint.y += beta * bEdge[1];
		bPoint.z += beta * bEdge[2];
		contacts[0].m_depth = depth;
		Vector3 sum(aPoint.x + bPoint.x, aPoint.y + bPoint.y, aPoint.z + bPoint.z);
		contacts[0].m_point = sum * 0.5f;
		contacts[0].m_normal = Vector3(-normal.x, -normal.y, -normal.z);
		return 1;
	}

	const Matrix *first;
	const Matrix *second;
	Vector4 firstNormal;
	if (code <= 3)
	{
		first = &aMatrix;
		second = &bMatrix;
		firstNormal = Vector4(normal.x, normal.y, normal.z, 0.0f);
	}
	else
	{
		first = &bMatrix;
		second = &aMatrix;
		Vector3 center(pa.x, pa.y, pa.z);
		pa = Vector3(pb.x, pb.y, pb.z);
		pb = center;
		Vector4 swapped = aSize;
		aSize = bSize;
		bSize = swapped;
		firstNormal.x = -normal.x;
		firstNormal.y = -normal.y;
		firstNormal.z = -normal.z;
	}

	Vector4 turned;
	Vector4 size;
	RotateInverse(turned, *second, firstNormal);
	size.x = fabsf(turned.x);
	size.y = fabsf(turned.y);
	size.z = fabsf(turned.z);
	int a1 = 0;
	int a2 = 1;
	int facing = 2;
	if (size.y > size.x)
	{
		if (size.y > size.z)
		{
			facing = 1;
			a2 = 2;
		}
	}
	else if (size.x > size.z)
	{
		facing = 0;
		a1 = 1;
		a2 = 2;
	}

	Vector4 center;
	center.x = pb.x - pa.x;
	center.y = pb.y - pa.y;
	center.z = pb.z - pa.z;
	float side = (&turned.x)[facing] >= 0.0f ? -(&bSize.x)[facing] : (&bSize.x)[facing];
	const float *facingRow = second->m[facing];
	center.x += side * facingRow[0];
	center.y += side * facingRow[1];
	center.z += side * facingRow[2];

	int codeN = code <= 3 ? code - 1 : code - 4;
	int code1;
	int code2;
	if (codeN == 0)
	{
		code1 = 1;
		code2 = 2;
	}
	else if (codeN == 1)
	{
		code1 = 0;
		code2 = 2;
	}
	else
	{
		code1 = 0;
		code2 = 1;
	}

	float quad[8];
	float c1 = Dot(center, first->m[code1]);
	float c2 = Dot(center, first->m[code2]);
	float m11 = Dot(first->m[code1], second->m[a1]);
	float m12 = Dot(first->m[code1], second->m[a2]);
	float m21 = Dot(first->m[code2], second->m[a1]);
	float m22 = Dot(first->m[code2], second->m[a2]);
	{
		float k1 = m11 * (&bSize.x)[a1];
		float k2 = m21 * (&bSize.x)[a1];
		float k3 = m12 * (&bSize.x)[a2];
		float k4 = m22 * (&bSize.x)[a2];
		quad[0] = c1 - k1 - k3;
		quad[1] = c2 - k2 - k4;
		quad[2] = c1 - k1 + k3;
		quad[3] = c2 - k2 + k4;
		quad[4] = c1 + k1 + k3;
		quad[5] = c2 + k2 + k4;
		quad[6] = c1 + k1 - k3;
		quad[7] = c2 + k2 - k4;
	}

	float rect[2];
	rect[0] = (&aSize.x)[code1];
	rect[1] = (&aSize.x)[code2];
	float ret[16];
	int n = IntersectRectQuad(rect, quad, ret);
	if (n < 1)
		return 0;

	PolygonPoint points[8];
	float depths[8];
	float det = 1.0f / (m11 * m22 - m12 * m21);
	m11 *= det;
	m12 *= det;
	m21 *= det;
	m22 *= det;
	const float *axis1 = second->m[a1];
	const float *axis2 = second->m[a2];
	int count = 0;
	int j;
	for (j = 0; j < n; j++)
	{
		float k1 = m22 * (ret[j * 2] - c1) - m12 * (ret[j * 2 + 1] - c2);
		float k2 = m11 * (ret[j * 2 + 1] - c2) - m21 * (ret[j * 2] - c1);
		{
			PolygonPoint &point = points[count];
			point.x = center.x + k1 * axis1[0];
			point.y = center.y + k1 * axis1[1];
			point.z = center.z + k1 * axis1[2];
		}
		{
			PolygonPoint &point = points[count];
			point.x += k2 * axis2[0];
			point.y += k2 * axis2[1];
			point.z += k2 * axis2[2];
		}
		{
			PolygonPoint &point = points[count];
			depths[count] = (&aSize.x)[codeN] - (firstNormal.z * point.z + firstNormal.y * point.y + firstNormal.x * point.x);
		}
		if (depths[count] >= 0.0f)
		{
			ret[count * 2] = ret[j * 2];
			ret[count * 2 + 1] = ret[j * 2 + 1];
			count++;
		}
	}
	if (count < 1)
		return 0;

	if (count <= maxContacts)
	{
		for (j = 0; j < count; j++)
		{
			contacts[j].m_normal = Vector3(-normal.x, -normal.y, -normal.z);
			contacts[j].m_point = Vector3(pa.x + points[j].x, pa.y + points[j].y, pa.z + points[j].z);
			contacts[j].m_depth = depths[j];
		}
	}
	else
	{
		int deepest = 0;
		float maxDepth = depths[0];
		for (int i = 1; i < count; i++)
		{
			if (depths[i] > maxDepth)
			{
				maxDepth = depths[i];
				deepest = i;
			}
		}
		int chosen[8];
		CullPoints(count, ret, maxContacts, deepest, chosen);
		for (j = 0; j < maxContacts; j++)
		{
			contacts[j].m_normal = Vector3(-normal.x, -normal.y, -normal.z);
			contacts[j].m_point = Vector3(pa.x + points[chosen[j]].x, pa.y + points[chosen[j]].y, pa.z + points[chosen[j]].z);
			contacts[j].m_depth = depths[chosen[j]];
		}
		count = maxContacts;
	}
	return count;
}
