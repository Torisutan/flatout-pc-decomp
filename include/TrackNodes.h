// Fixed models of the track.
// File name: inferred (functions 0x4f9280..0x4f9440).
#ifndef TRACKNODES_H
#define TRACKNODES_H

#include "Camera.h"
#include "DynamicObject.h"
#include "LineBatch.h"
#include "LodSet.h"
#include "VectorMath.h"

// VTABLE: FLATOUT 0x006671a8
// name: inferred - model with less detail for greater distances, 0x4C bytes, made by 0x4ca150
class TrackModel : public SceneNode
{
public:
	TrackModel();
	virtual ~TrackModel();	// 0x004f92b0
	void Draw(const CameraView *view, int a, DrawList *lists);	// 0x004f92c0
	void DrawFar(DrawList *lists) const;	// 0x004f93b0
	LodSet &GetLods();	// 0x004ce5e0

	Vector3 m_center;		// +0x14, copied from the first model
	float m_radius;			// +0x20
	const Matrix *m_matrix;	// +0x24
	ObjectState *m_state;	// +0x28, 0x4c52e0 sets it
	LodSet m_lods;			// +0x2C
};

// VTABLE: FLATOUT 0x006671b0
// name: inferred - a single part of the ground, 0x24 bytes, made by 0x4ca150
class TrackPart : public DrawnObject
{
public:
	TrackPart();
	~TrackPart();		// 0x004f3450, joined with the one of DrawnObject
	void Draw(const CameraView *view, int a, DrawList *lists);	// 0x004f9440

	int m_type;			// +0x04, 11
	DrawCall *m_call;	// +0x08
	Vector3 m_center;	// +0x0C
	Vector3 m_halfSize;	// +0x18
};

#endif
