// Queue with a fixed number of places, and averages over the last values that went through one.
// File name: inferred (0x48b590, 0x48b670, 0x48b750 and 0x48b830 set up the same queue with 40, 5, 10 and 20 places).
#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#include "FixedArray.h"

// name: inferred - the array and a position in it
template <class T, int N> class RingBufferIterator
{
public:
	RingBufferIterator() {}
	RingBufferIterator(FixedArray<T, N + 1> *elements, T *position) : m_elements(elements), m_position(position) {}
	// evidence: 0x4a1160, 0x4a1320, 0x4a1910 and 0x4a26e0 copy it member by member, a member that is not needed is not read
	RingBufferIterator(const RingBufferIterator &other) : m_elements(other.m_elements), m_position(other.m_position) {}
	// name: inferred - expanded in 0x48b590, 0x494650 and 0x4a24d0. Written out: the exe reads the start of the array again after each of these
	RingBufferIterator &operator=(const RingBufferIterator &other)
	{
		m_position = other.m_position;
		m_elements = other.m_elements;
		return *this;
	}
	T &operator*() const { return *m_position; }
	bool operator==(const RingBufferIterator &other) const { return m_position == other.m_position; }
	bool operator!=(const RingBufferIterator &other) const { return m_position != other.m_position; }
	RingBufferIterator &operator++()
	{
		m_position++;
		if (m_position == m_elements->m_end)
			m_position = m_elements->m_begin;
		return *this;
	}
	RingBufferIterator &operator--()
	{
		if (m_position == m_elements->m_begin)
			m_position = m_elements->m_end;
		m_position--;
		return *this;
	}

	FixedArray<T, N + 1> *m_elements;	// +0x00
	T *m_position;						// +0x04
};

// name: inferred - array that is used in a circle, elements are added at the end and taken from the start. One place always stays free
template <class T, int N> class RingBuffer
{
public:
	RingBuffer()
		: m_count(0)
	{
		m_elements.Resize(N + 1);
		m_first = RingBufferIterator<T, N>(&m_elements, m_elements.m_begin);
		m_last = RingBufferIterator<T, N>(&m_elements, m_elements.m_begin);
	}
	// name: inferred - the positions by value, 0x4a1160 and 0x4a1cc0 load both members before they store one
	RingBufferIterator<T, N> GetBegin() const { return m_first; }
	RingBufferIterator<T, N> GetEnd() const { return m_last; }

	void Clear()
	{
		m_first = RingBufferIterator<T, N>(&m_elements, m_elements.m_begin);
		m_last = RingBufferIterator<T, N>(&m_elements, m_elements.m_begin);
		m_count = 0;
	}
	unsigned int GetCount() const { return m_count; }
	T &GetFirst() const { return *m_first; }
	// name: inferred - counts from the first one, expanded in 0x4a1320 and 0x4a26e0
	T &operator[](int index) const
	{
		RingBufferIterator<T, N> position = m_first;
		for (; index > 0; index--)
			++position;
		return *position;
	}
	// name: inferred - the oldest value makes room for a new one when all places are taken, 0x48b5f0
	// evidence: 0x0044c350 and 0x00494800 expand it. Only likely: a plain form that matches replaces it
	__forceinline void Add(const T &value)
	{
		*m_last = value;
		++m_last;
		if (m_count == N)
			++m_first;
		else
			m_count++;
	}
	// name: inferred - before the first one, the last value is lost when all places are taken
	// evidence: 0x0044c350 expands it, the only place in the exe. Only likely: a plain form that matches replaces it
	__forceinline void AddFirst(const T &value)
	{
		--m_first;
		*m_first = value;
		if (m_count == N)
			--m_last;
		else
			m_count++;
	}
	bool IsEmpty() const { return m_first == m_last; }
	void Push(const T &element)
	{
		*m_last = element;
		++m_last;
		m_count++;
	}
	// name: inferred - keeps the element that was written behind the last one
	void Grow()
	{
		++m_last;
		m_count++;
	}
	void Pop()
	{
		if (m_first != m_last)
		{
			++m_first;
			m_count--;
		}
	}

	unsigned int m_count;						// +0x00
	FixedArray<T, N + 1> m_elements;	// +0x04
	RingBufferIterator<T, N> m_first;					// behind the elements
	RingBufferIterator<T, N> m_last;					// behind m_first
};

// name: inferred - average of the last N values
// INSTANCE: FLATOUT 0x0048b590 ??0?$RunningAverage@$0CI@@@QAE@XZ
// INSTANCE: FLATOUT 0x0048b5f0 ?Add@?$RunningAverage@$0CI@@@QAEXG@Z
// INSTANCE: FLATOUT 0x0048b670 ??0?$RunningAverage@$04@@QAE@XZ
// INSTANCE: FLATOUT 0x0048b6d0 ?Add@?$RunningAverage@$04@@QAEXG@Z
// INSTANCE: FLATOUT 0x0048b750 ??0?$RunningAverage@$09@@QAE@XZ
// INSTANCE: FLATOUT 0x0048b7b0 ?Add@?$RunningAverage@$09@@QAEXG@Z
// INSTANCE: FLATOUT 0x0048b830 ??0?$RunningAverage@$0BE@@@QAE@XZ
// INSTANCE: FLATOUT 0x0048b890 ?Add@?$RunningAverage@$0BE@@@QAEXG@Z
template <int N> class RunningAverage
{
public:
	RunningAverage() { Clear(); }

	void Clear()
	{
		m_values.Clear();
		m_average = m_sum = 0;
	}
	void Add(unsigned short value)
	{
		m_sum += value;
		if (m_values.GetCount() == m_size)
		{
			m_sum -= m_values.GetFirst();
			m_average = m_sum / N;
		}
		m_values.Add(value);
	}

	RingBuffer<unsigned short, N> m_values;	// +0x00
	unsigned int m_average;
	unsigned int m_sum;
	unsigned int m_size;	// not set by the constructor
};

#endif
