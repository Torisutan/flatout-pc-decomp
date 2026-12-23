// Libraries of Lua 5.0.2 as the game opens them.
// File name: inferred (see BaseLibrary.cpp).
#ifndef LUALIBRARY_H
#define LUALIBRARY_H

#include "LuaScript.h"

extern "C"
{
#include <lualib.h>

int luaopen_base(lua_State *L);	// 0x00511560

// name: sdk - functions of lmathlib.c
int math_abs(lua_State *L);		// 0x004d7d40
int math_sin(lua_State *L);		// 0x004d7d70
int math_cos(lua_State *L);		// 0x004d7da0
int math_tan(lua_State *L);		// 0x004d7dd0
int math_asin(lua_State *L);	// 0x004d7e00
int math_acos(lua_State *L);	// 0x004d7e30
int math_atan(lua_State *L);	// 0x004d7e70
int math_atan2(lua_State *L);	// 0x004d7ea0
int math_ceil(lua_State *L);	// 0x004d7ee0
int math_floor(lua_State *L);	// 0x004d7f10
int math_mod(lua_State *L);		// 0x004d7f40
int math_sqrt(lua_State *L);	// 0x004d7f90
int math_pow(lua_State *L);		// 0x004d7fc0
int math_log(lua_State *L);		// 0x004d8010
int math_log10(lua_State *L);	// 0x004d8040
int math_exp(lua_State *L);		// 0x004d8070
int math_deg(lua_State *L);		// 0x004d80b0
int math_rad(lua_State *L);		// 0x004d80e0
int math_frexp(lua_State *L);	// 0x004d8110
int math_ldexp(lua_State *L);	// 0x004d8160
int math_min(lua_State *L);		// 0x004d81b0
int math_max(lua_State *L);		// 0x004d8220
int math_random(lua_State *L);	// 0x004d8290
int math_randomseed(lua_State *L);	// 0x00618e80
}

extern const luaL_reg g_mathFunctions[];	// 0x0065ada0

// name: string - functions the game adds to the base library or puts in their place
int collectgarbage(lua_State *L);	// 0x004d5f10
int dofile(lua_State *L);			// 0x004d5f40
int loadfile(lua_State *L);			// 0x004d5f80
int getplatform(lua_State *L);		// 0x004d6010

#endif
