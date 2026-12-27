// The test of a script value for a table.
// File name: inferred. A file of its own by its switch: it lies between GameScript.cpp (/Ow, for 0x4686f0) and SaveGame.cpp (/Oa), but 0x43efc0 expands it
// and reads members again after stores, as only code from a file without an aliasing switch makes it do.
#include "LuaTable.h"

// FUNCTION: FLATOUT 0x00443d70
// name: inferred - compares the type with LUA_TTABLE
// Not inline in LuaTable.h: then the exe would have its copy at Game.cpp, where 0x43efc0 expands it, but it lies behind GameScript.cpp
bool LuaValue::IsTable() const
{
	return lua_type(m_state, m_index) == LUA_TTABLE;
}
