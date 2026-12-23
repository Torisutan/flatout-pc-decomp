// File name: inferred (0x5033a0 alone).
#include "Bfs.h"

// FUNCTION: FLATOUT 0x005033a0
// name: inferred - decoding half of "Block TEA" (Wheeler and Needham, "Tea extensions", 1997) with its constant 0x9e3779b9 and 6 + 52 / n rounds
void DecryptBlock(unsigned int *data, const unsigned int *key, unsigned int count)
{
	if (count)
	{
		unsigned int sum = (6 + 52 / count) * 0x9e3779b9;
		while (sum)
		{
			unsigned int e = (sum >> 2) & 3;
			unsigned int z;
			unsigned int p;
			for (p = count - 1; p > 0; p--)
			{
				z = data[p - 1];
				data[p] -= (z << 4 ^ z >> 5) + z ^ key[p & 3 ^ e] + sum;
			}
			z = data[count - 1];
			data[0] -= (z << 4 ^ z >> 5) + z ^ key[p & 3 ^ e] + sum;
			sum -= 0x9e3779b9;
		}
	}
}
