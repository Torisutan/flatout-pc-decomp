// Linked list with nodes from a common pool.
// File name: inferred (0x4adae0 empties such a list, 0x4efce0 sets up a table of them).
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Memory.h"

extern MemoryPool g_nodePool;	// 0x00695064

// name: inferred - 12 bytes, 0x4d4d30 fills all three members of a new one
template <class T> struct ListNode
{
	ListNode *m_previous;	// +0x0
	ListNode *m_next;		// +0x4
	T m_item;				// +0x8
};

// name: inferred - closed list, starts and ends with itself; the item of the head is not used
template <class T> class LinkedList : public ListNode<T>
{
public:
	LinkedList()
	{
		m_count = 0;
		m_previous = this;
		m_next = this;
	}
	~LinkedList() { Clear(); }

	// name: inferred - gives all nodes back
	void Clear()
	{
		ListNode<T> *node = m_previous;
		while (node != this)
		{
			ListNode<T> *unused = node;
			node = node->m_previous;
			g_nodePool.Put(unused);
		}
		m_count = 0;
		m_previous = this;
		m_next = this;
	}

	// name: inferred - new last item, expanded in 0x4d4d30, 0x4d4e20, 0x4d5290, 0x4d53f0 and 0x4ad6b0
	// evidence: 0x4176e0 and 0x460980 write it out as well, there is no function of its own
	__forceinline void Add(const T &item)
	{
		ListNode<T> *previous = m_previous;
		ListNode<T> *node = (ListNode<T> *)g_nodePool.Take();
		node->m_previous = previous;
		node->m_next = this;
		node->m_item = item;
		m_previous->m_next = node;
		m_previous = node;
		m_count++;
	}

	// name: inferred - the head stands for "not found", expanded in 0x4ac3f0
	ListNode<T> *Find(const T &item)
	{
		ListNode<T> *node = m_next;
		while (node != this && node->m_item != item)
			node = node->m_next;
		return node;
	}
	void Remove(ListNode<T> *node)
	{
		ListNode<T> *previous = node->m_previous;
		ListNode<T> *next = node->m_next;
		previous->m_next = next;
		next->m_previous = previous;
		g_nodePool.Put(node);
		m_count--;
	}
	// name: inferred - expanded in 0x45ffb0 and 0x460af0, which read m_next again for it
	void RemoveFirst() { Remove(m_next); }

	int m_count;			// +0xC
};

// name: inferred - memory that a list got for its nodes, they follow the pointer
template <class T> struct ListBlock
{
	ListBlock *m_next;		// +0x0
	ListNode<T> m_nodes[1];	// +0x4, as many as the list says
};

// name: inferred - list with nodes of its own instead of g_nodePool, expanded in 0x4c1d80
template <class T> class PooledList : public ListNode<T>
{
public:
	PooledList() {}	// for BlockList, which sets the members itself
	// name: inferred - an empty list with a first block of count nodes, in the start-up functions 0x62f4e0, 0x62f550, 0x62f5c0 and 0x62f7b0. All four have
	// 0 for later blocks: they end the game when the first block is used up
	PooledList(int count, int blockSize)
	{
		m_previous = this;
		m_next = this;
		m_count = 0;
		m_free = NULL;
		m_blocks = NULL;
		m_blockSize = blockSize;
		AddBlock(count);
	}
	// name: inferred - memory for more nodes
	// evidence: always expanded, e.g. in 0x004c1d80, 0x004c6970 and 0x00507d90 (15 functions), never a function of its own
	__forceinline void AddBlock(int count)
	{
		if (!count)
			FatalError("failed to allocate listnodes!");
		ListBlock<T> *block = (ListBlock<T> *)malloc(count * sizeof(ListNode<T>) + sizeof(void *));
		block->m_next = m_blocks;
		m_blocks = block;
		ListNode<T> *nodes = block->m_nodes;
		for (int i = 0; i < count - 1; i++)
			nodes[i].m_next = &nodes[i + 1];
		nodes[count - 1].m_next = m_free;
		m_free = nodes;
	}
	// name: inferred - takes a node off the list of the free ones
	// evidence: always expanded, e.g. in 0x004c1d80, 0x004c6970 and 0x00507d90 (15 functions), never a function of its own
	__forceinline ListNode<T> *TakeNode()
	{
		if (!m_free)
			AddBlock(m_blockSize);
		ListNode<T> *node = m_free;
		m_free = m_free->m_next;
		return node;
	}
	// name: inferred - new last item
	// evidence: always expanded, e.g. in 0x004c1d80, 0x004c6970 and 0x00507d90 (15 functions), never a function of its own
	__forceinline void Add(const T &item)
	{
		ListNode<T> *previous = m_previous;
		ListNode<T> *node = TakeNode();
		node->m_previous = previous;
		node->m_next = this;
		node->m_item = item;
		m_previous->m_next = node;
		m_previous = node;
		m_count++;
	}

	// name: inferred - expanded in 0x4bec40 and 0x4ce6e0
	void Remove(const T &item)
	{
		ListNode<T> *node = m_next;
		while (node != this && node->m_item != item)
			node = node->m_next;
		ListNode<T> *previous = node->m_previous;
		ListNode<T> *next = node->m_next;
		next->m_previous = previous;
		previous->m_next = next;
		node->m_next = m_free;
		m_free = node;
		m_count--;
	}

	int m_count;			// +0x0C
	ListNode<T> *m_free;	// +0x10
	ListBlock<T> *m_blocks;	// +0x14
	int m_blockSize;		// +0x18, nodes in a block
};

#endif
