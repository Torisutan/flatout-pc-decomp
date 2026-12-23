// File name: inferred (functions 0x4d6030..0x4d6860 in address order).
#include <stdio.h>
#include <string.h>
#include "LuaTable.h"
#include "File.h"
#include "FloatToInt.h"
#include "Memory.h"
#include "ScriptError.h"
#include "ScriptHost.h"

// FUNCTION: FLATOUT 0x004d5ad0
// name: inferred - loads a script file and runs it, errors are shown by 0x4d7c00
int LuaState::RunFile(const char *fileName, int flags)
{
	lua_State *L = m_state;
	int top = lua_gettop(L);
	int errorFunction = PushErrorFunction();
	int result = LoadFile(fileName, flags);
	if (!result)
		Call(0, LUA_MULTRET, errorFunction);
	lua_setgcthreshold(m_state, lua_getgccount(m_state) + 20);
	lua_settop(L, top);
	return result;
}

// FUNCTION: FLATOUT 0x004d5b60
// name: inferred - "(string)" is the name it gives to the script
int LuaState::RunString(const char *text)
{
	int length = strlen(text);
	lua_State *L = m_state;
	int top = lua_gettop(L);
	int result = LoadBuffer(text, length, "(string)");
	if (!result)
		lua_pcall(m_state, 0, LUA_MULTRET, 0);
	lua_settop(L, top);
	return result;
}

// FUNCTION: FLATOUT 0x004d5bd0
// name: inferred - compiles a script file, "Load error" 0x664e1c. The flags go to File::Open
int LuaState::LoadFile(const char *name, int flags)
{
	char chunkName[256];
	sprintf(chunkName, "@%s", name);
	bool retry = true;
	while (retry)
	{
		File file;
		file.Open(name, flags | STREAM_READ | FILE_UNK8 | STREAM_SHORT_READ);
		ScriptReader reader;
		reader.m_file = &file;
		int result = lua_load(m_state, ReadScript, &reader, chunkName);
		file.Close();
		switch (result)
		{
		case 0:
			lua_setgcthreshold(m_state, lua_getgccount(m_state) + 20);
			return 0;
		case LUA_ERRSYNTAX:
			LuaValue(m_state).ToString();
			FatalError("Load error");
			retry = false;
			break;
		case LUA_ERRMEM:
			return LUA_ERRMEM;
		}
	}
	return LUA_ERRRUN;
}

// FUNCTION: FLATOUT 0x004d5e40
// name: inferred - compiles a script from memory
int LuaState::LoadBuffer(const char *text, int length, const char *name)
{
	bool retry = true;
	int result = LUA_ERRRUN;
	while (result && retry)
	{
		result = luaL_loadbuffer(m_state, text, length, name);
		switch (result)
		{
		case 0:
			lua_setgcthreshold(m_state, lua_getgccount(m_state) + 20);
			return 0;
		case LUA_ERRSYNTAX:
			LuaValue(m_state).ToString();
			FatalError("Load error");
			retry = false;
			break;
		case LUA_ERRMEM:
			return LUA_ERRMEM;
		default:
			retry = false;
			break;
		}
	}
	return result;
}

// FUNCTION: FLATOUT 0x004d5ee0
// name: inferred - lua_load calls it for the next piece of a script file
const char *ReadScript(lua_State *L, void *data, size_t *size)
{
	ScriptReader *reader = (ScriptReader *)data;
	File *file = reader->m_file;
	*size = file->Read(reader->m_buffer, sizeof(reader->m_buffer));
	return reader->m_buffer;
}

// FUNCTION: FLATOUT 0x004d6030
// name: inferred - global variable as int
int LuaState::GetInt(const char *name) const
{
	int top = lua_gettop(m_state);
	int value = GetGlobal(name).ToInt();
	lua_settop(m_state, top);
	return value;
}

// FUNCTION: FLATOUT 0x004d6090
// name: inferred - global variable as float
float LuaState::GetFloat(const char *name) const
{
	int top = lua_gettop(m_state);
	float value = GetGlobal(name).ToFloat();
	lua_settop(m_state, top);
	return value;
}

// FUNCTION: FLATOUT 0x004d60e0
// name: inferred - global variable as string
const char *LuaState::GetString(const char *name) const
{
	int top = lua_gettop(m_state);
	const char *value = GetGlobal(name).ToString();
	lua_settop(m_state, top);
	return value;
}

// FUNCTION: FLATOUT 0x004d6130
// name: inferred - global variable as three numbers
Vector3 LuaState::GetVector3(const char *name) const
{
	int top = lua_gettop(m_state);
	Vector3 value = LuaValue(m_state, LUA_GLOBALSINDEX).GetVector3(name);
	lua_settop(m_state, top);
	return value;
}

// FUNCTION: FLATOUT 0x004d61a0
// name: inferred - global variable as four numbers
Vector4 LuaState::GetVector4(const char *name) const
{
	int top = lua_gettop(m_state);
	Vector4 value = LuaValue(m_state, LUA_GLOBALSINDEX).GetVector4(name);
	lua_settop(m_state, top);
	return value;
}

// FUNCTION: FLATOUT 0x004d6220
// name: inferred - stores a wide string as bytes with the final 0 under the key
void LuaValue::SetString(const char *key, const WideString &value) const
{
	size_t size = 0;
	const wchar_t *text = value.c_str();
	for (int i = 0; text[i]; i++)
		size += sizeof(wchar_t);
	lua_pushstring(m_state, key);
	lua_pushlstring(m_state, (const char *)text, size + sizeof(wchar_t));
	lua_settable(m_state, m_index);
}

