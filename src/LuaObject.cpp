// Classes that scripts can use, and the table that finds the script object of an engine object.
// File name: inferred (see LuaObject.h).
#include "LuaObject.h"
#include <stdio.h>

// FUNCTION: FLATOUT 0x004397e0
// name: inferred - "Class name not given!" 0x65efd4
void RegisterLuaClass(lua_State *L, const char *name, lua_CFunction create, lua_CFunction destroy)
{
	if (!name)
	{
		lua_pushstring(L, "Class name not given!");
		lua_error(L);
	}
	lua_newtable(L);
	int functions = lua_gettop(L);
	luaL_newmetatable(L, name);
	int metatable = lua_gettop(L);
	lua_pushliteral(L, "__index");
	lua_pushvalue(L, functions);
	lua_settable(L, metatable);
	lua_pushliteral(L, "__newindex");
	lua_pushvalue(L, functions);
	lua_settable(L, metatable);
	if (destroy)
	{
		lua_pushliteral(L, "__gc");
		lua_pushcfunction(L, destroy);
		lua_settable(L, metatable);
	}
	lua_settop(L, -3);
	if (create)
	{
		lua_pushstring(L, name);
		lua_pushcfunction(L, create);
		lua_settable(L, LUA_GLOBALSINDEX);
	}
}

// FUNCTION: FLATOUT 0x0044f6b0
// name: inferred - "Class name not given!" 0x65efd4, called when the window manager ends
void UnregisterLuaClass(lua_State *L, const char *name)
{
	if (!name)
	{
		lua_pushstring(L, "Class name not given!");
		lua_error(L);
	}
	lua_pushstring(L, name);
	lua_pushvalue(L, -1);
	lua_rawget(L, LUA_REGISTRYINDEX);
	lua_pushvalue(L, -2);
	lua_pushnil(L);
	lua_rawset(L, LUA_REGISTRYINDEX);
	lua_pushnil(L);
	lua_rawset(L, LUA_REGISTRYINDEX);
	lua_pushnil(L);
	lua_rawset(L, LUA_GLOBALSINDEX);
}

// FUNCTION: FLATOUT 0x004d7b70
// name: inferred - "ClassBind" 0x664cb4
void BindObject(lua_State *L, int index, void *object)
{
	char key[16];
	lua_pushliteral(L, "ClassBind");
	lua_rawget(L, LUA_REGISTRYINDEX);
	int table = lua_gettop(L);
	sprintf(key, "%x", object);
	lua_pushstring(L, key);
	lua_pushvalue(L, index);
	lua_rawset(L, table);
	lua_settop(L, -2);
}
