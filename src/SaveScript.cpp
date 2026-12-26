// Script functions of the table "Save".
// File name: inferred (functions 0x4457a0..0x4462af in address order).
#include "Game.h"
#include "Phrases.h"
#include "SaveScript.h"
#include "ScriptHost.h"

// FUNCTION: FLATOUT 0x004457a0
// name: script - registered in 0x43d770
int CheckSaveDevice(lua_State *L)
{
	int full = LuaValue(L, 1).ToInt();
	if (g_game->m_saveFlowState != 6)
	{
		g_game->m_saveFlowState = 6;
		g_game->m_saveFlowStep = 25;
		g_game->m_unk2C90 = 0;
		g_game->m_unk2948 = full ? 1 : 0;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00445800
// name: script - registered in 0x43d770
int GetSaveFlowResult(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_game->m_saveFlowResult);
	return 1;
}

// FUNCTION: FLATOUT 0x00445830
// name: script - registered in 0x43d770
int GetSaveFlowState(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_game->m_saveFlowState);
	return 1;
}

// FUNCTION: FLATOUT 0x00445860
// name: script - registered in 0x43d770
int GetSaveFlowDeviceStatus(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_game->m_saveFlowDeviceStatus);
	return 1;
}

// FUNCTION: FLATOUT 0x00445890
// name: script - registered in 0x43d770
int GetSaveGameInfoValid(lua_State *L)
{
	lua_pushboolean(L, g_game->IsSaveGameInfoValid());
	return 1;
}

// FUNCTION: FLATOUT 0x004458c0
// name: script - registered in 0x43d770
int GetSaveGameInfo(lua_State *L)
{
	int slot = LuaValue(L, 1).ToInt();
	if (!g_game->m_saveGameInfo[slot].m_unk0)
	{
		lua_pushnil(L);
		return 1;
	}

	lua_newtable(L);
	LuaValue table(L);
	if (g_game->m_saveGameInfo[slot].m_unk50)
	{
		SetInteger(L, table.m_index, "slot", g_game->m_saveGameInfo[slot].m_slot);
		if (g_game->m_saveGameInfo[slot].m_slot != -1)
		{
			table.SetString("name", g_game->m_saveGameInfo[slot].m_name);
			SetInteger(L, table.m_index, "money", g_game->m_saveGameInfo[slot].m_money);
			SetInteger(L, table.m_index, "car", g_game->m_saveGameInfo[slot].m_car);
			SetInteger(L, table.m_index, "difficulty", g_game->m_saveGameInfo[slot].m_difficulty);
			SetBoolean(L, table.m_index, "careercarselected", g_game->m_saveGameInfo[slot].m_careerCarSelected != 0);
			SetInteger(L, table.m_index, "races_completed", g_game->m_saveGameInfo[slot].m_racesCompleted);
			SetInteger(L, table.m_index, "races_max", 36);
		}
		SetBoolean(L, table.m_index, "valid", true);
	}
	else
	{
		table.SetString("name", GetPhrase(PHRASE_EMPTY_SLOT));
		SetInteger(L, table.m_index, "money", 0);
		SetInteger(L, table.m_index, "car", 0);
		SetInteger(L, table.m_index, "slot", g_game->m_saveGameInfo[slot].m_slot);
		SetBoolean(L, table.m_index, "careercarselected", false);
		SetInteger(L, table.m_index, "races_completed", 1);
		SetInteger(L, table.m_index, "races_max", 1);
	}
	return 1;
}

// FUNCTION: FLATOUT 0x00445c40
// name: script - registered in 0x43d770
int GetSaveDeviceInfo(lua_State *L)
{
	g_saveDevice->Refresh();
	while (!g_saveDevice->IsIdle())
		;
	SaveDeviceInfo info = g_saveDevice->m_info;
	lua_newtable(L);
	int table = lua_gettop(L);
	SetNumber(L, table, "freespace", (lua_Number)info.m_freeSpace);
	SetNumber(L, table, "usedspace", (lua_Number)info.m_usedSpace);
	SetNumber(L, table, "minrecommended", (lua_Number)info.m_minRecommended);
	SetNumber(L, table, "requiredspace", (lua_Number)info.m_requiredSpace);
	return 1;
}

