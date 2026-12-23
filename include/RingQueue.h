// Queue in a fixed ring of elements.
// File name: inferred (two of them are in Race, 0x44c150..0x44c4e0 work on them).
#ifndef RINGQUEUE_H
#define RINGQUEUE_H

#include "FixedArray.h"

// name: inferred - goes round at both ends of the array
template <class T, int N> struct RingPosition
{
	RingPosition &operator++()
	{
		if (++m_element == m_array->m_end)
			m_element = m_array->m_begin;
		return *this;
	}
	RingPosition &operator--()
	{
		if (m_element == m_array->m_begin)
			m_element = m_array->m_end;
		--m_element;
		return *this;
	}
	bool operator==(const RingPosition &position) const { return m_element == position.m_element; }
	bool operator!=(const RingPosition &position) const { return m_element != position.m_element; }

	FixedArray<T, N + 1> *m_array;	// +0x00
	T *m_element;					// +0x04
};

// name: inferred - when the queue is full the element at the other end is lost. One place of the ring stays free, so that a full queue
// can be told from an empty one (0x44a810 gives the array nine elements for a limit of eight).
template <class T, int N> class RingQueue
{
public:
	// name: inferred - expanded two times in 0x44a810
	RingQueue()
	{
		m_count = 0;
		m_array.Resize(N + 1);
		m_first.m_element = m_array.m_begin;
		m_first.m_array = &m_array;
		m_end.m_element = m_array.m_begin;
		m_end.m_array = &m_array;
	}
	// name: inferred - expanded two times in 0x44b5b0
	void Clear()
	{
		m_first.m_element = m_array.m_begin;
		m_first.m_array = &m_array;
		m_end.m_element = m_array.m_begin;
		m_end.m_array = &m_array;
		m_count = 0;
	}
	bool IsEmpty() const { return m_first == m_end; }
	const T &GetFirst() const { return *m_first.m_element; }

	void AddLast(T element)
	{
		*m_end.m_element = element;
		++m_end;
		if (m_count == N)
			++m_first;
		else
			m_count++;
	}
	void AddFirst(T element)
	{
		--m_first;
		*m_first.m_element = element;
		if (m_count == N)
			--m_end;
		else
			m_count++;
	}
	void RemoveFirst()
	{
		if (m_first != m_end)
		{
			++m_first;
			m_count--;
		}
	}

	int m_count;					// +0x00
	FixedArray<T, N + 1> m_array;	// +0x04
	RingPosition<T, N> m_first;
	RingPosition<T, N> m_end;
};

#endif
