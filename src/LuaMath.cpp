// The mathematics library of Lua 5.0.2 with the random numbers of the game.
// File name: inferred (lmathlib.c of Lua 5.0.2, only the functions here differ from it).
// Contains code from Lua, Copyright (C) 2003-2004 Tecgraf, PUC-Rio, MIT license.
#include "LuaLibrary.h"
#include "Random.h"
#include <math.h>

const luaL_reg g_mathFunctions[] =
{
	{ "abs", math_abs },
	{ "sin", math_sin },
	{ "cos", math_cos },
	{ "tan", math_tan },
	{ "asin", math_asin },
	{ "acos", math_acos },
	{ "atan", math_atan },
	{ "atan2", math_atan2 },
	{ "ceil", math_ceil },
	{ "floor", math_floor },
	{ "mod", math_mod },
	{ "frexp", math_frexp },
	{ "ldexp", math_ldexp },
	{ "sqrt", math_sqrt },
	{ "min", math_min },
	{ "max", math_max },
	{ "log", math_log },
	{ "log10", math_log10 },
	{ "exp", math_exp },
	{ "deg", math_deg },
	{ "pow", math_pow },
	{ "rad", math_rad },
	{ "random", math_random },
	{ "randomseed", math_randomseed },
	{ NULL, NULL }
};