// FUNCTION: FLATOUT 0x00445d40
// name: script - registered in 0x43d770
int LoadPlayerProfile(lua_State *L)
{
	int slot = (int)luaL_checknumber(L, 1);
	if (g_game->m_saveFlowState != SAVEFLOW_LOADPLAYERPROFILE && g_game->m_saveFlowState != SAVEFLOW_SAVEPLAYERPROFILE)
	{
		g_game->m_unk2C90 = 0;
		g_game->m_saveFlowSlot = slot;
		g_game->m_saveFlowState = SAVEFLOW_LOADPLAYERPROFILE;
		g_game->m_saveFlowStep = 2;
		g_game->m_unk2938 = 0;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00445da0
// name: string - registered in 0x43d770
int SavePlayerProfile(lua_State *L)
{
	int slot = (int)luaL_checknumber(L, 1);
	if (g_game->m_saveFlowState != SAVEFLOW_SAVEPLAYERPROFILE && g_game->m_saveFlowState != SAVEFLOW_LOADPLAYERPROFILE)
	{
		g_game->m_unk2C90 = 0;
		g_game->m_unk2950 = 0;
		g_game->m_saveFlowSlot = slot;
		g_game->m_saveFlowState = SAVEFLOW_SAVEPLAYERPROFILE;
		g_game->m_saveFlowStep = 10;
		g_game->m_unk2938 = 0;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00445e10
// name: script - registered in 0x43d770
int LoadOptions(lua_State *L)
{
	g_game->m_unk2C90 = 0;
	g_game->m_unk2930 = 0;
	g_game->m_saveFlowState = 4;
	g_game->m_saveFlowStep = 48;
	return 0;
}

// FUNCTION: FLATOUT 0x00445e40
// name: script - registered in 0x43d770
int SaveOptions(lua_State *L)
{
	if (g_game->m_unk2918)
		g_game->m_unk2930 = 0;
	g_game->m_saveFlowState = 5;
	g_game->m_saveFlowStep = 39;
	return 0;
}

// FUNCTION: FLATOUT 0x00445e70
// name: script - registered in 0x43d770
int DeleteSave(lua_State *L)
{
	int slot = (int)luaL_checknumber(L, 1);
	g_saveDevice->Delete(1, slot);
	while (!g_saveDevice->IsIdle())
		;
	g_game->ClearSaveGameInfo(slot);
	lua_pushboolean(L, g_saveDevice->m_lastError == 0);
	return 1;
}

// FUNCTION: FLATOUT 0x00445f00
// name: script - registered in 0x43d770
int CheckDeviceState(lua_State *L)
{
	g_saveDevice->Refresh();
	while (!g_saveDevice->IsIdle())
		;
	lua_pushnumber(L, (lua_Number)g_saveDevice->m_state);
	return 1;
}

// FUNCTION: FLATOUT 0x00445f40
// name: script - registered in 0x43d770
int RefreshSaves(lua_State *L)
{
	g_saveDevice->Refresh();
	while (!g_saveDevice->IsIdle())
		;
	return 0;
}

// FUNCTION: FLATOUT 0x00445f70
// name: string - registered in 0x43d770
int GetLastError(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_saveDevice->m_lastError);
	return 1;
}

// FUNCTION: FLATOUT 0x00445f90
// name: script - registered in 0x43d770
int GetNumExistingSaves(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_saveDevice->GetNumExistingSaves(1));
	return 1;
}

// FUNCTION: FLATOUT 0x00445fd0
// name: script - registered in 0x43d770
int GetNumSlots(lua_State *L)
{
	int numSlots = g_saveDevice->GetNumSlots(1);
	lua_pushnumber(L, (lua_Number)numSlots);
	return 1;
}

// FUNCTION: FLATOUT 0x00446000
// name: script - registered in 0x43d770
int GetNumUsableSlots(lua_State *L)
{
	int numSlots = g_saveDevice->GetNumUsableSlots(1);
	lua_pushnumber(L, (lua_Number)numSlots);
	return 1;
}

// FUNCTION: FLATOUT 0x00446030
// name: script - registered in 0x43d770
int GetNumFreeSlots(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_saveDevice->GetNumFreeSlots(1));
	return 1;
}

// FUNCTION: FLATOUT 0x00446060
// name: script - registered in 0x43d770
int FormatMemoryCard(lua_State *L)
{
	Game *game = g_game;
	g_saveDevice->Format();
	game->m_saveState = SAVESTATE_FORMAT;
	return 0;
}

// FUNCTION: FLATOUT 0x00446080
// name: script - registered in 0x43d770
int UpdateSaveFlow(lua_State *L)
{
	lua_pushboolean(L, g_game->AdvanceSaveFlow());
	return 1;
}

// FUNCTION: FLATOUT 0x004460a0
// name: script - registered in 0x43d770
int UpdateSaveGameInfo(lua_State *L)
{
	if (g_game->m_saveFlowState == SAVEFLOW_NONE)
	{
		g_game->m_unk2C84 = g_game->m_saveFlowDeviceStatus;
		g_game->m_saveFlowState = SAVEFLOW_GETSAVEINFO;
		g_game->m_saveFlowStep = 0;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004460e0
// name: script - registered in 0x43d770
int LoadPlayerData(lua_State *L)
{
	int slot = LuaValue(L, 1).ToInt();
	Game *game = g_game;
	game->m_saveFile = g_saveDevice->Load(1, slot);
	game->m_saveState = game->m_saveFile ? SAVESTATE_LOADPLAYER : SAVESTATE_LOADPLAYERERROR;
	lua_pushnumber(L, 0);
	return 1;
}

// FUNCTION: FLATOUT 0x00446140
// name: script - registered in 0x43d770
int SavePlayerData(lua_State *L)
{
	int slot = LuaValue(L, 1).ToInt();
	lua_pushnumber(L, (lua_Number)g_game->WritePlayerData(slot));
	return 1;
}

// FUNCTION: FLATOUT 0x00446190
// name: script - registered in 0x43d770
int LoadSystemData(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_game->ReadSystemData());
	while (g_game->UpdateSaveState() == 13)
		;
	g_game->m_saveState = SAVESTATE_NONE;
	return 1;
}

// FUNCTION: FLATOUT 0x004461f0
// name: string - registered in 0x43d770
int SaveSystemData(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_game->WriteSystemData());
	while (g_game->UpdateSaveState() == 10)
		;
	g_game->m_saveState = SAVESTATE_NONE;
	return 1;
}

// FUNCTION: FLATOUT 0x00446250
// name: script - registered in 0x43d770
int GetLastSaveSlotUsed(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_game->m_lastSaveSlot);
	return 1;
}

// FUNCTION: FLATOUT 0x00446280
// name: string - registered in 0x43d770
int GetSaveStatus(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_game->m_saveState);
	return 1;
}

// FUNCTION: FLATOUT 0x004462a0
// name: script - registered in 0x43d770
int ResetSaveState(lua_State *L)
{
	g_game->m_saveState = SAVESTATE_NONE;
	return 0;
}

// FOLDED: FLATOUT 0x00618e80 ?LaunchDashboard@@YAHPAUlua_State@@@Z
// name: inferred - registered for the scripts as "LaunchDashboard" with this address, does nothing on the PC
int LaunchDashboard(lua_State *L)
{
	return 0;
}
