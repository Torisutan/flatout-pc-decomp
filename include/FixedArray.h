// Array with room for a fixed number of elements.
// File name: inferred (0x4974c0, 0x494c00 and 0x4a1160 set up the same three pointers to storage behind them).
#ifndef FIXEDARRAY_H
#define FIXEDARRAY_H

#include "Array.h"
#include <algorithm>
#include <new>

// name: inferred - three pointers like Array, but the elements lie in the object itself (0x4974c0 sets the end to the byte after them)
template <class T, int N> class FixedArray
{
public:
	FixedArray()
	{
		m_begin = m_elements;
		m_end = m_elements;
		m_storageEnd = m_elements + N;
	}

	// name: inferred - expanded in 0x48b590: the new elements keep what is in the memory
	void Resize(unsigned int count) { m_end = GetBegin() + count; }

	T *GetBegin() const { return m_begin; }
	T *GetEnd() const { return m_end; }
	unsigned int GetCount() const { return GetEnd() - GetBegin(); }
	T &operator[](unsigned int index) const { return GetBegin()[index]; }
	T *Find(const T &element) const { return std::find(m_begin, m_end, element); }	// expanded in 0x4a4640
	bool IsEmpty() const { return m_end == m_begin; }
	T &GetLast() const { return m_end[-1]; }
	void RemoveLast() { m_end--; }
	void Clear() { m_end = m_begin; }
	void Add(const T &element) { new (m_end++) T(element); }

	// name: inferred - closes the gap with memmove like Array::Remove, expanded in 0x498300 and 0x499940
	void Remove(T *element)
	{
		T *end = m_end;
		unsigned int size = (char *)end - (char *)element;
		if (size > sizeof(T))
			memmove(element, element + 1, size - sizeof(T));
		m_end = end - 1;
	}

	T *m_begin;			// +0x00
	T *m_end;			// +0x04
	T *m_storageEnd;	// +0x08
	T m_elements[N];	// +0x0C
};

#endif
