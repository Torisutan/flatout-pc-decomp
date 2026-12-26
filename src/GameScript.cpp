// Script functions of the table "GameFlow".
// File name: inferred (0x43d770 registers the functions 0x4412b0..0x442c30).
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "AIDriver.h"
#include "Application.h"
#include "GUI.h"
#include "Game.h"
#include "GameScript.h"
#include "Inventory.h"
#include "Music.h"
#include "NetworkPlayer.h"
#include "NetworkScript.h"
#include "Phrases.h"
#include "Protection.h"
#include "Race.h"
#include "Random.h"
#include "SaveScript.h"
#include "ScriptHost.h"
#include "Scoring.h"
#include "Session.h"
#include "Settings.h"
#include "Sound.h"
#include "Window.h"

// FUNCTION: FLATOUT 0x004412b0
// name: script - registered in 0x43d770
int SetGameMode(lua_State *L)
{
	String name(lua_tostring(L, 1));
	if (name == "SINGLEPLAYER")
		g_game->m_gameMode = GAMEMODE_SINGLEPLAYER;
	else if (name == "JOIN")
		g_game->m_gameMode = GAMEMODE_JOIN;
	else if (name == "HOST")
		g_game->m_gameMode = GAMEMODE_HOST;
	else if (name == "SPLITSCREEN")
		g_game->m_gameMode = GAMEMODE_SPLITSCREEN;
	return 0;
}

// FUNCTION: FLATOUT 0x004413d0
// name: script - registered in 0x43d770
int GetGameMode(lua_State *L)
{
	switch (g_game->m_gameMode)
	{
	case GAMEMODE_SINGLEPLAYER:
		lua_pushstring(L, "SINGLEPLAYER");
		break;
	case GAMEMODE_HOST:
		lua_pushstring(L, "HOST");
		break;
	case GAMEMODE_JOIN:
		lua_pushstring(L, "JOIN");
		break;
	case GAMEMODE_SPLITSCREEN:
		lua_pushstring(L, "SPLITSCREEN");
		break;
	}
	return 1;
}

// FUNCTION: FLATOUT 0x00441460
// name: script - registered in 0x43d770
int SetEventType(lua_State *L)
{
	String name(lua_tostring(L, 1));
	if (name == "RACE")
		g_game->m_eventType = EVENTTYPE_RACE;
	else if (name == "DERBY")
		g_game->m_eventType = EVENTTYPE_DERBY;
	else if (name == "STUNT")
		g_game->m_eventType = EVENTTYPE_STUNT;
	return 0;
}

// FUNCTION: FLATOUT 0x00441540
// name: script - registered in 0x43d770
int GetEventType(lua_State *L)
{
	switch (g_game->m_eventType)
	{
	case EVENTTYPE_RACE:
		lua_pushliteral(L, "RACE");
		break;
	case EVENTTYPE_DERBY:
		lua_pushliteral(L, "DERBY");
		break;
	case EVENTTYPE_STUNT:
		lua_pushliteral(L, "STUNT");
		break;
	}
	return 1;
}

// FUNCTION: FLATOUT 0x004415b0
// name: script - registered in 0x43d770
int GetSubEventType(lua_State *L)
{
	switch (g_game->m_subEventType)
	{
	case SUBEVENTTYPE_NONE:
		lua_pushliteral(L, "NONE");
		break;
	case SUBEVENTTYPE_RACE_NORMAL:
		lua_pushliteral(L, "RACE_NORMAL");
		break;
	case SUBEVENTTYPE_RACE_CAREER:
		lua_pushliteral(L, "RACE_CAREER");
		break;
	case SUBEVENTTYPE_RACE_TIMETRIAL:
		lua_pushliteral(L, "RACE_TIMETRIAL");
		break;
	case SUBEVENTTYPE_RACE_SMASHYSMASH:
		lua_pushliteral(L, "RACE_SMASHYSMASH");
		break;
	case SUBEVENTTYPE_RACE_DOUBLESMASH:
		lua_pushliteral(L, "RACE_DOUBLESMASH");
		break;
	case SUBEVENTTYPE_RACE_TAG:
		lua_pushliteral(L, "RACE_TAG");
		break;
	case SUBEVENTTYPE_DERBY_LASTMANSTANDING:
		lua_pushliteral(L, "DERBY_LASTMANSTANDING");
		break;
	case SUBEVENTTYPE_STUNT_LONGJUMP:
		lua_pushliteral(L, "STUNT_LONGJUMP");
		break;
	case SUBEVENTTYPE_STUNT_DARTS:
		lua_pushliteral(L, "STUNT_DARTS");
		break;
	case SUBEVENTTYPE_STUNT_CURLING:
		lua_pushliteral(L, "STUNT_CURLING");
		break;
	case SUBEVENTTYPE_STUNT_CLOWN:
		lua_pushliteral(L, "STUNT_CLOWN");
		break;
	case SUBEVENTTYPE_STUNT_HIGHJUMP:
		lua_pushliteral(L, "STUNT_HIGHJUMP");
		break;
	case SUBEVENTTYPE_STUNT_BOWLING:
		lua_pushliteral(L, "STUNT_BOWLING");
		break;
	}
	return 1;
}

