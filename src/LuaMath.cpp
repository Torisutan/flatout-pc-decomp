// The mathematics library of Lua 5.0.2 with the random numbers of the game.
// File name: inferred (lmathlib.c of Lua 5.0.2, only the functions here differ from it).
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
