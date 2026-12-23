// State machines that scripts build out of tables.
// File name: inferred (0x4d7170 registers the class "FSM" 0x664da4).
#ifndef STATEMACHINE_H
#define STATEMACHINE_H

#include "LuaScript.h"
#include "Memory.h"

// name: string - "FSM" is the name of the class in Lua. Its states are tables with the functions EnterCondition, Enter, Update,
// ExitCondition and Exit and the number Interval, kept in the registry table "__FSM" under the name of the object.
class Fsm
{
public:
	explicit Fsm(lua_State *L);		// 0x004d7230
	~Fsm();							// 0x004d72d0

	void Reset();					// 0x004d7370
	void Update(float time);		// 0x004d7390
	void RemoveStates();			// 0x004d7720

	static void Register(lua_State *L);	// 0x004d7170
	static void UpdateAll(float time);	// 0x004d7770

	static const char *s_className;	// 0x006c52b4
	static int s_ownedByScripts;	// 0x00695e64

	lua_State *m_lua;		// +0x00
	char m_name[20];		// +0x04, address of the object as text
	float m_interval;		// +0x18, time since the last update of the state
	float m_time;			// +0x1C, time since the start, given to all functions but Update
	int m_restart;			// +0x20, the next update enters the first state
	int m_current;			// +0x24, number of the state, starts at 1
	int m_keepInList;		// +0x28, FSMRemoveAll clears the list itself
};

extern PointerList<Fsm *> g_fsms;	// 0x006c44d0
extern const luaL_reg g_fsmFunctions[];	// 0x0065ad6c

// name: inferred - functions that scripts call on an FSM, and one global function
int FsmUpdate(lua_State *L);		// 0x004d79c0
int FsmReset(lua_State *L);			// 0x004d7980
int FsmAddState(lua_State *L);		// 0x004d77c0
int FsmRemoveState(lua_State *L);	// 0x004d7890
int FsmRemoveAll(lua_State *L);		// 0x004d7940
int FSMRemoveAll(lua_State *L);		// 0x004d70f0

#endif
