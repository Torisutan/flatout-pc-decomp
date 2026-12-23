// Trees of the track: parts near the view, one flat picture far away.
// File name: inferred (functions 0x4f3420..0x4f3730).
#ifndef TREE_H
#define TREE_H

#include "Camera.h"
#include "DynamicObject.h"
#include "LineBatch.h"
#include "VectorMath.h"

// name: inferred - numbers of the lists that get the parts, 0x4f3550. Two kinds of trees have one list each
enum
{
	TREE_LAYER_TRUNK = 10,
	TREE_LAYER_BRANCHES = 11,
	TREE_LAYER_LEAVES = 13,
	TREE_LAYER_FAR = 15
};

// VTABLE: FLATOUT 0x00667198
// name: inferred - three parts that fade out with the distance while another one fades in, 0x70 bytes, made by 0x4ca150
class Tree : public DrawnObject
{
public:
	Tree();
	void Draw(const CameraView *view, int a, DrawList *lists);		// 0x004f3550
	void DrawFar(const CameraView *view, DrawList *lists) const;	// 0x004f3730
	static void SetDetail(int detail);	// 0x004f3460

	// name: inferred - expanded in 0x4f3550 and 0x4f3730
	float GetDistance(const CameraView *view) const
	{
		Vector3 offset(m_matrix.m[3][0] - view->m_worldMatrix.m[3][0], m_matrix.m[3][1] - view->m_worldMatrix.m[3][1],
			m_matrix.m[3][2] - view->m_worldMatrix.m[3][2]);
		return (offset.x * view->m_worldMatrix.m[2][0] + offset.y * view->m_worldMatrix.m[2][1] + offset.z * view->m_worldMatrix.m[2][2])
			* view->m_unk11C;
	}

	int m_type;				// +0x04, 12
	int m_kind;				// +0x08, 0 or 1
	DrawCall *m_far;		// +0x0C
	Matrix m_matrix;		// +0x10
	Vector3 m_scale;		// +0x50, the rows of the matrix are multiplied with it
	DrawCall *m_trunk;		// +0x5C
	DrawCall *m_branches;	// +0x60
	DrawCall *m_leaves;		// +0x64
	int m_unk68;			// +0x68

	// name: inferred - for the two kinds. The alpha of the near parts goes from 255 to 0 between start and end, the scale is
	// 255 / (end - start)
	static float s_maxDistance[2];	// 0x00694660
	static float s_fadeEnd[2];		// 0x00694668
	static float s_fadeStart[2];	// 0x00694670
	static float s_fadeScale[2];	// 0x00694678
	static const float s_farDistance[2];	// 0x006671a0
};

#endif
