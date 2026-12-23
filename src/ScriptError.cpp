// Messages about errors in scripts.
// File name: inferred (0x4d7c00 is the error function that 0x4d5ad0 gives to lua_pcall).
#include "Memory.h"
#include "ScriptError.h"

enum
{
	LEVELS1 = 12,	// name: sdk - ldblib.c, size of the first part of the stack
	LEVELS2 = 10	// name: sdk - ldblib.c, size of the second part of the stack
};

// FUNCTION: FLATOUT 0x004d7c00
// name: inferred - error function for lua_pcall, shows the message with the calls that led to it
int ReportScriptError(lua_State *L)
{
	int top = lua_gettop(L);
	lua_Debug ar;
	if (lua_getstack(L, 1, &ar))
	{
		lua_getinfo(L, "Snl", &ar);
		if (ar.currentline > 0)
			lua_pushfstring(L, "%s:%d ", ar.short_src, ar.currentline);
		else
			lua_pushliteral(L, "unknown file");
	}
	else
		lua_pushliteral(L, "unknown file");
	const char *position = lua_tostring(L, -1);
	lua_pop(L, 1);
	PushTraceback(L);
	const char *message = lua_tostring(L, -1);
	FatalError("Runtime error");
	lua_settop(L, top);
	return 0;
}

// FUNCTION: FLATOUT 0x004d84a0
// name: inferred - "errorfb" of ldblib.c in Lua 5.0.2 with Windows line ends in its texts
int PushTraceback(lua_State *L)
{
	int level = 1;
	int firstpart = 1;
	lua_Debug ar;
	if (lua_gettop(L) == 0)
		lua_pushliteral(L, "");
	else if (!lua_isstring(L, 1))
		return 1;
	else
		lua_pushliteral(L, "\r\n");
	lua_pushliteral(L, "\r\nstack traceback:");
	while (lua_getstack(L, level++, &ar))
	{
		if (level > LEVELS1 && firstpart)
		{
			if (!lua_getstack(L, level + LEVELS2, &ar))
				level--;
			else
			{
				lua_pushliteral(L, "\r\n\t...");
				while (lua_getstack(L, level + LEVELS2, &ar))
					level++;
			}
			firstpart = 0;
			continue;
		}
		lua_pushliteral(L, "\r\n\t");
		lua_getinfo(L, "Snl", &ar);
		lua_pushfstring(L, "%s:", ar.short_src);
		if (ar.currentline > 0)
			lua_pushfstring(L, "%d:", ar.currentline);
		switch (*ar.namewhat)
		{
		case 'g':
		case 'l':
		case 'f':
		case 'm':
			lua_pushfstring(L, " in function `%s'", ar.name);
			break;
		default:
			if (*ar.what == 'm')
				lua_pushfstring(L, " in main chunk");
			else if (*ar.what == 'C' || *ar.what == 't')
				lua_pushliteral(L, " ?");
			else
				lua_pushfstring(L, " in function <%s:%d>", ar.short_src, ar.linedefined);
		}
		lua_concat(L, lua_gettop(L));
	}
	lua_concat(L, lua_gettop(L));
	return 1;
}