// FUNCTION: FLATOUT 0x00441770
// name: string - registered in 0x43d770
int SetSubEventType(lua_State *L)
{
	String name(lua_tostring(L, 1));
	if (name == "NONE")
		g_game->m_subEventType = SUBEVENTTYPE_NONE;
	else if (name == "RACE_NORMAL")
		g_game->m_subEventType = SUBEVENTTYPE_RACE_NORMAL;
	else if (name == "RACE_CAREER")
		g_game->m_subEventType = SUBEVENTTYPE_RACE_CAREER;
	else if (name == "RACE_TIMETRIAL")
		g_game->m_subEventType = SUBEVENTTYPE_RACE_TIMETRIAL;
	else if (name == "RACE_SMASHYSMASH")
		g_game->m_subEventType = SUBEVENTTYPE_RACE_SMASHYSMASH;
	else if (name == "RACE_DOUBLESMASH")
		g_game->m_subEventType = SUBEVENTTYPE_RACE_DOUBLESMASH;
	else if (name == "RACE_TAG")
		g_game->m_subEventType = SUBEVENTTYPE_RACE_TAG;
	else if (name == "DERBY_LASTMANSTANDING")
		g_game->m_subEventType = SUBEVENTTYPE_DERBY_LASTMANSTANDING;
	else if (name == "STUNT_LONGJUMP")
		g_game->m_subEventType = SUBEVENTTYPE_STUNT_LONGJUMP;
	else if (name == "STUNT_DARTS")
		g_game->m_subEventType = SUBEVENTTYPE_STUNT_DARTS;
	else if (name == "STUNT_CURLING")
		g_game->m_subEventType = SUBEVENTTYPE_STUNT_CURLING;
	else if (name == "STUNT_CLOWN")
		g_game->m_subEventType = SUBEVENTTYPE_STUNT_CLOWN;
	else if (name == "STUNT_HIGHJUMP")
		g_game->m_subEventType = SUBEVENTTYPE_STUNT_HIGHJUMP;
	else if (name == "STUNT_BOWLING")
		g_game->m_subEventType = SUBEVENTTYPE_STUNT_BOWLING;
	return 0;
}

// FUNCTION: FLATOUT 0x00441a00
// name: script - registered in 0x43d770
int IsCareerMode(lua_State *L)
{
	lua_pushboolean(L, g_game->m_careerMode != 0);
	return 1;
}

// FUNCTION: FLATOUT 0x00441a30
// name: script - registered in 0x43d770
int SetCareerMode(lua_State *L)
{
	g_game->m_careerMode = lua_type(L, 1) != LUA_TNIL;
	return 0;
}

// FUNCTION: FLATOUT 0x00441a60
// name: script - registered in 0x43d770
int IsArenaMode(lua_State *L)
{
	lua_pushboolean(L, g_game->m_arenaMode != 0);
	return 1;
}

// FUNCTION: FLATOUT 0x00441a90
// name: script - registered in 0x43d770
int SetArenaMode(lua_State *L)
{
	g_game->m_arenaMode = lua_type(L, 1) != LUA_TNIL;
	return 0;
}

// FUNCTION: FLATOUT 0x00441ac0
// name: script - registered in 0x43d770
int GetCurrentLevel(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_game->m_currentLevel);
	return 1;
}

// FUNCTION: FLATOUT 0x00441ae0
// name: script - registered in 0x43d770
int SetCurrentLevel(lua_State *L)
{
	g_game->SelectLevel(LuaValue(L, 1).ToInt());
	return 0;
}

