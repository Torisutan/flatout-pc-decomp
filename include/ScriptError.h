// Messages about errors in scripts.
// File name: inferred (0x4d7c00 is the error function that 0x4d5ad0 gives to lua_pcall).
#ifndef SCRIPTERROR_H
#define SCRIPTERROR_H

#include "LuaScript.h"

int ReportScriptError(lua_State *L);	// 0x004d7c00
int PushTraceback(lua_State *L);		// 0x004d84a0

#endif
