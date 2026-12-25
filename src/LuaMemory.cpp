// File name: inferred, see LuaMemory.h.
#include "LuaMemory.h"

Heap g_luaHeap(0x300000, 0);

// FUNCTION: FLATOUT 0x004d6fa0
// name: inferred - luaM_realloc 0x4d7060 calls it for a new block
void *AllocLuaMemory(unsigned int size)
{
	return g_luaHeap.Alloc(size);
}

// FUNCTION: FLATOUT 0x004d6fd0
// name: inferred - luaM_realloc 0x4d7060 calls it for a block with another size
void *ReallocLuaMemory(void *memory, unsigned int oldSize, unsigned int newSize)
{
	return g_luaHeap.Realloc(memory, oldSize, newSize);
}

// FUNCTION: FLATOUT 0x004d6fe0
// name: inferred - luaM_realloc 0x4d7060 calls it when nothing is left of a block
void FreeLuaMemory(void *memory, unsigned int size)
{
	g_luaHeap.Free(memory, size);
}