// FUNCTION: FLATOUT 0x00441b10
// name: script - registered in 0x43d770
int GetPlayerName(lua_State *L)
{
	const wchar_t *name = g_game->m_localPlayer->m_name.c_str();
	lua_pushlstring(L, (const char *)name, (wcslen(name) + 1) * sizeof(wchar_t));
	return 1;
}

// FUNCTION: FLATOUT 0x00441b60
// name: string - registered in 0x43d770
int SetPlayerName(lua_State *L)
{
	int top = lua_gettop(L);
	lua_settop(L, top);
	return 0;
}

// FUNCTION: FLATOUT 0x00441b80
// name: script - registered in 0x43d770
int SetStuntModePlayerNameFromKeyboard(lua_State *L)
{
	int player = (int)luaL_checknumber(L, 1);
	g_game->SetStuntModePlayerName(player - 1, g_windowManager->m_textInput.c_str());
	return 0;
}

// FUNCTION: FLATOUT 0x00441be0
// name: script - registered in 0x43d770
int SetStuntModePlayerNameToKeyboard(lua_State *L)
{
	int player = (int)luaL_checknumber(L, 1);
	g_windowManager->m_textInput = g_game->m_stuntModePlayerNames[player - 1];
	return 0;
}

// FUNCTION: FLATOUT 0x00441c30
// name: script - registered in 0x43d770
int LocalPlayerIsAI(lua_State *L)
{
	lua_pushboolean(L, g_game->m_localPlayerIsAI);
	return 1;
}

// FUNCTION: FLATOUT 0x00441c50
// name: script - registered in 0x43d770
int SetLocalPlayerIsAI(lua_State *L)
{
	int top = lua_gettop(L);
	bool isAI = LuaValue(L, 2).ToBool() != 0;
	GetGame()->m_localPlayerIsAI = isAI;
	lua_settop(L, top);
	return 0;
}

// FUNCTION: FLATOUT 0x00441ca0
// name: script - registered in 0x43d770
int RaceLevel(lua_State *L)
{
	int top = lua_gettop(L);
	int level = LuaValue(L, 2).ToInt();
	Game *game = g_game;
	game->SelectLevel(level);
	lua_pushnumber(L, (lua_Number)game->StartLevel(level));
	lua_settop(L, top);
	return 1;
}

// FUNCTION: FLATOUT 0x00441d10
// name: string - registered in 0x43d770
int LevelCompleted(lua_State *L)
{
	LuaValue(L, 1).ToInt();
	lua_pushnumber(L, 1);
	return 1;
}

// FUNCTION: FLATOUT 0x00441d50
// name: script - registered in 0x43d770
int LevelUnlocked(lua_State *L)
{
	bool unlocked = GetGame()->IsLevelUnlocked(LuaValue(L, 1).ToInt()) != 0;
	lua_pushboolean(L, unlocked);
	return 1;
}

// FUNCTION: FLATOUT 0x00441da0
// name: script - registered in 0x43d770
int LevelName(lua_State *L)
{
	lua_pushstring(L, GetGame()->GetLevelName(LuaValue(L, 1).ToInt()));
	return 1;
}

// FUNCTION: FLATOUT 0x00441de0
// name: script - registered in 0x43d770
int LevelSelected(lua_State *L)
{
	lua_pushboolean(L, g_game->IsLevelSelected());
	return 1;
}

// FUNCTION: FLATOUT 0x00441e10
// name: script - registered in 0x43d770
int SetPlayerClass(lua_State *L)
{
	Game *game = g_game;
	game->m_playerClass = LuaValue(L, 1).ToInt();
	return 0;
}

// FUNCTION: FLATOUT 0x00441e40
// name: string - registered in 0x43d770
int GetPlayerCar(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_game->m_playerCar);
	return 1;
}

// FUNCTION: FLATOUT 0x00441e70
// name: script - registered in 0x43d770
int SetAutoTransmission(lua_State *L)
{
	int on = (int)luaL_checknumber(L, 1);
	g_game->m_autoTransmission = on ? 1 : 0;
	return 0;
}

// FUNCTION: FLATOUT 0x00441ea0
// name: string - registered in 0x43d770
int GetAutoTransmission(lua_State *L)
{
	lua_pushboolean(L, g_game->m_autoTransmission);
	return 1;
}

// FUNCTION: FLATOUT 0x00441ec0
// name: script - registered in 0x43d770
int SetPlayerCar(lua_State *L)
{
	int car = LuaValue(L, 1).ToInt();
	g_game->m_playerCar = car;
	return 0;
}