// FUNCTION: FLATOUT 0x004d6280
// name: inferred - number stored under the key
float LuaValue::GetFloat(const char *key) const
{
	int top = lua_gettop(m_state);
	lua_pushstring(m_state, key);
	lua_gettable(m_state, m_index);
	float value = lua_tonumber(m_state, lua_gettop(m_state));
	lua_settop(m_state, top);
	return value;
}

// FUNCTION: FLATOUT 0x004d62d0
// name: inferred - number stored under the key, truncated to int
int LuaValue::GetInt(const char *key) const
{
	int top = lua_gettop(m_state);
	lua_pushstring(m_state, key);
	lua_gettable(m_state, m_index);
	int value = FloatToInt(lua_tonumber(m_state, lua_gettop(m_state)));
	lua_settop(m_state, top);
	return value;
}

// FUNCTION: FLATOUT 0x004d6360
// name: inferred - string stored under the key
const char *LuaValue::GetString(const char *key) const
{
	int top = lua_gettop(m_state);
	lua_pushstring(m_state, key);
	lua_gettable(m_state, m_index);
	const char *value = lua_tostring(m_state, lua_gettop(m_state));
	lua_settop(m_state, top);
	return value;
}

// FUNCTION: FLATOUT 0x004d63b0
// name: inferred - user data stored under the key
void *LuaValue::GetUserData(const char *key) const
{
	int top = lua_gettop(m_state);
	lua_pushstring(m_state, key);
	lua_gettable(m_state, m_index);
	void *value = lua_touserdata(m_state, lua_gettop(m_state));
	lua_settop(m_state, top);
	return value;
}

// FUNCTION: FLATOUT 0x004d6400
// name: inferred - reads the elements 1 and 2 of the table
Vector2 LuaValue::ToVector2() const
{
	int top = lua_gettop(m_state);
	float x = (*this)[1].ToFloat();
	float y = (*this)[2].ToFloat();
	lua_settop(m_state, top);
	return Vector2(x, y);
}

// FUNCTION: FLATOUT 0x004d6480
// name: inferred - reads the elements 1 to 3 of the table
Vector3 LuaValue::ToVector3() const
{
	int top = lua_gettop(m_state);
	float x = (*this)[1].ToFloat();
	float y = (*this)[2].ToFloat();
	float z = (*this)[3].ToFloat();
	lua_settop(m_state, top);
	return Vector3(x, y, z);
}

// FUNCTION: FLATOUT 0x004d6530
// name: inferred - reads the elements 1 to 4 of the table
Vector4 LuaValue::ToVector4() const
{
	Vector4 v;
	int top = lua_gettop(m_state);
	v.x = (*this)[1].ToFloat();
	v.y = (*this)[2].ToFloat();
	v.z = (*this)[3].ToFloat();
	v.w = (*this)[4].ToFloat();
	lua_settop(m_state, top);
	return v;
}

// FUNCTION: FLATOUT 0x004d6610
// name: inferred - table of two numbers stored under the key
Vector2 LuaValue::GetVector2(const char *key) const
{
	int top = lua_gettop(m_state);
	lua_pushstring(m_state, key);
	lua_gettable(m_state, m_index);
	LuaValue element(m_state, lua_gettop(m_state));
	Vector2 value;
	value.x = element[1].ToFloat();
	value.y = element[2].ToFloat();
	lua_settop(m_state, top);
	return value;
}

// FUNCTION: FLATOUT 0x004d66b0
// name: inferred - table of three numbers stored under the key
Vector3 LuaValue::GetVector3(const char *key) const
{
	int top = lua_gettop(m_state);
	lua_pushstring(m_state, key);
	lua_gettable(m_state, m_index);
	LuaValue element(m_state, lua_gettop(m_state));
	Vector3 value;
	value.x = element[1].ToFloat();
	value.y = element[2].ToFloat();
	value.z = element[3].ToFloat();
	lua_settop(m_state, top);
	return value;
}

// FUNCTION: FLATOUT 0x004d6770
// name: inferred - table of four numbers stored under the key
Vector4 LuaValue::GetVector4(const char *key) const
{
	Vector4 v;
	int top = lua_gettop(m_state);
	lua_pushstring(m_state, key);
	lua_gettable(m_state, m_index);
	LuaValue element(m_state, lua_gettop(m_state));
	v.x = element[1].ToFloat();
	v.y = element[2].ToFloat();
	v.z = element[3].ToFloat();
	v.w = element[4].ToFloat();
	lua_settop(m_state, top);
	return v;
}

// EXPANDED: FLATOUT 0x00411900 0x00439d20 0x0043d770
// name: inferred - stores one entry of a script table, the exe has no copy of its own
void SetFunction(lua_State *L, int table, const char *name, lua_CFunction function)
{
	lua_pushstring(L, name);
	lua_pushcfunction(L, function);
	lua_settable(L, table);
}

// EXPANDED: FLATOUT 0x00411900 0x00490be0 0x004dd820
// name: inferred - stores one entry of a script table, the exe has no copy of its own
void SetNumber(lua_State *L, int table, const char *name, lua_Number value)
{
	lua_pushstring(L, name);
	lua_pushnumber(L, value);
	lua_settable(L, table);
}

// EXPANDED: FLATOUT 0x00439d20 0x0043d770
// name: inferred - stores one entry of a script table, the exe has no copy of its own
void SetString(lua_State *L, int table, const char *name, const char *value)
{
	lua_pushstring(L, name);
	lua_pushstring(L, value);
	lua_settable(L, table);
}
