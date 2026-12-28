// Sorting by a key of 32 bits.
// File name: inferred, see RadixSort.h.
#include <malloc.h>
#include <string.h>
#include "RadixSort.h"

// FUNCTION: FLATOUT 0x004d9100
// name: inferred - sorts the values by their keys, one pass for each byte of the key
void RadixSort(const float *keys, void **values, unsigned int count, int descending)
{
	RadixSortEntry *entries = (RadixSortEntry *)_alloca(count * sizeof(RadixSortEntry));
	RadixSortEntry *sorted = (RadixSortEntry *)_alloca(count * sizeof(RadixSortEntry));
	int positions[4][256];
	unsigned int i;
	memset(positions, 0, sizeof(positions));
	if (descending)
	{
		for (i = 0; i < count; i++)
		{
			unsigned int bits = *(const unsigned int *)&keys[i];
			unsigned int key = bits ^ (((bits >> 31) - 1) & 0x7FFFFFFF);
			entries[i].m_value = values[i];
			entries[i].m_key = key;
			unsigned int byte0 = key & 0xFF;
			unsigned int byte1 = (key >> 8) & 0xFF;
			unsigned int byte2 = (key >> 16) & 0xFF;
			unsigned int byte3 = key >> 24;
			positions[0][byte0]++;
			positions[1][byte1]++;
			positions[2][byte2]++;
			positions[3][byte3]++;
		}
	}
	else
	{
		for (i = 0; i < count; i++)
		{
			unsigned int bits = *(const unsigned int *)&keys[i];
			unsigned int key = bits ^ (((int)bits >> 31) | 0x80000000);
			entries[i].m_value = values[i];
			entries[i].m_key = key;
			unsigned int byte0 = key & 0xFF;
			unsigned int byte1 = (key >> 8) & 0xFF;
			unsigned int byte2 = (key >> 16) & 0xFF;
			unsigned int byte3 = key >> 24;
			positions[0][byte0]++;
			positions[1][byte1]++;
			positions[2][byte2]++;
			positions[3][byte3]++;
		}
	}

	// the counters become the place before the first entry of each value
	int sum0, sum1, sum2, sum3;
	sum0 = sum1 = sum2 = sum3 = 0;
	for (i = 0; i < 256; i++)
	{
		int next0 = positions[0][i] + sum0;
		int next1 = positions[1][i] + sum1;
		int next2 = positions[2][i] + sum2;
		int next3 = positions[3][i] + sum3;
		positions[0][i] = sum0 - 1;
		positions[1][i] = sum1 - 1;
		positions[2][i] = sum2 - 1;
		positions[3][i] = sum3 - 1;
		sum0 = next0;
		sum1 = next1;
		sum2 = next2;
		sum3 = next3;
	}
	for (i = 0; i < count; i++)
	{
		unsigned int key = entries[i].m_key;
		unsigned int byte = key & 0xFF;
		int index = positions[0][byte] + 1;
		positions[0][byte] = index;
		sorted[index].m_key = key;
		sorted[index].m_value = entries[i].m_value;
	}
	for (i = 0; i < count; i++)
	{
		unsigned int key = sorted[i].m_key;
		unsigned int byte = (key >> 8) & 0xFF;
		int index = positions[1][byte] + 1;
		positions[1][byte] = index;
		entries[index].m_key = key;
		entries[index].m_value = sorted[i].m_value;
	}
	for (i = 0; i < count; i++)
	{
		unsigned int key = entries[i].m_key;
		unsigned int byte = (key >> 16) & 0xFF;
		int index = positions[2][byte] + 1;
		positions[2][byte] = index;
		sorted[index].m_key = key;
		sorted[index].m_value = entries[i].m_value;
	}
	for (i = 0; i < count; i++)
	{
		unsigned int byte = sorted[i].m_key >> 24;
		int index = positions[3][byte] + 1;
		positions[3][byte] = index;
		values[index] = sorted[i].m_value;
	}
}

// FUNCTION: FLATOUT 0x004d93e0
// name: inferred - the same as 0x4d9100 for whole numbers
void RadixSort(const unsigned int *keys, void **values, unsigned int count, int descending)
{
	RadixSortEntry *entries = (RadixSortEntry *)_alloca(count * sizeof(RadixSortEntry));
	RadixSortEntry *sorted = (RadixSortEntry *)_alloca(count * sizeof(RadixSortEntry));
	int positions[4][256];
	unsigned int i;
	memset(positions, 0, sizeof(positions));
	if (descending)
	{
		for (i = 0; i < count; i++)
		{
			unsigned int key = ~keys[i];
			entries[i].m_value = values[i];
			entries[i].m_key = key;
			unsigned int byte0 = key & 0xFF;
			unsigned int byte1 = (key >> 8) & 0xFF;
			unsigned int byte2 = (key >> 16) & 0xFF;
			unsigned int byte3 = key >> 24;
			positions[0][byte0]++;
			positions[1][byte1]++;
			positions[2][byte2]++;
			positions[3][byte3]++;
		}
	}
	else
	{
		for (i = 0; i < count; i++)
		{
			unsigned int key = keys[i];
			entries[i].m_value = values[i];
			entries[i].m_key = key;
			unsigned int byte0 = key & 0xFF;
			unsigned int byte1 = (key >> 8) & 0xFF;
			unsigned int byte2 = (key >> 16) & 0xFF;
			unsigned int byte3 = key >> 24;
			positions[0][byte0]++;
			positions[1][byte1]++;
			positions[2][byte2]++;
			positions[3][byte3]++;
		}
	}

	// the counters become the place before the first entry of each value
	int sum0, sum1, sum2, sum3;
	sum0 = sum1 = sum2 = sum3 = 0;
	for (i = 0; i < 256; i++)
	{
		int next0 = positions[0][i] + sum0;
		int next1 = positions[1][i] + sum1;
		int next2 = positions[2][i] + sum2;
		int next3 = positions[3][i] + sum3;
		positions[0][i] = sum0 - 1;
		positions[1][i] = sum1 - 1;
		positions[2][i] = sum2 - 1;
		positions[3][i] = sum3 - 1;
		sum0 = next0;
		sum1 = next1;
		sum2 = next2;
		sum3 = next3;
	}
	for (i = 0; i < count; i++)
	{
		unsigned int key = entries[i].m_key;
		unsigned int byte = key & 0xFF;
		int index = positions[0][byte] + 1;
		positions[0][byte] = index;
		sorted[index].m_key = key;
		sorted[index].m_value = entries[i].m_value;
	}
	for (i = 0; i < count; i++)
	{
		unsigned int key = sorted[i].m_key;
		unsigned int byte = (key >> 8) & 0xFF;
		int index = positions[1][byte] + 1;
		positions[1][byte] = index;
		entries[index].m_key = key;
		entries[index].m_value = sorted[i].m_value;
	}
	for (i = 0; i < count; i++)
	{
		unsigned int key = entries[i].m_key;
		unsigned int byte = (key >> 16) & 0xFF;
		int index = positions[2][byte] + 1;
		positions[2][byte] = index;
		sorted[index].m_key = key;
		sorted[index].m_value = entries[i].m_value;
	}
	for (i = 0; i < count; i++)
	{
		unsigned int byte = sorted[i].m_key >> 24;
		int index = positions[3][byte] + 1;
		positions[3][byte] = index;
		values[index] = sorted[i].m_value;
	}
}
