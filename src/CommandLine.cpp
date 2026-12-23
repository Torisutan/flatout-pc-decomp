// Command line of the game, handed on to the scripts.
// File name: inferred - 0x4d98c0 puts the options in the global table "CommandLine".
#include "CommandLine.h"
#include "LuaTable.h"
#include "ScriptHost.h"
#include <stdlib.h>
#include <string.h>

// FUNCTION: FLATOUT 0x004d90f0
// name: inferred - right only for letters, "[" becomes "{"
char LowerCaseLetter(unsigned char c)
{
	return c | 0x20;
}

// FUNCTION: FLATOUT 0x004d98c0
// name: inferred - options are separated by blanks, may stand in quotes and may have a value behind "="
void CommandLine::Parse(const char *text)
{
	if (!text)
		return;

	int length = strlen(text);
	m_text = new char[length + 1];
	memcpy(m_text, text, length + 1);

	int start = 0;
	int inside = 0;
	int quoted = 0;
	for (int i = 0; i < length; i++)
	{
		char c = m_text[i];
		int blank = 0;
		if (c == ' ' || c == '\t' || c == '\n' || c == '\r')
			blank = 1;
		int equals = 0;
		if (c == '=')
			equals = 1;
		if (!inside)
		{
			if (!blank)
			{
				inside = 1;
				start = i;
				quoted = c == '"';
			}
		}
		else if (equals)
		{
			m_text[i] = 0;
			m_values[m_numOptions] = &m_text[i + 1];
		}
		else if (blank)
		{
			if (!quoted)
			{
				m_text[i] = 0;
				m_names[m_numOptions] = &m_text[start];
				m_numOptions++;
				inside = 0;
				quoted = 0;
			}
		}
		else if (quoted && c == '"')
		{
			m_text[i] = 0;
			m_names[m_numOptions] = &m_text[start + 1];
			m_numOptions++;
			inside = 0;
			quoted = 0;
		}
	}
	if (inside)
	{
		if (quoted)
			start++;
		m_names[m_numOptions] = &m_text[start];
		m_numOptions++;
	}

	LuaState *lua = g_scriptHost->m_lua;
	lua_State *state = lua->m_state;
	int top = lua_gettop(state);
	lua_State *L = lua->m_state;
	lua_newtable(L);
	int table = lua_gettop(L);
	lua_pushstring(L, "CommandLine");
	lua_pushvalue(L, table);
	lua_settable(L, LUA_GLOBALSINDEX);
	for (int option = 0; option < m_numOptions; option++)
	{
		int nameLength = strlen(m_names[option]);
		for (int i = 0; i < nameLength; i++)
			m_names[option][i] |= 0x20;
		const char *value = m_values[option];
		if (!value)
		{
			lua_pushstring(L, m_names[option]);
			lua_pushboolean(L, true);
			lua_settable(L, table);
		}
		else
		{
			lua_pushstring(L, m_names[option]);
			lua_pushstring(L, value);
			lua_settable(L, table);
		}
	}
	lua_settop(state, top);
}

// FUNCTION: FLATOUT 0x004d9af0
// name: inferred - number of an option, -1 if it was not given
int CommandLine::Find(const String &name) const
{
	String lower = ToLowerCase(name);
	for (int i = 0; i < m_numOptions; i++)
	{
		if (lower == m_names[i])
			return i;
	}
	return -1;
}
