// Memory of the scripts.
// File name: inferred (0x4d6fa0..0x4d6fe9 stand in front of the heap 0x695054, only lmem.c of Lua calls them).
#ifndef LUAMEMORY_H
#define LUAMEMORY_H

#include "Memory.h"

extern Heap g_luaHeap;	// 0x00695054

void *AllocLuaMemory(unsigned int size);	// 0x004d6fa0
void *ReallocLuaMemory(void *memory, unsigned int oldSize, unsigned int newSize);	// 0x004d6fd0
void FreeLuaMemory(void *memory, unsigned int size);	// 0x004d6fe0

#endif
