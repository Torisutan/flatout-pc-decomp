// Growable array.
// File name: inferred (0x4114e0 and 0x428dd0 are the same growth code for elements of 84 and 56 bytes).
#ifndef ARRAY_H
#define ARRAY_H

// name: inferred - three pointers. Not std::vector: 0x4114e0 grows the storage with realloc.
// Incomplete: adding elements, construction and destruction are not written yet.
template <class T> class Array
{
public:
	unsigned int GetCount() const { return m_end - m_begin; }
	T &operator[](unsigned int index) { return m_begin[index]; }

	T *m_begin;			// +0x00
	T *m_end;			// +0x04
	T *m_storageEnd;	// +0x08
};

#endif