// FUNCTION: FLATOUT 0x00441ef0
// name: script - registered in 0x43d770
int GetPlayerCarSkin(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_game->m_playerCarSkin);
	return 1;
}

// FUNCTION: FLATOUT 0x00441f20
// name: script - registered in 0x43d770
int SetPlayerCarSkin(lua_State *L)
{
	int skin = (int)luaL_checknumber(L, 1);
	g_game->m_playerCarSkin = skin;
	return 0;
}

// FUNCTION: FLATOUT 0x00441f50
// name: script - registered in 0x43d770
int GetNumCars(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_settings.m_numCars);
	return 1;
}

// FUNCTION: FLATOUT 0x00441f70
// name: string - registered in 0x43d770
int TimeToString(lua_State *L)
{
	char text[128];
	unsigned int time = LuaValue(L, 1).ToInt() / 10;
	sprintf(text, "%02d:%02d.%02d", time / 6000, time / 100 % 60, time % 100);
	lua_pushstring(L, text);
	return 1;
}

// FUNCTION: FLATOUT 0x00442000
// name: script - registered in 0x43d770
int GetDateTime(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)time(NULL));
	return 1;
}

// FUNCTION: FLATOUT 0x00442030
// name: script - registered in 0x43d770
int DateTimeToString(lua_State *L)
{
	char text[256];
	time_t date = LuaValue(L, 1).ToInt();
	strftime(text, sizeof(text), "%x %X", localtime(&date));
	lua_pushstring(L, text);
	return 1;
}

// FUNCTION: FLATOUT 0x004420a0
// name: script - registered in 0x43d770
int GetPhrase(lua_State *L)
{
	lua_pushstring(L, (const char *)GetPhrase(LuaValue(L, 1).ToInt()));
	return 1;
}

// FUNCTION: FLATOUT 0x00442100
// name: script - registered in 0x43d770
int QuitGame(lua_State *L)
{
	g_game->m_quit = 1;
	return 0;
}

// FUNCTION: FLATOUT 0x00442110
// name: script - registered in 0x43d770
int ScriptsLoaded(lua_State *L)
{
	if (lua_gettop(L) == 0)
	{
		lua_pushboolean(L, g_game->m_scriptsLoaded);
		return 1;
	}
	else
	{
		Game *game = g_game;
		game->m_scriptsLoaded = lua_toboolean(L, 1);
		return 0;
	}
}

// FUNCTION: FLATOUT 0x00442160
// name: script - registered in 0x43d770
int SetNumSplitScreenPlayers(lua_State *L)
{
	int count = (int)lua_tonumber(L, 1);
	g_game->m_numSplitScreenPlayers = count;
	return 0;
}

// FUNCTION: FLATOUT 0x00442190
// name: script - registered in 0x43d770
int GetNumSplitScreenPlayers(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_game->m_numSplitScreenPlayers);
	return 1;
}

// FUNCTION: FLATOUT 0x004421c0
// name: script - registered in 0x43d770
int SetSplitScreenPlayerCar(lua_State *L)
{
	int player = (int)luaL_checknumber(L, 1);
	int car = (int)luaL_checknumber(L, 2);
	g_game->m_splitScreenPlayers[player].m_car = car;
	return 0;
}

// FUNCTION: FLATOUT 0x00442210
// name: script - registered in 0x43d770
int SetSplitScreenPlayerController(lua_State *L)
{
	int player = (int)luaL_checknumber(L, 1);
	int controller = (int)luaL_checknumber(L, 2);
	g_game->m_splitScreenPlayers[player].m_controller = controller;
	return 0;
}

// FUNCTION: FLATOUT 0x00442260
// name: script - registered in 0x43d770
int SetSplitScreenPlayerSkin(lua_State *L)
{
	int player = (int)luaL_checknumber(L, 1);
	int skin = (int)luaL_checknumber(L, 2);
	g_game->m_splitScreenPlayers[player].m_skin = skin;
	return 0;
}

// FUNCTION: FLATOUT 0x004422b0
// name: script - registered in 0x43d770
int SetSplitScreenPlayerAutoTransmission(lua_State *L)
{
	int player = (int)luaL_checknumber(L, 1);
	int on = lua_toboolean(L, 2);
	g_game->m_splitScreenPlayers[player].m_autoTransmission = on ? 1 : 0;
	return 0;
}

