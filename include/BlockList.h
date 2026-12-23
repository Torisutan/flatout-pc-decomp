// Linked list that allocates its own nodes in blocks.
// File name: inferred (0x504c70, 0x507d90 and 0x507e60 expand the same code with the error text 'failed to allocate listnodes!').
#ifndef BLOCKLIST_H
#define BLOCKLIST_H

#include <stdlib.h>
#include "LinkedList.h"

// name: inferred - closed list like LinkedList, free nodes and blocks belong to the list itself
template <class T> class BlockList : public ListNode<T>
{
public:
	BlockList()
	{
		m_count = 0;
		m_previous = this;
		m_next = this;
		m_freeNodes = NULL;
		m_blocks = NULL;
		m_blockSize = 32;
	}
	~BlockList()
	{
		void **block = m_blocks;
		while (block)
		{
			void **next = (void **)*block;
			free(block);
			block = next;
		}
	}

	// name: inferred - gives all nodes back at once, expanded in 0x504da0
	void Clear()
	{
		if (m_count)
		{
			m_previous->m_next = m_freeNodes;
			m_freeNodes = m_next;
		}
		m_count = 0;
		m_previous = this;
		m_next = this;
	}

	int m_count;			// +0x0C
	ListNode<T> *m_freeNodes;	// +0x10
	void **m_blocks;		// +0x14, each block starts with the address of the next one
	int m_blockSize;		// +0x18
};

#endif
