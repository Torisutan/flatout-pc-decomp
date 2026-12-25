// File name: inferred (functions 0x4d70f0..0x4d79c0 in address order).
#include "StateMachine.h"
#include "LuaObject.h"
#include "LuaTable.h"
#include "ScriptHost.h"
#include <stdio.h>

const char *Fsm::s_className;
int Fsm::s_ownedByScripts = 1;
PointerList<Fsm *> g_fsms;

const luaL_reg g_fsmFunctions[] =
{
	{ "Update", FsmUpdate },
	{ "Reset", FsmReset },
	{ "AddState", FsmAddState },
	{ "RemoveState", FsmRemoveState },
	{ "RemoveAll", FsmRemoveAll },
	{ NULL, NULL }
};

// FUNCTION: FLATOUT 0x004d70f0
// name: script
int FSMRemoveAll(lua_State *L)
{
	lua_pushliteral(L, "__FSM");
	lua_pushnil(L);
	lua_rawset(L, LUA_REGISTRYINDEX);
	for (Fsm **i = g_fsms.Begin(); i != g_fsms.End(); i++)
	{
		Fsm *fsm = *i;
		fsm->m_keepInList = 1;
		delete fsm;
	}
	g_fsms.Clear();
	return 0;
}

// FUNCTION: FLATOUT 0x004d7170
// name: inferred - registers the class "FSM" 0x664da4
void Fsm::Register(lua_State *L)
{
	s_className = "FSM";
	RegisterLuaClass(L, s_className, CreateObject<Fsm>, DestroyObject<Fsm>);
	AddClassFunctions(L, s_className, g_fsmFunctions);
	SetFunction(L, LUA_GLOBALSINDEX, "FSMRemoveAll", FSMRemoveAll);
	lua_pushliteral(L, "__FSM");
	lua_newtable(L);
	lua_rawset(L, LUA_REGISTRYINDEX);
	g_fsms.Clear();
}

// FUNCTION: FLATOUT 0x004d7230
// name: inferred - makes an empty table of states
Fsm::Fsm(lua_State *L)
{
	m_restart = 0;
	m_current = 1;
	m_lua = L;
	s_ownedByScripts = 0;
	Reset();
	m_keepInList = 0;
	lua_pushliteral(m_lua, "__FSM");
	lua_rawget(m_lua, LUA_REGISTRYINDEX);
	sprintf(m_name, "%0x", this);
	lua_pushstring(m_lua, m_name);
	lua_newtable(m_lua);
	lua_rawset(m_lua, -3);
	lua_pop(m_lua, 1);
	g_fsms.Add(this);
}

// FUNCTION: FLATOUT 0x004d72d0
// name: inferred - takes the states out of the registry and the object out of the list
Fsm::~Fsm()
{
	lua_pushliteral(m_lua, "__FSM");
	lua_rawget(m_lua, LUA_REGISTRYINDEX);
	lua_pushstring(m_lua, m_name);
	lua_pushnil(m_lua);
	lua_rawset(m_lua, -3);
	lua_pop(m_lua, 1);
	if (!m_keepInList)
	{
		Fsm **fsm = g_fsms.Begin();
		while (fsm != g_fsms.End() && *fsm != this)
			fsm++;
		g_fsms.Erase(fsm);
	}
}

// FUNCTION: FLATOUT 0x004d7370
// name: inferred - "Reset" of the class calls it
void Fsm::Reset()
{
	m_interval = 0.0f;
	m_time = 0.0f;
	m_current = 1;
	m_restart = 1;
}