// FUNCTION: FLATOUT 0x004d7d40
// name: sdk - lmathlib.c of Lua 5.0.2
int math_abs(lua_State *L)
{
	lua_pushnumber(L, fabsf(luaL_checknumber(L, 1)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d7d70
// name: sdk - lmathlib.c of Lua 5.0.2, the sine is a cosine as everywhere in the game
int math_sin(lua_State *L)
{
	lua_pushnumber(L, cosf(luaL_checknumber(L, 1) - 1.5707964f));
	return 1;
}

// FUNCTION: FLATOUT 0x004d7da0
// name: sdk - lmathlib.c of Lua 5.0.2
int math_cos(lua_State *L)
{
	lua_pushnumber(L, cosf(luaL_checknumber(L, 1)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d7dd0
// name: sdk - lmathlib.c of Lua 5.0.2
int math_tan(lua_State *L)
{
	lua_pushnumber(L, tanf(luaL_checknumber(L, 1)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d7e00
// name: sdk - lmathlib.c of Lua 5.0.2
int math_asin(lua_State *L)
{
	lua_pushnumber(L, asinf(luaL_checknumber(L, 1)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d7e30
// name: sdk - lmathlib.c of Lua 5.0.2, the arc cosine is made from the arc sine
int math_acos(lua_State *L)
{
	lua_pushnumber(L, 1.5707964f - asinf(luaL_checknumber(L, 1)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d7e70
// name: sdk - lmathlib.c of Lua 5.0.2
int math_atan(lua_State *L)
{
	lua_pushnumber(L, atanf(luaL_checknumber(L, 1)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d7ea0
// name: sdk - lmathlib.c of Lua 5.0.2
int math_atan2(lua_State *L)
{
	lua_pushnumber(L, atan2f(luaL_checknumber(L, 1), luaL_checknumber(L, 2)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d7ee0
// name: sdk - lmathlib.c of Lua 5.0.2
int math_ceil(lua_State *L)
{
	lua_pushnumber(L, ceilf(luaL_checknumber(L, 1)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d7f10
// name: sdk - lmathlib.c of Lua 5.0.2
int math_floor(lua_State *L)
{
	lua_pushnumber(L, floorf(luaL_checknumber(L, 1)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d7f40
// name: sdk - lmathlib.c of Lua 5.0.2
int math_mod(lua_State *L)
{
	lua_pushnumber(L, fmodf(luaL_checknumber(L, 1), luaL_checknumber(L, 2)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d7f90
// name: sdk - lmathlib.c of Lua 5.0.2
int math_sqrt(lua_State *L)
{
	lua_pushnumber(L, sqrtf(luaL_checknumber(L, 1)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d7fc0
// name: sdk - lmathlib.c of Lua 5.0.2
int math_pow(lua_State *L)
{
	lua_pushnumber(L, powf(luaL_checknumber(L, 1), luaL_checknumber(L, 2)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d8010
// name: sdk - lmathlib.c of Lua 5.0.2
int math_log(lua_State *L)
{
	lua_pushnumber(L, logf(luaL_checknumber(L, 1)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d8040
// name: sdk - lmathlib.c of Lua 5.0.2
int math_log10(lua_State *L)
{
	lua_pushnumber(L, log10f(luaL_checknumber(L, 1)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d8070
// name: sdk - lmathlib.c of Lua 5.0.2
int math_exp(lua_State *L)
{
	lua_pushnumber(L, expf(luaL_checknumber(L, 1)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d80b0
// name: sdk - lmathlib.c of Lua 5.0.2
int math_deg(lua_State *L)
{
	lua_pushnumber(L, luaL_checknumber(L, 1) * (float)(180.0 / 3.14159265358979323846));
	return 1;
}

// FUNCTION: FLATOUT 0x004d80e0
// name: sdk - lmathlib.c of Lua 5.0.2
int math_rad(lua_State *L)
{
	lua_pushnumber(L, luaL_checknumber(L, 1) * (3.1415927f / 180.0f));
	return 1;
}

// FUNCTION: FLATOUT 0x004d8110
// name: sdk - lmathlib.c of Lua 5.0.2
int math_frexp(lua_State *L)
{
	int e;
	lua_pushnumber(L, frexpf(luaL_checknumber(L, 1), &e));
	lua_pushnumber(L, (lua_Number)e);
	return 2;
}

// FUNCTION: FLATOUT 0x004d8160
// name: sdk - lmathlib.c of Lua 5.0.2
int math_ldexp(lua_State *L)
{
	lua_pushnumber(L, ldexpf(luaL_checknumber(L, 1), luaL_checkint(L, 2)));
	return 1;
}

// FUNCTION: FLATOUT 0x004d81b0
// name: sdk - lmathlib.c of Lua 5.0.2
int math_min(lua_State *L)
{
	int n = lua_gettop(L);
	lua_Number dmin = luaL_checknumber(L, 1);
	for (int i = 2; i <= n; i++)
	{
		lua_Number d = luaL_checknumber(L, i);
		if (d < dmin)
			dmin = d;
	}
	lua_pushnumber(L, dmin);
	return 1;
}

// FUNCTION: FLATOUT 0x004d8220
// name: sdk - lmathlib.c of Lua 5.0.2
int math_max(lua_State *L)
{
	int n = lua_gettop(L);
	lua_Number dmax = luaL_checknumber(L, 1);
	for (int i = 2; i <= n; i++)
	{
		lua_Number d = luaL_checknumber(L, i);
		if (d > dmax)
			dmax = d;
	}
	lua_pushnumber(L, dmax);
	return 1;
}

// FUNCTION: FLATOUT 0x004d8290
// name: sdk - lmathlib.c of Lua 5.0.2, with the generator of the game (0x501ac0) in the place of rand
int math_random(lua_State *L)
{
	lua_Number r = (lua_Number)GetRandom() * (1.0f / 4294967296.0f);
	switch (lua_gettop(L))
	{
	case 0:
		lua_pushnumber(L, r);
		break;
	case 1:
		{
			int u = luaL_checkint(L, 1);
			luaL_argcheck(L, 1 <= u, 1, "interval is empty");
			lua_pushnumber(L, (lua_Number)((int)floor(r * u) + 1));
			break;
		}
	case 2:
		{
			int l = luaL_checkint(L, 1);
			int u = luaL_checkint(L, 2);
			luaL_argcheck(L, l <= u, 2, "interval is empty");
			lua_pushnumber(L, (lua_Number)((int)floor(r * (u - l + 1)) + l));
			break;
		}
	default:
		return luaL_error(L, "wrong number of arguments");
	}
	return 1;
}

// FUNCTION: FLATOUT 0x004d8430
// name: sdk - lmathlib.c of Lua 5.0.2
int luaopen_math(lua_State *L)
{
	luaL_openlib(L, LUA_MATHLIBNAME, g_mathFunctions, 0);
	lua_pushliteral(L, "pi");
	lua_pushnumber(L, 3.14159265358979323846f);
	lua_settable(L, -3);
	lua_pushliteral(L, "__pow");
	lua_pushcfunction(L, math_pow);
	lua_settable(L, LUA_GLOBALSINDEX);
	return 1;
}

// FUNCTION: FLATOUT 0x00618e80
// name: sdk - Lua 5.0.2 lmathlib.c "math_randomseed", registered as "randomseed"; it does nothing here, Lua calls srand
int math_randomseed(lua_State *L)
{
	return 0;
}
