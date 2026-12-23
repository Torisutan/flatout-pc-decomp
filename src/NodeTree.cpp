// File name: inferred, see NodeTree.h.
#include "NodeTree.h"

// FUNCTION: FLATOUT 0x004ef9d0
// name: inferred - sets flag 2 of all nodes, 0x4ef570 draws nothing for a node that has it
void HideTree(ObjectNode *node)
{
	ObjectNode *stack[MAX_TREE_DEPTH];
	if (!node->m_firstChild)
	{
		node->m_unk0[4] |= 2;
		return;
	}
	int depth = 0;
	while (node)
	{
		node->m_unk0[4] |= 2;
		if (node->m_firstChild)
		{
			stack[depth++] = node;
			node = node->m_firstChild;
		}
		else if (node->m_next)
			node = node->m_next;
		else if (depth > 0)
			node = stack[--depth]->m_next;
		else
			break;
	}
}

// FUNCTION: FLATOUT 0x004efa30
// name: inferred - clears the flag that 0x4ef9d0 sets
void ShowTree(ObjectNode *node)
{
	ObjectNode *stack[MAX_TREE_DEPTH];
	if (!node->m_firstChild)
	{
		node->m_unk0[4] &= ~2;
		return;
	}
	int depth = 0;
	while (node)
	{
		node->m_unk0[4] &= ~2;
		if (node->m_firstChild)
		{
			stack[depth++] = node;
			node = node->m_firstChild;
		}
		else if (node->m_next)
			node = node->m_next;
		else if (depth > 0)
			node = stack[--depth]->m_next;
		else
			break;
	}
}