// FUNCTION: FLATOUT 0x00442300
// name: script - registered in 0x43d770
int GetLevelHighscore(lua_State *L)
{
	int level = (int)luaL_checknumber(L, 1);
	HighScore *highScore = &g_game->m_highScores.m_arcade[level];
	if (!highScore->m_set)
	{
		lua_pushnil(L);
		return 1;
	}

	lua_newtable(L);
	LuaValue table(L);
	table.SetString("name", highScore->m_name);

	wchar_t text[128];
	int time = highScore->m_time / 10;
	swprintf(text, L"%02d'%02d''%02d", time / 6000, time / 100 % 60, time % 100);
	table.SetString("time", text);

	int score = highScore->m_score;
	swprintf(text, L"%d %s", score, GetPhrase(PHRASE_POINTS));
	table.SetString("points", text);
	swprintf(text, L"$%d", score);
	table.SetString("money", text);
	swprintf(text, L"%d.%d%d %s", score / 100, score / 10 % 10, score % 10, GetPhrase(PHRASE_METERS));
	table.SetString("meters", text);
	return 1;
}

// FUNCTION: FLATOUT 0x00442620
// name: script - registered in 0x43d770
int GetPlayerLevelHighscore(lua_State *L)
{
	int level = (int)luaL_checknumber(L, 1);
	HighScore *highScore = &g_game->m_highScores.m_career[level];
	if (!highScore->m_set)
	{
		lua_pushnil(L);
		return 1;
	}

	lua_newtable(L);
	LuaValue table(L);
	table.SetString("name", highScore->m_name);

	wchar_t text[128];
	int time = highScore->m_time / 10;
	swprintf(text, L"%02d'%02d''%02d", time / 6000, time / 100 % 60, time % 100);
	table.SetString("time", text);
	swprintf(text, L"%d.  %02d'%02d''%02d", highScore->m_car, time / 6000, time / 100 % 60, time % 100);
	table.SetString("ptime", text);

	int score = highScore->m_score;
	swprintf(text, L"%d.  %d %s", highScore->m_car, score, GetPhrase(PHRASE_POINTS));
	table.SetString("ppoints", text);
	swprintf(text, L"%d %s", score, GetPhrase(PHRASE_POINTS));
	table.SetString("points", text);

	swprintf(text, L"%d.  %d.%d%d %s", highScore->m_car, score / 100, score / 10 % 10, score % 10, GetPhrase(PHRASE_METERS));
	table.SetString("pmeters", text);
	swprintf(text, L"%d.%d%d %s", score / 100, score / 10 % 10, score % 10, GetPhrase(PHRASE_METERS));
	table.SetString("meters", text);
	swprintf(text, L"$%d", score);
	table.SetString("money", text);
	return 1;
}

// FUNCTION: FLATOUT 0x00442b30
// name: string - RegisterScript 0x43d770 stores it under this name
int GetPaletteColor(lua_State *L)
{
	LuaState lua(L);
	int index = (int)luaL_checknumber(lua.m_state, 1);
	unsigned int color = g_palette[index];
	lua_newtable(lua.m_state);
	int table = lua_gettop(lua.m_state);
	lua_pushnumber(lua.m_state, (lua_Number)((color >> 16) & 0xFF));
	lua_rawseti(lua.m_state, table, 1);
	lua_pushnumber(lua.m_state, (lua_Number)((color >> 8) & 0xFF));
	lua_rawseti(lua.m_state, table, 2);
	lua_pushnumber(lua.m_state, (lua_Number)(color & 0xFF));
	lua_rawseti(lua.m_state, table, 3);
	lua_pushnumber(lua.m_state, (lua_Number)(color >> 24));
	lua_rawseti(lua.m_state, table, 4);
	return 1;
}

// FUNCTION: FLATOUT 0x00442c30
// name: script
int GetPartUpgradeString(lua_State *L)
{
	wchar_t text[1024];
	luaL_checknumber(L, 2);
	lua_rawgeti(L, 1, 1);
	int index = lua_gettop(L);
	size_t length = 0;
	const char *part = luaL_checklstring(L, index, &length);
	swprintf(text, L"YOU ARE ABOUT TO UPGRADE YOUR CAR WITH\n%s.\nARE YOU SURE?", part);
	PushWideString(L, text);
	return 1;
}

