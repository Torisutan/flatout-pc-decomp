// Functions that visit a node and everything below it.
// File name: inferred (0x4ef9d0 and 0x4efa30 walk the same tree of ObjectNode).
#ifndef NODETREE_H
#define NODETREE_H

#include "DynamicObject.h"

enum
{
	MAX_TREE_DEPTH = 256
};

void HideTree(ObjectNode *node);	// 0x004ef9d0
void ShowTree(ObjectNode *node);	// 0x004efa30

#endif
