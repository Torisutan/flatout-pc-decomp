// Lua 5.0.2 as the game uses it, and the helper for objects that scripts hold as userdata.
// File name: inferred (every script function starts with the same check of its first argument).
#ifndef LUASCRIPT_H
#define LUASCRIPT_H

// lua_Number is a 4 byte float in the exe: 0x50e6c0 (lua_pushnumber) stores one dword, 0x50e440 (lua_tonumber) loads one.
#define LUA_NUMBER float

extern "C"
{
#include <lua.h>
#include <lauxlib.h>

// name: sdk - lua.h and lauxlib.h declare these, repeated with their addresses because their code depends on LUA_NUMBER
LUA_API int lua_gettop(lua_State *L);	// 0x0050e080
LUA_API void lua_settop(lua_State *L, int idx);	// 0x0050e090
LUA_API void lua_insert(lua_State *L, int idx);	// 0x0050e140
LUA_API void lua_pushvalue(lua_State *L, int idx);	// 0x0050e1d0
LUA_API int lua_type(lua_State *L, int idx);	// 0x0050e200
LUA_API int lua_isnumber(lua_State *L, int idx);	// 0x0050e290
LUA_API int lua_isstring(lua_State *L, int idx);	// 0x0050e2e0
LUA_API lua_Number lua_tonumber(lua_State *L, int idx);	// 0x0050e440
LUA_API int lua_toboolean(lua_State *L, int idx);	// 0x0050e490
LUA_API const char *lua_tostring(lua_State *L, int idx);	// 0x0050e4d0
LUA_API void *lua_touserdata(lua_State *L, int idx);	// 0x0050e5a0
LUA_API void lua_pushnil(lua_State *L);	// 0x0050e6a0
LUA_API void lua_pushnumber(lua_State *L, lua_Number n);	// 0x0050e6c0
LUA_API void lua_pushlstring(lua_State *L, const char *s, size_t l);	// 0x0050e6e0
LUA_API void lua_pushstring(lua_State *L, const char *s);	// 0x0050e730
LUA_API void lua_pushboolean(lua_State *L, int b);	// 0x0050e880
LUA_API void lua_gettable(lua_State *L, int idx);	// 0x0050e8d0
LUA_API void lua_rawget(lua_State *L, int idx);	// 0x0050e920
LUA_API void lua_rawgeti(lua_State *L, int idx, int n);	// 0x0050e970
LUA_API void lua_newtable(lua_State *L);	// 0x0050e9c0
LUA_API void lua_settable(lua_State *L, int idx);	// 0x0050eac0
LUA_API void lua_rawseti(lua_State *L, int idx, int n);	// 0x0050eb50
LUA_API int lua_setmetatable(lua_State *L, int objindex);	// 0x0050eba0
LUA_API int lua_error(lua_State *L);	// 0x0050ee30
LUA_API void *lua_newuserdata(lua_State *L, size_t sz);	// 0x0050ef10
LUALIB_API lua_Number luaL_checknumber(lua_State *L, int numArg);	// 0x0050fea0
}

// name: inferred - inlined at the start of every method that scripts call on GUI and MenuScene objects. The userdata holds a pointer to the object,
// T::s_className is the name of its metatable.
template <class T> inline T **CheckObject(lua_State *L, int index)
{
	T **object;
	luaL_checktype(L, index, LUA_TUSERDATA);
	object = (T **)luaL_checkudata(L, index, T::s_className);
	if (!object)
		luaL_typerror(L, index, T::s_className);
	return object;
}

// name: inferred - scripts get wide strings as bytes with the final 0, inlined in 0x44dea0, 0x44ef60 and 0x442c30
inline void PushWideString(lua_State *L, const wchar_t *text)
{
	size_t size = 0;
	for (int i = 0; text[i]; i++)
		size += sizeof(wchar_t);
	lua_pushlstring(L, (const char *)text, size + sizeof(wchar_t));
}

#endif