// FUNCTION: FLATOUT 0x00442cc0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk442CC0(int a, int b)
{
	if (g_unk68C478.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68C478.m_object.m_function;
		__int64 context = g_unk68C478.m_object.m_context;
		Arguments442CC0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk442F90(a, b);
}

// FUNCTION: FLATOUT 0x00442d30
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk442D30(int a, int b)
{
	if (g_unk68C478.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68C478.m_object.m_function;
		__int64 context = g_unk68C478.m_object.m_context;
		Arguments442D30 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk443110(a, b);
}

// FUNCTION: FLATOUT 0x00442da0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk442DA0(int a, int b)
{
	if (g_unk68C478.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68C478.m_object.m_function;
		__int64 context = g_unk68C478.m_object.m_context;
		Arguments442DA0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk443290(a, b);
}

// FUNCTION: FLATOUT 0x00442e10
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk442E10(int a, int b)
{
	if (g_unk68C478.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68C478.m_object.m_function;
		__int64 context = g_unk68C478.m_object.m_context;
		Arguments442E10 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4435E0(a, b);
}

// FUNCTION: FLATOUT 0x00442e80
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk442E80(int a, int b)
{
	if (g_unk68C478.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68C478.m_object.m_function;
		__int64 context = g_unk68C478.m_object.m_context;
		Arguments442E80 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk443760(a, b);
}

static const unsigned int g_unk695768[4] = { 0x35DD3DB3, 0x80CFC873, 0x127858B3, 0xCD0382F3 };	// 0x00695768
static const unsigned int g_unk695778[4] = { 0x35D537F2, 0x8847D032, 0x06D440F2, 0x9D0B9AB2 };	// 0x00695778
// FUNCTION: FLATOUT 0x00442f00
// name: inferred - packs both arguments for the protection; the original reads esp with inline assembly, see PackArguments
Arguments442CC0::Arguments442CC0(int *a, int *b)
{
	PackArguments(m_unk0, g_unk695768, g_unk695778, 0x54804080, 0x54804084, 0x10885203, a, b);
}

// FUNCTION: FLATOUT 0x00443390
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk443390(int a, int b)
{
	if (g_unk68BE68.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68BE68.m_object.m_function;
		__int64 context = g_unk68BE68.m_object.m_context;
		Arguments443390 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432DA0(a, b);
}

// FUNCTION: FLATOUT 0x00443400
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk443400(int a, int b)
{
	if (g_unk68D6A8.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68D6A8.m_object.m_function;
		__int64 context = g_unk68D6A8.m_object.m_context;
		Arguments443400 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C6760(a, b);
}

// FUNCTION: FLATOUT 0x00443470
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk443470(int a, int b)
{
	if (g_unk68C478.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68C478.m_object.m_function;
		__int64 context = g_unk68C478.m_object.m_context;
		Arguments443470 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk443A00(a, b);
}

// FUNCTION: FLATOUT 0x004434e0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4434E0(int a, int b)
{
	if (g_unk68C478.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68C478.m_object.m_function;
		__int64 context = g_unk68C478.m_object.m_context;
		Arguments4434E0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk443B80(a, b);
}

static const unsigned int g_unk695708[4] = { 0x4E8490F3, 0x8EC563F3, 0xFD4BFE33, 0x3DE5EDF3 };	// 0x00695708
static const unsigned int g_unk695718[4] = { 0x022088B2, 0x8A4571B2, 0xADE7AE72, 0x6D61E7B2 };	// 0x00695718
// FUNCTION: FLATOUT 0x00443550
// name: inferred - packs both arguments for the protection; the original reads esp with inline assembly, see PackArguments
Arguments442E10::Arguments442E10(int *a, int *b)
{
	PackArguments(m_unk0, g_unk695708, g_unk695718, 0x54804080, 0x54804084, 0x0C884897, a, b);
}

// FUNCTION: FLATOUT 0x00443d70
// name: inferred - compares the type with LUA_TTABLE
// Not inline in LuaTable.h: then the exe would have its copy at Game.cpp, where 0x43efc0 expands it, but it lies behind this file.
// 0x43efc0 also reads members again after calls, as a function does that expands code from a file without /Oa
bool LuaValue::IsTable() const
{
	return lua_type(m_state, m_index) == LUA_TTABLE;
}

// FOLDED: FLATOUT 0x00618e80 ?SetCarController@@YAHPAUlua_State@@@Z
// name: inferred - registered for the scripts as "SetCarController" with this address, does nothing
int SetCarController(lua_State *L)
{
	return 0;
}
