// Access to Lua values by stack index, used wherever game code reads the database scripts.
// File name: inferred (functions 0x4d6030..0x4d6860 are neighbours and share these two classes).
#ifndef LUATABLE_H
#define LUATABLE_H

#include "LuaScript.h"
#include "ScriptError.h"
#include "VectorMath.h"
#include "FloatToInt.h"
#include "GameString.h"

// name: inferred - a value on the Lua stack: state and absolute stack index (0x4d6280, 0x4d62d0 read both, index is the result of lua_gettop)
// INSTANCE: FLATOUT 0x00403570 ??4LuaValue@@QAEAAV0@ABV0@@Z
class LuaValue
{
public:
	LuaValue(lua_State *state, int index)
	{
		m_state = state;
		m_index = index;
	}
	explicit LuaValue(lua_State *state)
	{
		m_state = state;
		m_index = lua_gettop(state);
	}
	~LuaValue();	// 0x00403650
	// name: inferred - expanded in 0x4e1780, which keeps the index in a register over the calls behind an assignment; the copy made by the compiler reads it again
	LuaValue &operator=(const LuaValue &value)
	{
		m_index = value.m_index;	// first in every place that keeps both, such as 0x458ea4
		m_state = value.m_state;
		return *this;
	}
	LuaValue operator[](const char *key) const;	// 0x004035a0
	LuaValue operator[](int index) const;	// 0x00403580
	float ToFloat() const;	// 0x00403640
	const char *ToString() const { return lua_tostring(m_state, m_index); }
	int ToInt() const;	// 0x004035d0
	int ToBool() const;	// 0x00443d10
	bool IsNil() const;	// 0x0040ddb0
	bool IsNumber() const { return lua_type(m_state, m_index) == LUA_TNUMBER; }
	bool IsNumeric() const;	// 0x00403550
	bool IsString() const;	// 0x004e2040
	bool IsFunction() const;	// 0x004d7be0
	bool IsTable() const;	// 0x00443d70
	bool IsUserData() const;	// 0x0049bc10
	void *ToUserData() const { return lua_touserdata(m_state, m_index); }

	int GetCount() const { return luaL_getn(m_state, m_index); }

	Vector2 ToVector2() const;
	Vector3 ToVector3() const;
	Vector4 ToVector4() const;

	// each of these leaves the Lua stack as it was
	float GetFloat(const char *key) const;		// 0x004d6280
	int GetInt(const char *key) const;			// 0x004d62d0
	const char *GetString(const char *key) const;	// 0x004d6360
	void *GetUserData(const char *key) const;	// 0x004d63b0
	void SetString(const char *key, const WideString &value) const;	// 0x004d6220
	Vector2 GetVector2(const char *key) const;	// 0x004d6610
	Vector3 GetVector3(const char *key) const;	// 0x004d66b0
	Vector4 GetVector4(const char *key) const;	// 0x004d6770

	lua_State *m_state;		// +0x00
	int m_index;			// +0x04
};

// FUNCTION: FLATOUT 0x00403580
// name: inferred - element of a table by number, the value stays on the Lua stack
inline LuaValue LuaValue::operator[](int index) const
{
	lua_rawgeti(m_state, m_index, index);
	return LuaValue(m_state, lua_gettop(m_state));
}

// FUNCTION: FLATOUT 0x00403650
// name: inferred - 0x4035a0 returns this type by value and the exe has this copy that clears both members
inline LuaValue::~LuaValue()
{
	m_state = NULL;
	m_index = 0;
}

// FUNCTION: FLATOUT 0x00403640
// name: inferred - gives the number of the value at the index, calls lua_tonumber
inline float LuaValue::ToFloat() const
{
	return lua_tonumber(m_state, m_index);
}

// FUNCTION: FLATOUT 0x0040ddb0
// name: inferred - compares the type with LUA_TNIL
inline bool LuaValue::IsNil() const
{
	return lua_type(m_state, m_index) == LUA_TNIL;
}

// FUNCTION: FLATOUT 0x00403550
// name: inferred - calls lua_isnumber, which also accepts strings that hold a number
inline bool LuaValue::IsNumeric() const
{
	return lua_isnumber(m_state, m_index) != 0;
}

// FUNCTION: FLATOUT 0x004e2040
// name: inferred - calls lua_isstring
inline bool LuaValue::IsString() const
{
	return lua_isstring(m_state, m_index) != 0;
}


// FUNCTION: FLATOUT 0x0049bc10
// name: inferred - calls lua_isuserdata
inline bool LuaValue::IsUserData() const
{
	return lua_isuserdata(m_state, m_index) != 0;
}

// FUNCTION: FLATOUT 0x004035a0
// name: inferred - field of a table, the value stays on the Lua stack
inline LuaValue LuaValue::operator[](const char *key) const
{
	lua_pushstring(m_state, key);
	lua_gettable(m_state, m_index);
	return LuaValue(m_state, lua_gettop(m_state));
}

// FUNCTION: FLATOUT 0x004035d0
// name: inferred - booleans count as 0 and 1, numbers are truncated
inline int LuaValue::ToInt() const
{
	int index = m_index;
	lua_State *L = m_state;
	if (lua_type(L, index) == LUA_TBOOLEAN)
		return lua_toboolean(L, index);
	return FloatToInt(lua_tonumber(L, index));
}

