// Creation of the objects that scripts own through userdata.
// File name: inferred (the same code is expanded in the script functions Button 0x4e7a90, ListBox 0x4e9ed0, List 0x4eb910 and others).
#ifndef LUAOBJECT_H
#define LUAOBJECT_H

#include "LuaScript.h"
#include "Memory.h"

// name: inferred - stores the value at the given stack index in the table "ClassBind", its key is the address of the object as text
void BindObject(lua_State *L, int index, void *object);	// 0x004d7b70

// name: inferred - pushes what BindObject stored for the object, returns the number of values pushed
int PushBoundObject(lua_State *L, void *object);	// 0x004df5c0

// name: inferred - "Class name not given!" 0x65efd4. Makes the metatable of a class and a global function that creates its objects.
void RegisterLuaClass(lua_State *L, const char *name, lua_CFunction create, lua_CFunction destroy);	// 0x004397e0

// name: inferred - takes all traces of a class out of the registry and the globals
void UnregisterLuaClass(lua_State *L, const char *name);	// 0x0044f6b0

// name: inferred - base of the classes that have one object for scripts. The function is a member: all copies end with "ret 4", which a
// function outside of a class does not get here
template <class T> class ScriptObject
{
public:
	// name: inferred - makes the metatable of the class and a global userdata with a pointer to its only object
	// INSTANCE: FLATOUT 0x00464ea0 ?RegisterObject@?$ScriptObject@VGUI@@@@QAEXPAUlua_State@@PBD@Z
	// INSTANCE: FLATOUT 0x004e1e90 ?RegisterObject@?$ScriptObject@VMenu@@@@QAEXPAUlua_State@@PBD@Z
	// INSTANCE: FLATOUT 0x004d6ee0 ?RegisterObject@?$ScriptObject@VScriptHost@@@@QAEXPAUlua_State@@PBD@Z
	// INSTANCE: FLATOUT 0x004df2c0 ?RegisterObject@?$ScriptObject@VWindowManager@@@@QAEXPAUlua_State@@PBD@Z
	// INSTANCE: FLATOUT 0x00467a00 ?RegisterObject@?$ScriptObject@VMenuScene@@@@QAEXPAUlua_State@@PBD@Z
	// INSTANCE: FLATOUT 0x0044f270 ?RegisterObject@?$ScriptObject@VPlayerProfile@@@@QAEXPAUlua_State@@PBD@Z
	void RegisterObject(lua_State *L, const char *name)
	{
		T::s_className = name;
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
		lua_settop(L, -3);
		lua_pushstring(L, name);
		*(ScriptObject **)lua_newuserdata(L, sizeof(ScriptObject *)) = this;
		luaL_getmetatable(L, name);
		lua_setmetatable(L, -2);
		lua_settable(L, LUA_GLOBALSINDEX);
	}
};

// name: inferred - inlined twice in every function that registers a window class
inline void AddClassFunctions(lua_State *L, const char *className, const luaL_reg *functions)
{
	luaL_getmetatable(L, className);
	int metatable = lua_gettop(L);
	lua_pushliteral(L, "__index");
	lua_rawget(L, metatable);
	luaL_openlib(L, NULL, functions, 0);
	lua_settop(L, -3);
}

// name: inferred - like CheckObject in LuaScript.h, but any userdata is accepted
template <class T> inline T **ToObject(lua_State *L, int index)
{
	T **object;
	luaL_checktype(L, index, LUA_TUSERDATA);
	object = (T **)lua_touserdata(L, index);
	if (!object)
		luaL_typerror(L, index, T::s_className);
	return object;
}

// name: inferred - the "__gc" functions, passed to RegisterLuaClass next to CreateObject
// INSTANCE: FLATOUT 0x004e6d20 ??$DestroyObject@VStaticText@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004e7ba0 ??$DestroyObject@VButton@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004e83d0 ??$DestroyObject@VButtonGroup@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004e8870 ??$DestroyObject@VFrame@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004e9fe0 ??$DestroyObject@VListBox@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004eba20 ??$DestroyObject@VList@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004ec0c0 ??$DestroyObject@VSlider@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004ec7a0 ??$DestroyObject@VCheckBox@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004ed7e0 ??$DestroyObject@VEditText@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004ee860 ??$DestroyObject@VProgressBar@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004eacc0 ??$DestroyObject@VColorButton@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004ea7d0 ??$DestroyObject@VInputHandler@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004d7b30 ??$DestroyObject@VFsm@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004edf30 ??$DestroyObject@VStatusBar@@@@YAHPAUlua_State@@@Z
template <class T> int DestroyObject(lua_State *L)
{
	if (T::s_ownedByScripts)
		delete *(T **)lua_touserdata(L, -1);
	return 0;
}

// name: inferred - the functions that scripts call under the class names. Pushes a userdata with a pointer to the new object.
// Fields that scripts set on the object go to a table of its own, everything else is looked up in the metatable of the class.
// INSTANCE: FLATOUT 0x004e6bf0 ??$CreateObject@VStaticText@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004e7a90 ??$CreateObject@VButton@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004e82c0 ??$CreateObject@VButtonGroup@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004e8760 ??$CreateObject@VFrame@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004e9ed0 ??$CreateObject@VListBox@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004eb910 ??$CreateObject@VList@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004ebf90 ??$CreateObject@VSlider@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004ec690 ??$CreateObject@VCheckBox@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004ed6d0 ??$CreateObject@VEditText@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004ee750 ??$CreateObject@VProgressBar@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004eabb0 ??$CreateObject@VColorButton@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004ea6c0 ??$CreateObject@VInputHandler@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004d7a20 ??$CreateObject@VFsm@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004ede20 ??$CreateObject@VStatusBar@@@@YAHPAUlua_State@@@Z
template <class T> int CreateObject(lua_State *L)
{
	T *object = new T(L);
	*(T **)lua_newuserdata(L, sizeof(T *)) = object;
	luaL_getmetatable(L, T::s_className);
	lua_setmetatable(L, -2);
	int userdata = lua_gettop(L);
	BindObject(L, userdata, object);

	lua_getmetatable(L, userdata);
	int classTable = lua_gettop(L);
	lua_newtable(L);
	int fields = lua_gettop(L);
	lua_newtable(L);
	int metatable = lua_gettop(L);
	lua_pushliteral(L, "__index");
	lua_pushvalue(L, fields);
	lua_rawset(L, metatable);
	lua_pushliteral(L, "__newindex");
	lua_pushvalue(L, fields);
	lua_rawset(L, metatable);
	lua_pushliteral(L, "__newindex");
	lua_pushnil(L);
	lua_rawset(L, classTable);
	lua_pushvalue(L, classTable);
	lua_setmetatable(L, fields);
	lua_setmetatable(L, userdata);
	lua_settop(L, userdata);
	return 1;
}

#endif
