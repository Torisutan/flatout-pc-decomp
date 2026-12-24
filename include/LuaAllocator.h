// Memory functions that lmem.c of Lua calls.
// File name: inferred (0x4d6fa0..0x4d6fe9 stand in front of the heap 0x695054, only lmem.c of Lua calls them).
#ifndef LUAALLOCATOR_H
#define LUAALLOCATOR_H

#ifdef __cplusplus
extern "C"
{
#endif

void *AllocLuaMemory(unsigned int size);	// 0x004d6fa0
void *ReallocLuaMemory(void *memory, unsigned int oldSize, unsigned int newSize);	// 0x004d6fd0
void FreeLuaMemory(void *memory, unsigned int size);	// 0x004d6fe0

#ifdef __cplusplus
}
#endif

#endif