// FUNCTION: FLATOUT 0x00443d10
// name: inferred - nil counts as false, numbers count as true unless they are 0
inline int LuaValue::ToBool() const
{
	int index = m_index;
	lua_State *L = m_state;
	if (lua_type(L, index) == LUA_TNIL)
		return 0;
	if (lua_isnumber(L, index))
		return ToInt() != 0;
	return lua_toboolean(L, index);
}

// FUNCTION: FLATOUT 0x004d7be0
// name: inferred - compares the type with LUA_TFUNCTION
inline bool LuaValue::IsFunction() const
{
	return lua_type(m_state, m_index) == LUA_TFUNCTION;
}

class LuaState;

// name: inferred - puts the Lua stack back when it goes out of scope, 0x4e4670 does so at every return
class LuaStackGuard
{
public:
	explicit LuaStackGuard(const LuaState &lua);	// 0x489290 and 0x4d6860 keep no copy of the state beside the member
	explicit LuaStackGuard(lua_State *state)
	{
		m_state = state;
		m_top = lua_gettop(state);
	}
	~LuaStackGuard();	// 0x00409ba0

	lua_State *m_state;		// +0x00
	int m_top;				// +0x04
};

// FUNCTION: FLATOUT 0x00409ba0
// name: inferred - sets the top of the Lua stack back to the one of the constructor, calls lua_settop
inline LuaStackGuard::~LuaStackGuard()
{
	lua_settop(m_state, m_top);
}

int LuaPanic(lua_State *L);	// 0x004d7ca0

class File;

// name: inferred - what LuaState::LoadFile gives to lua_load
struct ScriptReader
{
	File *m_file;			// +0x00
	char m_buffer[512];		// +0x04
};

const char *ReadScript(lua_State *L, void *data, size_t *size);	// 0x004d5ee0

// INSTANCE: FLATOUT 0x004d5960 ??0LuaState@@QAE@PBD@Z
// name: inferred - owner of a lua_State (0x4d6090 reads it at +0x04), created in 0x4d6860 with the name "unnamed"
class LuaState
{
public:
	explicit LuaState(lua_State *state)
	{
		m_name = "";
		m_state = state;
		m_unk8 = 0;
	}
	explicit LuaState(const char *name);	// in BaseLibrary.cpp
	~LuaState();						// in BaseLibrary.cpp
	LuaValue operator[](const char *name) const;	// 0x00403660

	void SetFunction(const char *name, lua_CFunction function)
	{
		lua_pushstring(m_state, name);
		lua_pushcfunction(m_state, function);
		lua_settable(m_state, LUA_GLOBALSINDEX);
	}
	LuaValue GetGlobal(const char *name) const
	{
		return LuaValue(m_state, LUA_GLOBALSINDEX)[name];
	}

	// name: inferred - the two results are not used, setting the threshold to 0 starts a collection
	void CollectGarbage()
	{
		lua_getgccount(m_state);
		lua_getgcthreshold(m_state);
		lua_setgcthreshold(m_state, 0);
		lua_setgcthreshold(m_state, lua_getgccount(m_state) + 20);
	}
	LuaValue NewTable()
	{
		lua_newtable(m_state);
		return LuaValue(m_state, lua_gettop(m_state));
	}
	int Call(int arguments, int results, int errorFunction)
	{
		return lua_pcall(m_state, arguments, results, errorFunction);
	}
	// name: inferred - index of the function that lua_pcall gets for errors
	int PushErrorFunction()
	{
		lua_pushcfunction(m_state, ReportScriptError);
		return lua_gettop(m_state);
	}
	// name: inferred - inlined in the script functions 0x49bdb0 and 0x4a0440: the number goes through the stack slot of the parameter "L"
	void PushNumber(int value) const { lua_pushnumber(m_state, (lua_Number)value); }
	void PushNumber(float value) const { lua_pushnumber(m_state, value); }
	void PushBoolean(bool value) const { lua_pushboolean(m_state, value); }

	void OpenLibraries();						// 0x004d59c0
	const char *PushFormat(const char *format, ...);	// 0x004d5ab0
	int LoadFile(const char *name, int flags);	// 0x004d5bd0
	int RunFile(const char *name, int flags);	// 0x004d5ad0
	int RunString(const char *text);			// 0x004d5b60
	int LoadBuffer(const char *text, int length, const char *name);	// 0x004d5e40

	// values of global variables, each of these leaves the Lua stack as it was
	int GetInt(const char *name) const;			// 0x004d6030
	float GetFloat(const char *name) const;		// 0x004d6090
	const char *GetString(const char *name) const;	// 0x004d60e0
	// name: inferred - expanded twice in 0x4b9250
	Vector2 GetVector2(const char *name) const
	{
		int top = lua_gettop(m_state);
		Vector2 value = LuaValue(m_state, LUA_GLOBALSINDEX).GetVector2(name);
		lua_settop(m_state, top);
		return value;
	}
	Vector3 GetVector3(const char *name) const;	// 0x004d6130
	Vector4 GetVector4(const char *name) const;	// 0x004d61a0

	const char *m_name;		// +0x00
	lua_State *m_state;		// +0x04
	int m_unk8;				// +0x08
};

inline LuaStackGuard::LuaStackGuard(const LuaState &lua)
{
	m_state = lua.m_state;
	m_top = lua_gettop(m_state);
}

// FUNCTION: FLATOUT 0x00403660
// name: inferred - global variable by name, the value stays on the Lua stack
inline LuaValue LuaState::operator[](const char *name) const
{
	lua_pushstring(m_state, name);
	lua_gettable(m_state, LUA_GLOBALSINDEX);
	return LuaValue(m_state, lua_gettop(m_state));
}

#endif
