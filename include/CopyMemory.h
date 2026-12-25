// Copies memory with the routine that fits the processor.
// File name: inferred (0x4d96c0, 0x4d98a0 and 0x4d9e30 belong together, everybody else calls through the pointer).
#ifndef COPYMEMORY_H
#define COPYMEMORY_H

// name: inferred - called through a pointer in 0x4fa7e0 and 0x4ff150 with (destination, source, size)
typedef void *(*CopyMemoryFunction)(void *destination, const void *source, unsigned int size);
extern CopyMemoryFunction g_copyMemory;	// 0x00694368

// name: inferred - copies with MMX instructions, not written: inline assembly
void *CopyMemoryMmx(void *destination, const void *source, unsigned int size);	// 0x004d96c0
// name: inferred - the first call through the pointer, chooses the routine and calls it
void *CopyMemoryFirst(void *destination, const void *source, unsigned int size);	// 0x004d98a0
// name: inferred - what the processor can do, not written: inline assembly (cpuid)
unsigned char GetProcessorFeatures();	// 0x004d9e30

#endif
