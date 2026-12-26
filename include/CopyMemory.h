// Copies memory with the routine that fits the processor.
// File name: inferred (0x4d96c0, 0x4d98a0 and 0x4d9e30 belong together, everybody else calls through the pointer).
#ifndef COPYMEMORY_H
#define COPYMEMORY_H

// name: inferred - called through a pointer in 0x4fa7e0 and 0x4ff150 with (destination, source, size)
typedef void *(*CopyMemoryFunction)(void *destination, const void *source, unsigned int size);
extern CopyMemoryFunction g_copyMemory;	// 0x00694368

// name: inferred - copies with MMX instructions
void *CopyMemoryMmx(void *destination, const void *source, unsigned int size);	// 0x004d96c0
// name: inferred - the first call through the pointer, chooses the routine and calls it
void *CopyMemoryFirst(void *destination, const void *source, unsigned int size);	// 0x004d98a0
// name: inferred - from the bits that cpuid gives for them
enum
{
	PROCESSOR_MMX = 0x1,
	PROCESSOR_3DNOW = 0x2,
	PROCESSOR_SSE = 0x4,
	PROCESSOR_SSE2 = 0x8,
	PROCESSOR_MMX_EXT = 0x10,
	PROCESSOR_3DNOW_EXT = 0x20
};
extern unsigned int g_processorFeatures;	// 0x0069436c, 0x80000000 until the processor was asked
// name: inferred - what the processor can do, asked once
unsigned char GetProcessorFeatures();	// 0x004d9e30

#endif
