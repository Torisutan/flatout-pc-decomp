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

// name: inferred - upright picture that turns to the camera, 0x1C bytes. A far tree is one of them, the leaves of a near tree are many
struct TreePicture
{
	~TreePicture() {}	// evidence: 0x4c9100 frees the array 4 bytes in front of it, so there is a destructor

	Vector3 m_position;			// +0x00, the middle
	float m_halfWidth;			// +0x0C
	float m_halfHeight;			// +0x10
	unsigned int m_corners;		// +0x14, a byte each for left, top, right and bottom in the texture, numbers of g_treeCoordinates
	DWORD m_color;				// +0x18, 0x4f4bc0 puts the alpha in the highest byte
};

extern const float g_treeCoordinates[32];	// 0x0065d370, name: inferred - sixteenths of the texture
extern DrawCall g_treeDrawCall;			// 0x00695094
extern Vector3 g_treeSide;				// 0x006c48e8, name: inferred - direction of the width of the pictures

// VTABLE: FLATOUT 0x00667198
// name: inferred - three parts that fade out with the distance while another one fades in, 0x70 bytes, made by 0x4ca150
class Tree : public DrawnObject
{
public:
	Tree();
	~Tree();		// 0x004f3450, joined with the one of DrawnObject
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
	const TreePicture *m_far;	// +0x0C
	Matrix m_matrix;		// +0x10
	Vector3 m_scale;		// +0x50, the rows of the matrix are multiplied with it
	DrawCall *m_trunk;		// +0x5C
	DrawCall *m_branches;	// +0x60
	DrawCall *m_leaves;		// +0x64
	const Color *m_leafColors;	// +0x68, name: inferred - one for each picture of the leaves, 0x4f44c0

	// name: inferred - for the two kinds. The alpha of the near parts goes from 255 to 0 between start and end, the scale is
	// 255 / (end - start)
	static float s_maxDistance[2];	// 0x00694660
	static float s_fadeEnd[2];		// 0x00694668
	static float s_fadeStart[2];	// 0x00694670
	static float s_fadeScale[2];	// 0x00694678
	static const float s_farDistance[2];	// 0x006671a0
};

#endif
