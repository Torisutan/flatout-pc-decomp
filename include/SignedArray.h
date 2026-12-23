// Growable array that counts with signed numbers.
// File name: inferred (0x508490 and 0x508e20 use it for the shaders).
#ifndef SIGNEDARRAY_H
#define SIGNEDARRAY_H

#include <stdlib.h>

// name: inferred - three pointers as in Array, but the comparisons are signed and the first storage is for four elements, see 0x508490
template <class T> class SignedArray
{
public:
	SignedArray() : m_begin(NULL), m_end(NULL), m_storageEnd(NULL) {}
	~SignedArray() { free(m_begin); }

	int GetCount() const { return m_end - m_begin; }
	T &operator[](int index) { return m_begin[index]; }
	void Clear() { m_end = m_begin; }

	// name: inferred - never makes the storage smaller, expanded in 0x508490
	void Reserve(int capacity)
	{
		if (m_storageEnd - m_begin < capacity)
		{
			int count = GetCount();
			m_begin = (T *)realloc(m_begin, capacity * sizeof(T));
			m_end = m_begin + count;
			m_storageEnd = m_begin + capacity;
		}
	}

	// name: inferred - half as much again, at least four elements, expanded in 0x508490
	void Add(const T &element)
	{
		if (m_storageEnd == m_end)
			Reserve(GetCount() < 4 ? 4 : GetCount() * 3 / 2);
		*m_end = element;
		m_end++;
	}

	T *m_begin;			// +0x00
	T *m_end;			// +0x04
	T *m_storageEnd;	// +0x08
};

#endif
