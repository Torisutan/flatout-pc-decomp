// List with nodes of its own that also frees them.
// File name: inferred (0x504c70, 0x507d90 and 0x507e60 expand the same code with the error text 'failed to allocate listnodes!').
#ifndef BLOCKLIST_H
#define BLOCKLIST_H

#include <stdlib.h>
#include "LinkedList.h"

// name: inferred - PooledList with constructor and destructor, 0x504980 and 0x504a40 expand them
template <class T> class BlockList : public PooledList<T>
{
public:
	BlockList()
	{
		m_count = 0;
		m_previous = this;
		m_next = this;
		m_free = NULL;
		m_blocks = NULL;
		m_blockSize = 32;
	}
	~BlockList()
	{
		ListBlock<T> *block = m_blocks;
		while (block)
		{
			ListBlock<T> *next = block->m_next;
			free(block);
			block = next;
		}
	}

	// name: inferred - gives all nodes back at once, expanded in 0x504da0
	void Clear()
	{
		if (m_count)
		{
			m_previous->m_next = m_free;
			m_free = m_next;
		}
		m_count = 0;
		m_previous = this;
		m_next = this;
	}

	// name: inferred - the head stands for "not found"
	ListNode<T> *Find(const T &item)
	{
		ListNode<T> *node = m_next;
		while (node != this)
		{
			if (node->m_item == item)
				break;
			node = node->m_next;
		}
		return node;
	}

	// name: inferred - the node goes back to the free ones, expanded in 0x50bc60 without a test for the head
	void Remove(ListNode<T> *node)
	{
		ListNode<T> *previous = node->m_previous;
		ListNode<T> *next = node->m_next;
		next->m_previous = previous;
		previous->m_next = next;
		node->m_next = m_free;
		m_free = node;
		m_count--;
	}

	// name: inferred - takes an item out if it is in the list, expanded in 0x5099a0
	void RemoveItem(const T &item)
	{
		ListNode<T> *node = Find(item);
		if (node != this)
			Remove(node);
	}
};

#endif
