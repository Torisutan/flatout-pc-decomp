// File name: inferred, see NodeTree.h.
#include "NodeTree.h"

// FUNCTION: FLATOUT 0x004ef8e0
// name: inferred - computes the matrices of all nodes in the world, flag 4 leaves a node out
void UpdateTree(ObjectNode *node)
{
	ObjectNode *stack[128];
	int depth = 0;
	bool hasChildren = node->m_firstChild != NULL;
	while (node)
	{
		if (!(node->m_flags & 4))
		{
			if (node->m_parent)
				node->m_worldMatrix.SetProduct(node->m_matrix, node->m_parent->m_worldMatrix);
			else
				node->m_worldMatrix = node->m_matrix;
			AddFlaggedNode(node);
			node->m_flags |= 0x200;
		}
		if (node->m_firstChild)
		{
			stack[depth++] = node;
			node = node->m_firstChild;
		}
		else if (hasChildren)
		{
			node = node->m_next;
			if (!node && depth > 0)
				node = stack[--depth]->m_next;
		}
		else
			break;
	}
}

// FUNCTION: FLATOUT 0x004ef9d0
// name: inferred - sets flag 2 of all nodes, 0x4ef570 draws nothing for a node that has it
void HideTree(ObjectNode *node)
{
	ObjectNode *stack[MAX_TREE_DEPTH];
	if (!node->m_firstChild)
	{
		node->m_flags |= 2;
		return;
	}
	int depth = 0;
	while (node)
	{
		node->m_flags |= 2;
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
		node->m_flags &= ~2;
		return;
	}
	int depth = 0;
	while (node)
	{
		node->m_flags &= ~2;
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
