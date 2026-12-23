// Sorting by a key of type float.
// File name: inferred (0x4d9100 sorts with four passes of 256 values).
#ifndef RADIXSORT_H
#define RADIXSORT_H

// name: inferred - 0x4d9100 keeps the bits of a key and its value together
struct RadixSortEntry
{
	unsigned int m_key;		// +0x0
	void *m_value;			// +0x4
};

void RadixSort(const float *keys, void **values, unsigned int count, int descending);	// 0x004d9100

#endif
