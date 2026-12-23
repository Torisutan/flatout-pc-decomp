// Functions that visit a node and everything below it.
// File name: inferred (0x4ef9d0 and 0x4efa30 walk the same tree of ObjectNode).
#ifndef NODETREE_H
#define NODETREE_H

#include "DynamicObject.h"

enum
{
	MAX_TREE_DEPTH = 256
};

// name: inferred - puts a node into the list of 0x006c44dc once, expanded in 0x42e490, 0x4c0340 and 0x4ef8e0
inline void AddFlaggedNode(ObjectNode *node)
{
	if (!(node->m_flags & 1) && node->m_place)
	{
		node->m_flags |= 1;
		g_flaggedNodes.Add(node);
	}
}

void UpdateTree(ObjectNode *node);	// 0x004ef8e0
void HideTree(ObjectNode *node);	// 0x004ef9d0
void ShowTree(ObjectNode *node);	// 0x004efa30

#endif
