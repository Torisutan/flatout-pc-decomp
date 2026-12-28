// Growable array.
// File name: inferred (0x4114e0 and 0x428dd0 are the same growth code for elements of 84 and 56 bytes).
#ifndef ARRAY_H
#define ARRAY_H

#include "CopyMemory.h"
#include <stdlib.h>
#include <string.h>
#include <new>

extern "C" void *memmove(void *destination, const void *source, size_t size);	// 0x005e62a0

// name: inferred - three pointers. Not std::vector: 0x4114e0 grows the storage with realloc.
template <class T> class Array
{
public:
	Array() : m_begin(NULL), m_end(NULL), m_storageEnd(NULL) {}
	// name: inferred - copies the elements, not the storage
	// evidence: 0x004565c0 and 0x00480530 (m_frames) expand it, there is no copy of its own that is called. Only likely: a plain form that matches replaces it
	__forceinline Array(const Array &array) : m_begin(NULL), m_end(NULL), m_storageEnd(NULL) { *this = array; }
	// name: inferred - with room for so many elements, expanded in 0x4918e0
	explicit Array(unsigned int capacity) : m_begin(NULL), m_end(NULL), m_storageEnd(NULL)
	{
		m_begin = (T *)realloc(m_begin, capacity * sizeof(T));
		m_end = m_begin;
		m_storageEnd = m_begin + capacity;
	}
	~Array() { free(m_begin); }

	// evidence: 0x00480530 and 0x004828f0 expand it, as do 0x4565c0, 0x480640 and 0x4809b0: nine times in all, there is no copy of its own that is called
	__forceinline Array &operator=(const Array &array)
	{
		unsigned int count = array.GetCount();
		Resize(count);
		if (count)
			g_copyMemory(m_begin, array.m_begin, count * sizeof(T));
		return *this;
	}

	unsigned int GetCount() const { return m_end - m_begin; }
	unsigned int GetCapacity() const { return m_storageEnd - m_begin; }
	// evidence: the loader 0x4ca150 is not optimized and calls plain inline functions, but this is expanded in it, as in 0x4f98d0 and 0x4f9b20
	__forceinline T &operator[](unsigned int index) { return m_begin[index]; }
	void Clear() { m_end = m_begin; }

	// name: inferred - never makes the storage smaller, expanded in 0x4f9530 (4 elements) and 0x4fee50 (64 elements)
	void Reserve(unsigned int count)
	{
		unsigned int size = count * sizeof(T);
		if ((unsigned int)((char *)m_storageEnd - (char *)m_begin) < size)
		{
			unsigned int used = (char *)m_end - (char *)m_begin;
			m_begin = (T *)realloc(m_begin, size);
			m_end = (T *)((char *)m_begin + used);
			m_storageEnd = (T *)((char *)m_begin + size);
		}
	}

	// name: inferred - the new elements keep what the storage holds, expanded in 0x47f4c0, 0x482b80 and 0x482be0
	// evidence: 0x0047f4c0 and 0x0047ff20 expand it, just above the limit for a program of this size, only likely: a plain form that matches replaces it
	__forceinline void Resize(unsigned int count)
	{
		if ((unsigned int)(m_storageEnd - m_begin) < count)
			Reserve(count);
		m_end = m_begin + count;
	}

	// INSTANCE: FLATOUT 0x004114e0 ?Grow@?$Array@USong@@@@QAEXXZ
	// INSTANCE: FLATOUT 0x00428dd0 ?Grow@?$Array@UContact@@@@QAEXXZ
	// INSTANCE: FLATOUT 0x004f9e30 ?Grow@?$Array@PAVBfsArchive@@@@QAEXXZ
	// INSTANCE: FLATOUT 0x004f9e30 ?Grow@?$Array@PAVMaterial@@@@QAEXXZ
	// INSTANCE: FLATOUT 0x004f9e30 ?Grow@?$Array@PAUDrawCall@@@@QAEXXZ
	// INSTANCE: FLATOUT 0x004f9e30 ?Grow@?$Array@PBG@@QAEXXZ
	// INSTANCE: FLATOUT 0x004f9e80 ?Grow@?$Array@UBfsRequest@@@@QAEXXZ
	// INSTANCE: FLATOUT 0x004ff610 ?Grow@?$Array@UZlibBlock@@@@QAEXXZ
	// INSTANCE: FLATOUT 0x004e1fe0 ?Grow@?$Array@UMenuItem@@@@QAEXXZ
	// name: inferred - half as much again, at least two elements, 0x4f9e30, 0x4f9e80, 0x4ff610
	void Grow()
	{
		unsigned int count = GetCount();
		Reserve(count <= 1 ? 2 : count * 3 / 2);
	}

	// name: inferred - expanded in 0x4f9700, 0x4f9aa0 and 0x4ff4f0
	// evidence: expanded in the loader 0x4ca150 as well, which is not optimized, and in 0x4f9700 and 0x4ff4f0
	__forceinline void Add(const T &element)
	{
		if (m_storageEnd == m_end)
			Grow();
		new (m_end++) T(element);
	}

	// name: inferred - expanded in 0x4ff560, where the begin is read again behind it
	void RemoveLast() { --m_end; }

	// name: inferred - closes the gap with memmove, expanded in 0x4f9b20, 0x4f9be0 and 0x4ff560
	void Remove(T *element)
	{
		T *end = m_end;
		unsigned int size = (char *)end - (char *)element;
		if (size > sizeof(T))
			memmove(element, element + 1, size - sizeof(T));
		m_end = end - 1;
	}

	// name: inferred - moves the elements behind the place, expanded in 0x491bd0
	void Insert(T *position, const T &element)
	{
		unsigned int offset = (char *)position - (char *)m_begin;
		unsigned int used = (char *)m_end - (char *)m_begin;
		if (m_storageEnd == m_end)
			Grow();
		position = (T *)((char *)m_begin + offset);
		if (offset < used)
			memmove(position + 1, position, used - offset);
		*position = element;
		m_end++;
	}

	T *m_begin;			// +0x00
	T *m_end;			// +0x04
	T *m_storageEnd;	// +0x08
};

// The loops of the compiler that construct and destroy the elements of a plain array
// INSTANCE: FLATOUT 0x00403720 ??_H@YGXPAXIHP6EPAX0@Z@Z
// INSTANCE: FLATOUT 0x004036e0 ??_I@YGXPAXIHP6EX0@Z@Z

#endif
