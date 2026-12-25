// File name: inferred, see CopyMemory.h.
// Not written: 0x4d96c0 (MMX) and 0x4d9e30 (cpuid), inline assembly in the original.
#include <stddef.h>
#include "CopyMemory.h"

CopyMemoryFunction g_copyMemory = CopyMemoryFirst;

// FUNCTION: FLATOUT 0x004d98a0
// name: inferred - the pointer to the copy routine begins here. The exe has no other routine for a processor without these features
void *CopyMemoryFirst(void *destination, const void *source, unsigned int size)
{
	g_copyMemory = GetProcessorFeatures() & 0x14 ? CopyMemoryMmx : NULL;
	return g_copyMemory(destination, source, size);
}
