// Loading and running of scripts.
// File name: inferred (0x4d5ad0 to 0x4d5ee0, all members of LuaState that take a script).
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
// name: inferred - compiles a script file, "Load error" 0x664e1c. The flags go to File::Open. The result in the loop is a second variable, so the one
// that is returned stays LUA_ERRRUN as in the exe
int LuaState::LoadFile(const char *name, int flags)
{
	char chunkName[MAX_PATH];
	sprintf(chunkName, "@%s", name);
	bool retry = true;
	int result = LUA_ERRRUN;
	while (result && retry)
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
	return result;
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