// FUNCTION: FLATOUT 0x004d7390
// name: inferred - "Update" of the class calls it
void Fsm::Update(float time)
{
	lua_State *L = m_lua;
	LuaStackGuard guard(L);
	LuaValue states = LuaValue(L, LUA_REGISTRYINDEX)["__FSM"][m_name];
	if (states.GetCount() == 0)
		return;
	if (m_restart)
		m_current = 1;
	if (m_current > states.GetCount())
		m_current = states.GetCount();
	LuaValue state = states[m_current];
	if (m_restart)
	{
		LuaValue enter = state["Enter"];
		if (enter.IsFunction())
		{
			lua_pushvalue(state.m_state, state.m_index);
			lua_pushnumber(L, m_time);
			lua_call(enter.m_state, 2, 0);
		}
		m_restart = 0;
	}
	m_interval += time;
	m_time += time;
	if (state.GetFloat("Interval") < m_interval)
	{
		int next = -1;
		if (m_current < states.GetCount())
		{
			LuaStackGuard guard(L);
			LuaValue nextState = states[m_current + 1];
			LuaValue condition = nextState["EnterCondition"];
			if (condition.IsFunction())
			{
				lua_pushvalue(nextState.m_state, nextState.m_index);
				lua_pushnumber(L, m_time);
				lua_call(condition.m_state, 2, 1);
				if (LuaValue(m_lua, lua_gettop(L)).ToBool())
					next = m_current + 1;
			}
		}
		if (next == -1)
		{
			LuaValue condition = state["ExitCondition"];
			if (condition.IsFunction())
			{
				lua_pushvalue(state.m_state, state.m_index);
				lua_pushnumber(L, m_time);
				lua_call(condition.m_state, 2, 1);
				if (LuaValue(m_lua, lua_gettop(L)).ToBool())
					next = m_current - 1;
			}
		}
		if (next == -1 || next == m_current)
		{
			LuaValue update = state["Update"];
			if (update.IsFunction())
			{
				lua_pushvalue(state.m_state, state.m_index);
				lua_pushnumber(L, m_interval);
				lua_call(update.m_state, 2, 0);
			}
		}
		else
		{
			LuaValue exit = state["Exit"];
			if (exit.IsFunction())
			{
				lua_pushvalue(state.m_state, state.m_index);
				lua_pushnumber(L, m_time);
				lua_call(exit.m_state, 2, 0);
			}
			if (next > 0)
			{
				LuaValue nextState = states[next];
				LuaValue enter = nextState["Enter"];
				if (enter.IsFunction())
				{
					lua_pushvalue(nextState.m_state, nextState.m_index);
					lua_pushnumber(L, m_time);
					lua_call(enter.m_state, 2, 0);
				}
			}
			m_current = next;
		}
		m_interval = 0.0f;
	}
}

// FUNCTION: FLATOUT 0x004d7720
// name: inferred - puts a new empty table in the place of the states
void Fsm::RemoveStates()
{
	lua_pushliteral(m_lua, "__FSM");
	lua_rawget(m_lua, LUA_REGISTRYINDEX);
	lua_pushstring(m_lua, m_name);
	lua_newtable(m_lua);
	lua_rawset(m_lua, -3);
	lua_pop(m_lua, 1);
}

// FUNCTION: FLATOUT 0x004d7770
// name: inferred - updates every object in the list
void Fsm::UpdateAll(float time)
{
	for (int i = 0; i < g_fsms.GetCount(); i++)
		g_fsms[i]->Update(time);
}

// FUNCTION: FLATOUT 0x004d77c0
// name: inferred - "AddState" of the class "FSM", returns the number of the new state
int FsmAddState(lua_State *L)
{
	Fsm *fsm = *ToObject<Fsm>(L, 1);
	luaL_checktype(L, 2, LUA_TTABLE);
	lua_pushliteral(L, "__FSM");
	lua_rawget(L, LUA_REGISTRYINDEX);
	lua_pushstring(L, fsm->m_name);
	lua_rawget(L, -2);
	lua_remove(L, -2);
	int number = luaL_getn(L, -1) + 1;
	lua_pushvalue(L, 2);
	lua_rawseti(L, -2, number);
	luaL_setn(L, -1, number);
	lua_remove(L, -1);
	lua_pushnumber(L, (lua_Number)number);
	return 1;
}

// FUNCTION: FLATOUT 0x004d7890
// name: inferred - "RemoveState" of the class "FSM"
int FsmRemoveState(lua_State *L)
{
	Fsm *fsm = *ToObject<Fsm>(L, 1);
	int number = luaL_checkint(L, 2);
	lua_pushliteral(L, "__FSM");
	lua_rawget(L, LUA_REGISTRYINDEX);
	lua_pushstring(L, fsm->m_name);
	lua_rawget(L, -2);
	lua_remove(L, -2);
	lua_pushnil(L);
	lua_rawseti(L, -2, number);
	lua_remove(L, -1);
	if (number < fsm->m_current)
		fsm->m_current--;
	return 0;
}

// FUNCTION: FLATOUT 0x004d7940
// name: inferred - "RemoveAll" of the class "FSM"
int FsmRemoveAll(lua_State *L)
{
	(*ToObject<Fsm>(L, 1))->RemoveStates();
	return 0;
}

// FUNCTION: FLATOUT 0x004d7980
// name: inferred - "Reset" of the class "FSM"
int FsmReset(lua_State *L)
{
	(*ToObject<Fsm>(L, 1))->Reset();
	return 0;
}

// FUNCTION: FLATOUT 0x004d79c0
// name: inferred - "Update" of the class "FSM"
int FsmUpdate(lua_State *L)
{
	Fsm *fsm = *ToObject<Fsm>(L, 1);
	float time = luaL_checknumber(L, 2);
	fsm->Update(time);
	return 0;
}
