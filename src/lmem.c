// Memory of Lua 5.0.2, taken from the heap of the scripts.
// Contains code from Lua, Copyright (C) 2003-2004 Tecgraf, PUC-Rio, MIT license.
#include "../src/ldebug.h"
#include "../src/ldo.h"
#include "../src/lmem.h"
#include "../src/lstate.h"
#include "LuaAllocator.h"

#define MINSIZEARRAY 4

// FUNCTION: FLATOUT 0x004d6ff0
// name: sdk - lmem.c of Lua 5.0.2, unchanged
void *luaM_growaux(lua_State *L, void *block, int *size, int size_elems, int limit, const char *errormsg)
{
	void *newblock;
	int newsize = (*size) * 2;
	if (newsize < MINSIZEARRAY)
		newsize = MINSIZEARRAY;
	else if (*size >= limit / 2)
	{
		if (*size < limit - MINSIZEARRAY)
			newsize = limit;
		else
			luaG_runerror(L, errormsg);
	}
	newblock = luaM_realloc(L, block, cast(lu_mem, *size) * cast(lu_mem, size_elems), cast(lu_mem, newsize) * cast(lu_mem, size_elems));
	*size = newsize;
	return newblock;
}

// FUNCTION: FLATOUT 0x004d7060
// name: sdk - lmem.c of Lua 5.0.2, changed: a new block does not go through realloc, all memory comes from the heap of the scripts
void *luaM_realloc(lua_State *L, void *block, lu_mem oldsize, lu_mem size)
{
	if (size == 0)
	{
		if (block != NULL)
		{
			FreeLuaMemory(block, oldsize);
			block = NULL;
		}
		else
			return NULL;
	}
	else if (size >= MAX_SIZET)
		luaG_runerror(L, "memory allocation error: block too big");
	else
	{
		if (block == NULL)
			block = AllocLuaMemory(size);
		else
			block = ReallocLuaMemory(block, oldsize, size);
		if (block == NULL)
		{
			if (L)
				luaD_throw(L, LUA_ERRMEM);
			else
				return NULL;
		}
	}
	if (L)
	{
		G(L)->nblocks -= oldsize;
		G(L)->nblocks += size;
	}
	return block;
}
