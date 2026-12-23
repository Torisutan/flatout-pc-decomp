// Part of the collision tree of the track that is near a body.
// File name: inferred (functions 0x4adb10..0x4ae0d0 share this object).
#ifndef BODYRECORD_H
#define BODYRECORD_H

#include "TrackCollision.h"

class RigidBody;

// name: inferred - box around a body and up to four nodes of the collision tree that hold everything in it. A search can start at these
// instead of the root (0x4a78e0)
struct BodyRecord
{
	BodyRecord();	// 0x004adb10
	void Clear();	// 0x004adb20
	void Unk4adb40(RigidBody *body, TrackCollision *track, float a, int b);	// 0x004adb40
	void FindNodes(const CenterBox &box, const TrackCollision *track, int categories);	// 0x004adcd0
	const TrackCollisionNode *FindNode(const TrackCollisionNode *node, const FixedBox &box, int *depth);	// 0x004ae0d0

	static int s_categories;	// 0x006bd94c, name: inferred - FindNode looks only at nodes with one of these bits

	const TrackCollisionNode *m_nodes[4];	// +0x00
	CenterBox m_box;		// +0x10
};

#endif
