// Script functions of the table "GameFlow" and the registration of the game's script tables.
// File name: inferred (0x43d770 registers the functions 0x4412b0..0x4462a0).
// Not written yet: the two highscore functions.
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "AIDriver.h"
#include "Application.h"
#include "GUI.h"
#include "Game.h"
#include "Inventory.h"
#include "Music.h"
#include "NetworkPlayer.h"
#include "NetworkScript.h"
#include "Phrases.h"
#include "Race.h"
#include "Random.h"
#include "SaveScript.h"
#include "ScriptHost.h"
#include "Scoring.h"
#include "Session.h"
#include "Settings.h"
#include "Sound.h"
#include "Window.h"

Game *g_game;
int g_unk6BFFD0;
float g_resetTimeAir;
float g_resetTimeJam;
float g_resetTimeOutOfTrack;
float g_resetTimeIllegal1;
float g_resetTimeIllegal2;
int g_numPlayers;
int g_numCars;

// name: inferred - names of the computer drivers
const wchar_t *g_driverNames[7] =
{
	L"FRANK BENTON",
	L"SUE O'NEILL",
	L"TANIA GRAHAM",
	L"KATIE DAGGER",
	L"RAY SMITH",
	L"PAUL MCGUIRE",
	L"SETH BELLING"
};

// FUNCTION: FLATOUT 0x0043d4c0
// name: inferred - destructor
Game::~Game()
{
	if (m_unk28FC)
	{
		free(m_unk28FC);
		m_unk28FC = NULL;
	}
	if (m_race)
	{
		delete m_race;
		m_race = NULL;
	}
}
Heap g_stringHeap = { 0, 0, 0x10000, 0x4000 };
Heap g_wideStringHeap = { 0, 0, 0x8000, 0x1000 };
const char *g_compileDate = "Version 0.28  build 2004.09.20";	// 0x0068bdf0

// name: script - registered in 0x43d770
int GetPaletteColor(lua_State *L);
int GetPartUpgradeString(lua_State *L);
int SetCarController(lua_State *L);	// 0x00618e80
static int SetStuntModePlayerNameToKeyboard(lua_State *L);
static int SetStuntModePlayerNameFromKeyboard(lua_State *L);
static int GetLevelHighscore(lua_State *L);
static int GetPlayerLevelHighscore(lua_State *L);
static int GetGameMode(lua_State *L);
static int SetSubEventType(lua_State *L);
static int SetEventType(lua_State *L);
static int SetGameMode(lua_State *L);
static int GetEventType(lua_State *L);
static int GetSubEventType(lua_State *L);
static int IsCareerMode(lua_State *L);
static int SetCareerMode(lua_State *L);
static int IsArenaMode(lua_State *L);
static int SetArenaMode(lua_State *L);
static int GetCurrentLevel(lua_State *L);
static int SetCurrentLevel(lua_State *L);
static int GetPlayerName(lua_State *L);
static int SetPlayerName(lua_State *L);
static int LocalPlayerIsAI(lua_State *L);
static int SetLocalPlayerIsAI(lua_State *L);
static int RaceLevel(lua_State *L);
static int LevelCompleted(lua_State *L);
static int LevelUnlocked(lua_State *L);
static int LevelName(lua_State *L);
static int LevelSelected(lua_State *L);
static int SetPlayerClass(lua_State *L);
static int GetPlayerCar(lua_State *L);
static int SetAutoTransmission(lua_State *L);
static int GetAutoTransmission(lua_State *L);
static int SetPlayerCar(lua_State *L);
static int GetPlayerCarSkin(lua_State *L);
static int SetPlayerCarSkin(lua_State *L);
static int GetNumCars(lua_State *L);
static int TimeToString(lua_State *L);
static int GetDateTime(lua_State *L);
static int DateTimeToString(lua_State *L);
static int GetPhrase(lua_State *L);
static int QuitGame(lua_State *L);
static int ScriptsLoaded(lua_State *L);
static int SetNumSplitScreenPlayers(lua_State *L);
static int GetNumSplitScreenPlayers(lua_State *L);
static int SetSplitScreenPlayerCar(lua_State *L);
static int SetSplitScreenPlayerController(lua_State *L);
static int SetSplitScreenPlayerSkin(lua_State *L);
static int SetSplitScreenPlayerAutoTransmission(lua_State *L);

// FUNCTION: FLATOUT 0x0043d550
// name: inferred - reads two settings files, starts with an empty profile and makes the script tables
void Game::Init()
{
	LuaState lua("unnamed");
	lua.RunFile("data/settings/game.ini", 0);
	g_resetTimeAir = lua.GetFloat("ResetTimeAir");
	g_resetTimeJam = lua.GetFloat("ResetTimeJam");
	g_resetTimeOutOfTrack = lua.GetFloat("ResetTimeOutOfTrack");
	g_resetTimeIllegal1 = lua.GetFloat("ResetTimeIllegal1");
	g_resetTimeIllegal2 = lua.GetFloat("ResetTimeIllegal2");
	g_numCars = 3;
	g_numPlayers = 8;
	if (FileExists("data/settings/cars.cfg", 0))
	{
		lua.RunFile("data/settings/cars.cfg", 0);
		g_numPlayers = lua.GetInt("NumPlayers");
		g_numCars = lua.GetInt("NumCars");
	}
	m_localPlayer = NULL;
	m_profile.Reset();
	RegisterScript();
}

// FUNCTION: FLATOUT 0x0043d770
// name: inferred - creates the script tables GameFlow, Save, EventType and SubEventType
void Game::RegisterScript()
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	int top = lua_gettop(L);
	SetFunction(L, LUA_GLOBALSINDEX, "GetPaletteColor", GetPaletteColor);
	SetFunction(L, LUA_GLOBALSINDEX, "GetPartUpgradeString", GetPartUpgradeString);
	SetString(L, LUA_GLOBALSINDEX, "CompileDate", g_compileDate);

	lua_newtable(L);
	int table = lua_gettop(L);
	lua_pushstring(L, "GameFlow");
	lua_pushvalue(L, table);
	lua_settable(L, LUA_GLOBALSINDEX);
	SetFunction(L, table, "SetCarController", SetCarController);
	SetFunction(L, table, "SetGameMode", SetGameMode);
	SetFunction(L, table, "GetGameMode", GetGameMode);
	SetFunction(L, table, "GetEventType", GetEventType);
	SetFunction(L, table, "SetEventType", SetEventType);
	SetFunction(L, table, "SetSubEventType", SetSubEventType);
	SetFunction(L, table, "GetSubEventType", GetSubEventType);
	SetFunction(L, table, "IsCareerMode", IsCareerMode);
	SetFunction(L, table, "SetCareerMode", SetCareerMode);
	SetFunction(L, table, "IsArenaMode", IsArenaMode);
	SetFunction(L, table, "SetArenaMode", SetArenaMode);
	SetFunction(L, table, "SetAutoTransmission", SetAutoTransmission);
	SetFunction(L, table, "GetAutoTransmission", GetAutoTransmission);
	SetFunction(L, table, "SetSplitScreenPlayerCar", SetSplitScreenPlayerCar);
	SetFunction(L, table, "SetSplitScreenPlayerController", SetSplitScreenPlayerController);
	SetFunction(L, table, "SetSplitScreenPlayerSkin", SetSplitScreenPlayerSkin);
	SetFunction(L, table, "SetSplitScreenPlayerAutoTransmission", SetSplitScreenPlayerAutoTransmission);
	SetFunction(L, table, "QuitGame", QuitGame);
	SetFunction(L, table, "GetPlayerName", GetPlayerName);
	SetFunction(L, table, "SetPlayerName", SetPlayerName);
	SetFunction(L, table, "SetStuntModePlayerNameToKeyboard", SetStuntModePlayerNameToKeyboard);
	SetFunction(L, table, "SetStuntModePlayerNameFromKeyboard", SetStuntModePlayerNameFromKeyboard);
	SetFunction(L, table, "LocalPlayerIsAI", LocalPlayerIsAI);
	SetFunction(L, table, "SetLocalPlayerIsAI", SetLocalPlayerIsAI);
	SetFunction(L, table, "RaceLevel", RaceLevel);
	SetFunction(L, table, "GetPhrase", GetPhrase);
	SetFunction(L, table, "LevelCompleted", LevelCompleted);
	SetFunction(L, table, "LevelUnlocked", LevelUnlocked);
	SetFunction(L, table, "LevelName", LevelName);
	SetFunction(L, table, "LevelSelected", LevelSelected);
	SetFunction(L, table, "GetLevelHighscore", GetLevelHighscore);
	SetFunction(L, table, "GetPlayerLevelHighscore", GetPlayerLevelHighscore);
	SetFunction(L, table, "SetPlayerClass", SetPlayerClass);
	SetFunction(L, table, "GetPlayerCar", GetPlayerCar);
	SetFunction(L, table, "SetPlayerCar", SetPlayerCar);
	SetFunction(L, table, "GetPlayerCarSkin", GetPlayerCarSkin);
	SetFunction(L, table, "SetPlayerCarSkin", SetPlayerCarSkin);
	SetFunction(L, table, "GetNumCars", GetNumCars);
	SetFunction(L, table, "GetDateTime", GetDateTime);
	SetFunction(L, table, "DateTimeToString", DateTimeToString);
	SetFunction(L, table, "TimeToString", TimeToString);
	SetFunction(L, table, "SetNumSplitScreenPlayers", SetNumSplitScreenPlayers);
	SetFunction(L, table, "GetNumSplitScreenPlayers", GetNumSplitScreenPlayers);
	SetFunction(L, table, "GetCurrentLevel", GetCurrentLevel);
	SetFunction(L, table, "SetCurrentLevel", SetCurrentLevel);
	SetFunction(L, table, "ScriptsLoaded", ScriptsLoaded);
	SetFunction(L, LUA_GLOBALSINDEX, "GetPhrase", GetPhrase);

	lua_newtable(L);
	table = lua_gettop(L);
	lua_pushstring(L, "Save");
	lua_pushvalue(L, table);
	lua_settable(L, LUA_GLOBALSINDEX);
	SetFunction(L, table, "GetSaveFlowResult", GetSaveFlowResult);
	SetFunction(L, table, "GetSaveFlowState", GetSaveFlowState);
	SetFunction(L, table, "GetSaveFlowDeviceStatus", GetSaveFlowDeviceStatus);
	SetFunction(L, table, "UpdateSaveFlow", UpdateSaveFlow);
	SetFunction(L, table, "UpdateSaveGameInfo", UpdateSaveGameInfo);
	SetFunction(L, table, "LoadPlayerProfile", LoadPlayerProfile);
	SetFunction(L, table, "SavePlayerProfile", SavePlayerProfile);
	SetFunction(L, table, "LoadOptions", LoadOptions);
	SetFunction(L, table, "SaveOptions", SaveOptions);
	SetFunction(L, table, "GetSaveGameInfoValid", GetSaveGameInfoValid);
	SetFunction(L, table, "CheckSaveDevice", CheckSaveDevice);
	SetFunction(L, table, "CheckDeviceState", CheckDeviceState);
	SetFunction(L, table, "RefreshSaves", RefreshSaves);
	SetFunction(L, table, "GetLastError", GetLastError);
	SetFunction(L, table, "GetNumExistingSaves", GetNumExistingSaves);
	SetFunction(L, table, "FormatMemoryCard", FormatMemoryCard);
	SetFunction(L, table, "DeleteSave", DeleteSave);
	SetFunction(L, table, "LoadPlayerData", LoadPlayerData);
	SetFunction(L, table, "SavePlayerData", SavePlayerData);
	SetFunction(L, table, "LoadSystemData", LoadSystemData);
	SetFunction(L, table, "SaveSystemData", SaveSystemData);
	SetFunction(L, table, "GetNumSlots", GetNumSlots);
	SetFunction(L, table, "GetNumUsableSlots", GetNumUsableSlots);
	SetFunction(L, table, "GetNumFreeSlots", GetNumFreeSlots);
	SetFunction(L, table, "GetSaveGameInfo", GetSaveGameInfo);
	SetFunction(L, table, "GetSaveDeviceInfo", GetSaveDeviceInfo);
	SetFunction(L, table, "GetLastSaveSlotUsed", GetLastSaveSlotUsed);
	SetFunction(L, table, "GetSaveStatus", GetSaveStatus);
	SetFunction(L, table, "ResetSaveState", ResetSaveState);
	SetFunction(L, table, "LaunchDashboard", LaunchDashboard);
	SetNumber(L, table, "SAVEFLOW_NONE", SAVEFLOW_NONE);
	SetNumber(L, table, "SAVEFLOW_GETSAVEINFO", SAVEFLOW_GETSAVEINFO);
	SetNumber(L, table, "SAVEFLOW_LOADPLAYERPROFILE", SAVEFLOW_LOADPLAYERPROFILE);
	SetNumber(L, table, "SAVEFLOW_SAVEPLAYERPROFILE", SAVEFLOW_SAVEPLAYERPROFILE);
	SetNumber(L, table, "SAVEFLOW_OK", SAVEFLOW_OK);
	SetNumber(L, table, "SAVEFLOW_ERROR", SAVEFLOW_ERROR);
	SetNumber(L, table, "SAVEFLOW_USER_BACK", SAVEFLOW_USER_BACK);
	SetNumber(L, table, "SAVEFLOW_DEVICESTATUS_OK", SAVEFLOW_DEVICESTATUS_OK);
	SetNumber(L, table, "SAVEFLOW_DEVICESTATUS_UNFORMATTED", SAVEFLOW_DEVICESTATUS_UNFORMATTED);
	SetNumber(L, table, "SAVEFLOW_DEVICESTATUS_NOTAVAILABLE", SAVEFLOW_DEVICESTATUS_NOTAVAILABLE);
	SetNumber(L, table, "SAVEFLOW_DEVICESTATUS_NOTENOUGHSPACE", SAVEFLOW_DEVICESTATUS_NOTENOUGHSPACE);
	SetNumber(L, table, "SAVEFLOW_DEVICESTATUS_CHANGED", SAVEFLOW_DEVICESTATUS_CHANGED);
	SetNumber(L, table, "SAVE_ERROR_NONE", SAVE_ERROR_NONE);
	SetNumber(L, table, "SAVE_ERROR_SAVE_NOT_FOUND", SAVE_ERROR_SAVE_NOT_FOUND);
	SetNumber(L, table, "SAVE_ERROR_NOT_ENOUGH_SPACE", SAVE_ERROR_NOT_ENOUGH_SPACE);
	SetNumber(L, table, "SAVE_ERROR_TOO_MANY_SAVES", SAVE_ERROR_TOO_MANY_SAVES);
	SetNumber(L, table, "SAVE_ERROR_DEVICE_UNPLUGGED", SAVE_ERROR_DEVICE_UNPLUGGED);
	SetNumber(L, table, "SAVE_DEVICE_OK", SAVE_DEVICE_OK);
	SetNumber(L, table, "SAVE_DEVICE_CHANGED", SAVE_DEVICE_CHANGED);
	SetNumber(L, table, "SAVE_DEVICE_NOT_ENOUGH_SPACE", SAVE_DEVICE_NOT_ENOUGH_SPACE);
	SetNumber(L, table, "SAVE_DEVICE_NOT_AVAILABLE", SAVE_DEVICE_NOT_AVAILABLE);
	SetNumber(L, table, "SAVE_DEVICE_UNFORMATTED", SAVE_DEVICE_UNFORMATTED);
	SetNumber(L, table, "SAVESTATE_NONE", SAVESTATE_NONE);
	SetNumber(L, table, "SAVESTATE_LOADPLAYER", SAVESTATE_LOADPLAYER);
	SetNumber(L, table, "SAVESTATE_SAVEPLAYER", SAVESTATE_SAVEPLAYER);
	SetNumber(L, table, "SAVESTATE_LOADERROR", SAVESTATE_LOADERROR);
	SetNumber(L, table, "SAVESTATE_LOADPLAYERERROR", SAVESTATE_LOADPLAYERERROR);
	SetNumber(L, table, "SAVESTATE_SAVESYSTEMERROR", SAVESTATE_SAVESYSTEMERROR);
	SetNumber(L, table, "SAVESTATE_SAVEERROR", SAVESTATE_SAVEERROR);
	SetNumber(L, table, "SAVESTATE_SAVEPLAYERERROR", SAVESTATE_SAVEPLAYERERROR);
	SetNumber(L, table, "SAVESTATE_SAVESYSTEMERROR", SAVESTATE_SAVESYSTEMERROR);
	SetNumber(L, table, "SAVESTATE_SAVEFINISHED", SAVESTATE_SAVEFINISHED);
	SetNumber(L, table, "SAVESTATE_LOADFINISHED", SAVESTATE_LOADFINISHED);
	SetNumber(L, table, "SAVESTATE_FORMAT", SAVESTATE_FORMAT);
	SetNumber(L, table, "SAVESTATE_FORMATERROR", SAVESTATE_FORMATERROR);
	SetNumber(L, table, "SAVESTATE_FORMATFINISHED", SAVESTATE_FORMATFINISHED);

	lua_newtable(L);
	table = lua_gettop(L);
	lua_pushstring(L, "EventType");
	lua_pushvalue(L, table);
	lua_settable(L, LUA_GLOBALSINDEX);
	SetNumber(L, table, "RACE", EVENTTYPE_RACE);
	SetNumber(L, table, "DERBY", EVENTTYPE_DERBY);
	SetNumber(L, table, "STUNT", EVENTTYPE_STUNT);

	lua_newtable(L);
	table = lua_gettop(L);
	lua_pushstring(L, "SubEventType");
	lua_pushvalue(L, table);
	lua_settable(L, LUA_GLOBALSINDEX);
	SetNumber(L, table, "NONE", SUBEVENTTYPE_NONE);
	SetNumber(L, table, "RACE_NORMAL", SUBEVENTTYPE_RACE_NORMAL);
	SetNumber(L, table, "RACE_CAREER", SUBEVENTTYPE_RACE_CAREER);
	SetNumber(L, table, "RACE_TIMETRIAL", SUBEVENTTYPE_RACE_TIMETRIAL);
	SetNumber(L, table, "RACE_SMASHYSMASH", SUBEVENTTYPE_RACE_SMASHYSMASH);
	SetNumber(L, table, "RACE_DOUBLESMASH", SUBEVENTTYPE_RACE_DOUBLESMASH);
	SetNumber(L, table, "RACE_TAG", SUBEVENTTYPE_RACE_TAG);
	SetNumber(L, table, "DERBY_LASTMANSTANDING", SUBEVENTTYPE_DERBY_LASTMANSTANDING);
	SetNumber(L, table, "STUNT_LONGJUMP", SUBEVENTTYPE_STUNT_LONGJUMP);
	SetNumber(L, table, "STUNT_HIGHJUMP", SUBEVENTTYPE_STUNT_HIGHJUMP);
	SetNumber(L, table, "STUNT_DARTS", SUBEVENTTYPE_STUNT_DARTS);
	SetNumber(L, table, "STUNT_CLOWN", SUBEVENTTYPE_STUNT_CLOWN);
	SetNumber(L, table, "STUNT_CURLING", SUBEVENTTYPE_STUNT_CURLING);
	SetNumber(L, table, "STUNT_BOWLING", SUBEVENTTYPE_STUNT_BOWLING);
	lua_pushstring(L, "PLAYERID");
	lua_pushnumber(L, 1);
	lua_settable(L, LUA_GLOBALSINDEX);
	m_saveState = 0;
	lua_settop(L, top);
}

// FUNCTION: FLATOUT 0x0043e8c0
// name: inferred - runs the menu scripts and the levels they choose until the program ends; a level above 0 is started without the menu
int Game::Run(int level, int playerCar)
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(L);
	LoadPlaylist();
	m_playerCar = playerCar;
	memset(m_unk11C, -1, sizeof(m_unk11C));
	for (int i = 0; i < 4; i++)
	{
		wchar_t name[16];
		swprintf(name, L"PLAYER %d", i + 1);
		SetStuntModePlayerName(i, name);
		m_splitScreenPlayers[i].m_car = 1;
		m_splitScreenPlayers[i].m_skin = 1;
		m_splitScreenPlayers[i].m_autoTransmission = 1;
	}
	while (!g_application->m_unk2C && g_unk6BFFD0 >= 0)
	{
		if (level > 0)
		{
			g_scriptHost->RunFile("data/Scripts/Levels.bed");
			CreateRaceScreens();
			m_unk10 = 1;
			g_unk6BFFD0 = StartLevel(level);
			ReleaseRaceScreens();
			break;
		}
		m_gui = new GUI;
		m_gui->Register();
		CreateRaceScreens();
		g_scriptHost->RunFile("data/Scripts/GameFlow.bed");
		g_scriptHost->m_lua->CollectGarbage();
		Network *network = g_networkScript;
		if (network && network->m_thread)
		{
			SetEvent(network->m_stopEvent);
			WaitForSingleObject(network->m_thread, INFINITE);
			CloseHandle(network->m_thread);
			CloseHandle(network->m_stopEvent);
			network->m_thread = NULL;
			network->m_stopEvent = NULL;
		}
		g_scriptHost->Call("main");
		FSOUND_SetSFXMasterVolume(0);
		g_sfxMuted = true;
		CloseMusic();
		g_unk6BFFD0 = LuaValue(L, LUA_GLOBALSINDEX)["MainResult"].ToInt();
		lua_settop(L, 0);
		ReleaseRaceScreens();
		if (m_gui)
		{
			delete m_gui;
			m_gui = NULL;
		}
		CreateRaceScreens();
		LuaState(L).CollectGarbage();
		LuaState(L).CollectGarbage();
		if (g_unk6BFFD0 == 2)
		{
			if (m_currentLevel)
			{
				g_unk6BFFD0 = StartLevel(m_currentLevel);
				m_currentLevel = 0;
			}
			else
				g_unk6BFFD0 = -2;
		}
		ReleaseRaceScreens();
		g_scriptHost->RunFile("data/Equipmnt/Equipment.bed");
		g_scriptHost->RunFile("data/Equipmnt/DefaultEquipment.bed");
	}
	return g_unk6BFFD0;
}

// FUNCTION: FLATOUT 0x0043ed70
// name: inferred - loads a level, runs the race on it and frees everything again, the result is 0 or less when it could not run
int Game::StartLevel(int level)
{
	LoadPlaylist();
	m_currentLevel = level;
	if (m_race)
	{
		delete m_race;
		m_race = NULL;
	}
	if (m_gameMode == GAMEMODE_SINGLEPLAYER || m_gameMode == GAMEMODE_SPLITSCREEN)
		m_race = new LocalRace;
	else
	{
		NetworkRace *race = new NetworkRace;
		race->m_isHost = m_gameMode == GAMEMODE_HOST;
		m_race = race;
	}
	if (g_unk6BFF4C)
	{
		if (g_musicState == MUSIC_PLAYING)
		{
			g_musicTimer.Reset();
			g_musicFadeTime = 4000.0f;
			g_musicState = MUSIC_FADING;
		}
		else if (g_musicState == 4)
			CloseMusic();
	}
	int result = LoadLevel();
	if (IsTakingTurns())
	{
		for (int i = 0; i < m_unk2C; i++)	// +0x2C, the players who take turns
			g_playerInventory->LoadEquipment(m_unkEC[i]);
	}
	else
	{
		for (int i = 0; i < m_race->GetNumLocalPlayers(); i++)
			g_playerInventory->LoadEquipment(m_race->GetLocalPlayer(i));
	}
	if (result == 0)
	{
		g_scoringManager->m_scoring->Unk28();
		result = m_raceLoop.Run(m_race);
		CloseMusic();
		g_scoringManager->m_scoring->Unk2C();
	}
	if (m_race)
	{
		delete m_race;
		m_race = NULL;
	}
	m_race = NULL;
	for (Player **p = m_unk290C.m_begin; p != m_unk290C.m_end; p++)
		delete *p;
	m_currentLevel = 0;
	return result;
}

// FUNCTION: FLATOUT 0x0043efc0
// name: inferred - gets everything ready for the level m_currentLevel and makes the drivers
// Missing: the functions 0x442da0..0x4434e0 check the program and give the number of players, a start number and two masks for the
// numbers of cars and drivers. What they return is not known, so the values here are those that the rest of the function needs.
int Game::LoadLevel()
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(L);
	g_playerInventory->m_unk6C = 0;
	int numLocalPlayers = 1;
	int numPlayers = g_numPlayers;
	int startNumber = 0;
	m_profile.m_lastRaceFinished = 0;
	m_profile.m_lastRacePosition = 0;
	m_profile.m_lastRaceWinning = 0;
	memset(m_profile.m_smashScores, 0, sizeof(SmashScore));
	if (m_gameMode == GAMEMODE_SPLITSCREEN)
	{
		numLocalPlayers = m_numSplitScreenPlayers;
		numPlayers = numLocalPlayers;
		m_localPlayer = NULL;
	}
	if (m_eventType == EVENTTYPE_DERBY)
		LoadStuntData();
	if (m_eventType == EVENTTYPE_STUNT)
	{
		LoadStuntData();
		if (m_gameMode != GAMEMODE_SPLITSCREEN)
			SetStuntModePlayerName(0, m_profile.m_data.m_name);
		m_unk2C = numLocalPlayers;	// +0x2C
		numPlayers = 1;
		numLocalPlayers = 1;
		switch (m_subEventType)
		{
		case SUBEVENTTYPE_STUNT_LONGJUMP:
			startNumber = 1;
			break;
		case SUBEVENTTYPE_STUNT_HIGHJUMP:
			startNumber = 2;
			break;
		case SUBEVENTTYPE_STUNT_DARTS:
			startNumber = 3;
			break;
		case SUBEVENTTYPE_STUNT_CLOWN:
			startNumber = 4;
			break;
		case SUBEVENTTYPE_STUNT_CURLING:
			startNumber = 5;
			break;
		case SUBEVENTTYPE_STUNT_BOWLING:
			startNumber = 6;
			break;
		}
	}
	if (m_subEventType == SUBEVENTTYPE_RACE_TIMETRIAL)
		numPlayers = 1;
	if (m_subEventType == SUBEVENTTYPE_RACE_SMASHYSMASH)
		numPlayers = 1;
	if ((m_gameMode == GAMEMODE_HOST || m_gameMode == GAMEMODE_JOIN) && m_subEventType == SUBEVENTTYPE_RACE_NORMAL)
	{
		m_unk24 = g_session->GetInfo().m_lapsOrTimeLimit;
		numPlayers = g_session->m_players.GetCount();
	}
	else
	{
		if ((m_gameMode == GAMEMODE_HOST || m_gameMode == GAMEMODE_JOIN) && m_subEventType == SUBEVENTTYPE_DERBY_LASTMANSTANDING)
			numPlayers = g_session->m_players.GetCount();
		m_unk24 = GetNumLaps();
	}
	m_unk130 = m_currentLevel;
	m_unk140 = "";
	g_scoringManager->Start(numPlayers, m_unk24, m_eventType == EVENTTYPE_STUNT);
	g_raceScreens->SetCount(numLocalPlayers);
	m_race->SetNumViewports(numLocalPlayers);

	memset(m_winnings, 0, sizeof(m_winnings));
	LuaValue winnings = LuaValue(L, LUA_GLOBALSINDEX)["Levels"][m_currentLevel]["Winnings"];
	if (winnings.IsTable())
	{
		for (int i = 0; i < 8; i++)
		{
			LuaValue value = winnings[i + 1];
			if (value.IsNumeric())
				m_winnings[i] = value.ToInt();
		}
	}
	m_unk290C.Clear();

	int i;
	int cars[16];
	for (i = 0; i < g_numCars; i++)
		cars[i] = i;
	for (i = 0; i < g_numCars; i++)
	{
		int car = cars[i];
		int other = GetRandom() % g_numCars;
		if (other != i)
		{
			cars[i] = cars[other];
			cars[other] = car;
		}
	}
	int startNumbers[8];
	for (i = 0; i < numPlayers; i++)
		startNumbers[i] = i + 1;
	for (i = 1; i < numPlayers; i++)
	{
		int number = startNumbers[i];
		int other = GetRandom() % i;
		if (other != i)
		{
			startNumbers[i] = startNumbers[other];
			startNumbers[other] = number;
		}
	}

	if (m_gameMode == GAMEMODE_SINGLEPLAYER)
	{
		for (i = 0; i < numLocalPlayers; i++)
		{
			Player *player = new Player(i + 1);
			player->m_name = m_profile.m_data.m_name;
			if (m_careerMode)
			{
				player->m_unk2C4 = m_profile.m_data.m_carType;
				player->m_unk2C8 = m_profile.m_data.m_carSkin;
				player->m_unk2B4 = m_profile.m_data.m_autoTransmission;
			}
			else
			{
				player->m_unk2C4 = m_playerCar;
				player->m_unk2C8 = m_playerCarSkin;
				player->m_unk2B4 = m_autoTransmission;
			}
			player->m_unk2BC = m_profile.m_data.m_easyDifficulty != 1;
			player->m_unk2D0 = m_profile.m_data.m_characterType;
			player->m_unk2D4 = 1;
			if (m_eventType == EVENTTYPE_STUNT)
				player->m_unk32C = startNumber;
			else
				player->m_unk32C = startNumbers[i];
			player->m_unk2B0 = g_controllerManager->m_controllers[g_settings.m_controller->m_index];
			m_localPlayer = player;
			m_unk290C.Add(player);
			m_race->AddPlayer(player);
			m_race->m_viewports[i].m_player = player;
		}
		for (i = numLocalPlayers; i < numPlayers; i++)
		{
			int playerClass = m_playerClass;
			if (playerClass > 2)
				playerClass = 0;
			AIDriver *driver = new AIDriver(i + 1, i, playerClass);
			driver->m_name = g_driverNames[i - 1];
			driver->m_unk2B4 = 1;
			g_playerInventory->LoadPlayerEquipment(driver);
			m_unk290C.Add(driver);
			driver->m_unk32C = startNumbers[i];
			m_race->AddPlayer(driver);
		}
	}
	else if (m_gameMode == GAMEMODE_SPLITSCREEN)
	{
		int count = m_eventType == EVENTTYPE_STUNT ? m_unk2C : numLocalPlayers;	// +0x2C
		for (i = 0; i < count; i++)
		{
			LuaStackGuard playerGuard(L);
			Player *player = new Player(i + 1);
			player->m_name = m_stuntModePlayerNames[i];
			player->m_unk2C4 = m_splitScreenPlayers[i].m_car;
			player->m_unk2C8 = m_splitScreenPlayers[i].m_skin;
			player->m_unk2BC = m_profile.m_data.m_easyDifficulty != 1;
			player->m_unk2B4 = m_splitScreenPlayers[i].m_autoTransmission;
			if (m_eventType == EVENTTYPE_STUNT)
				player->m_unk32C = startNumber;
			else
				player->m_unk32C = i + 1;
			if (m_eventType == EVENTTYPE_STUNT)
				player->m_unk2B0 = g_controllerManager->m_controllers[g_settings.m_controller->m_index];
			else
				player->m_unk2B0 = g_controllerManager->m_controllers[g_settings.m_controller->m_index];
			m_localPlayer = player;
			m_unk290C.Add(player);
			m_race->AddPlayer(player);
			if (m_eventType == EVENTTYPE_STUNT)
			{
				m_unkEC[i] = player;
				m_race->m_viewports[0].m_player = player;
			}
			else
				m_race->m_viewports[i].m_player = player;
		}
	}
	else
	{
		Session *session = g_session;
		switch (session->GetInfo().m_carUpgrades)
		{
		case 0:
			g_playerInventory->m_unk6C = 0;
			break;
		case 1:
			g_playerInventory->m_unk6C = 1;
			break;
		case 2:
			g_playerInventory->m_unk6C = 2;
			break;
		}
		for (i = 0; i < (int)session->m_players.GetCount(); i++)
		{
			SessionPlayer *sessionPlayer = session->m_players[i];
			Player *player;
			if (sessionPlayer->m_local && !m_localPlayerIsAI)
			{
				player = new Player(i + 1);
				player->m_unk2C4 = sessionPlayer->m_carNum;
				player->m_unk2C8 = sessionPlayer->m_carSkin;
				player->m_unk2D0 = sessionPlayer->m_unk38;
				player->m_unk2D4 = 1;
				player->m_unk2BC = session->GetInfo().m_simulationLevel == 1;
				player->m_unk2CC = session->GetInfo().m_damageLevel == 1;
				player->m_unk2CD = session->GetInfo().m_ragdollRelease == 1;
				player->m_unk2B4 = sessionPlayer->m_autoTransmission;
				player->m_unk2B0 = g_controllerManager->m_controllers[g_settings.m_controller->m_index];
				m_localPlayer = player;
			}
			else if (sessionPlayer->m_local && m_localPlayerIsAI)
			{
				player = new AIDriver(i + 1, sessionPlayer->m_carNum + 1, 0);
				player->m_unk328 = 1;
				player->m_unk2B4 = 1;
				player->m_unk2C4 = sessionPlayer->m_carNum;
				player->m_unk2C8 = sessionPlayer->m_carSkin;
				player->m_unk2D0 = sessionPlayer->m_unk38;
				player->m_unk2D4 = 1;
				player->m_unk2BC = session->GetInfo().m_simulationLevel == 1;
				player->m_unk2CC = session->GetInfo().m_damageLevel == 1;
				player->m_unk2CD = session->GetInfo().m_ragdollRelease == 1;
				g_playerInventory->LoadEquipment(player);
				m_localPlayer = player;
			}
			else
			{
				player = new NetworkPlayer(i + 1);
				player->m_unk2B4 = 1;
				player->m_unk2C4 = sessionPlayer->m_carNum;
				player->m_unk2C8 = sessionPlayer->m_carSkin;
				player->m_unk2D0 = sessionPlayer->m_unk38;
				player->m_unk2D4 = 1;
				player->m_unk2BC = session->GetInfo().m_simulationLevel == 1;
				player->m_unk2CC = session->GetInfo().m_damageLevel == 1;
				player->m_unk2CD = session->GetInfo().m_ragdollRelease == 1;
				g_playerInventory->LoadEquipment(player);
				m_unk290C.Add(player);
			}
			player->m_name = WideString(sessionPlayer->m_name.begin(), sessionPlayer->m_name.end()).c_str();
			player->m_unk4BC = sessionPlayer->m_connection;
			player->m_unk32C = i + 1;
			player->m_sessionPlayer = sessionPlayer;
			m_race->AddPlayer(player);
		}
	}
	m_race->m_unk1E23C = m_unk130;
	m_race->m_unk1E240 = 1;
	m_race->m_unk1E244 = 1;
	return 0;
}

// FUNCTION: FLATOUT 0x004404a0
// name: inferred - "Laps" of the current level, without it the value of a setting
int Game::GetNumLaps() const
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	int top = lua_gettop(L);
	int laps;
	if (m_currentLevel)
	{
		LuaValue level = (*g_scriptHost->m_lua)["Levels"][m_currentLevel];
		if (!level["Laps"].IsNil())
			laps = level.GetInt("Laps");
		else
			laps = g_settings.m_unk28;
	}
	else
		laps = g_settings.m_unk28;
	lua_settop(L, top);
	return laps;
}

// FUNCTION: FLATOUT 0x00440560
// name: inferred - "AIHandicapLevel" of the current level, without it 1, 3 or 5 for the values 1, 2 and 3 of m_unk690
int Game::GetAIHandicapLevel() const
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	int top = lua_gettop(L);
	LuaValue level = (*g_scriptHost->m_lua)["Levels"][m_currentLevel];
	if (!level["AIHandicapLevel"].IsNil())
	{
		int handicap = level.GetInt("AIHandicapLevel");
		lua_settop(L, top);
		return handicap;
	}
	int handicap = 1;
	switch (m_profile.m_data.m_currentClass)
	{
	case 1:
		handicap = 1;
		break;
	case 2:
		handicap = 3;
		break;
	case 3:
		handicap = 5;
		break;
	}
	lua_settop(L, top);
	return handicap;
}

// FUNCTION: FLATOUT 0x00440650
// name: inferred - "AIUpgradeLevel" of the current level, 1 without it
int Game::GetAIUpgradeLevel() const
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	int top = lua_gettop(L);
	LuaValue level = (*g_scriptHost->m_lua)["Levels"][m_currentLevel];
	if (!level["AIUpgradeLevel"].IsNil())
	{
		int upgrade = level.GetInt("AIUpgradeLevel");
		lua_settop(L, top);
		return upgrade;
	}
	lua_settop(L, top);
	return 1;
}

// FUNCTION: FLATOUT 0x00440720
// name: inferred - reads "GfxSetPath" of the level
const char *Game::GetLevelGfxSetPath(int level) const
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	int top = lua_gettop(L);
	LuaValue table = (*g_scriptHost->m_lua)["Levels"][level];
	if (!table["GfxSetPath"].IsNil())
	{
		const char *path = table.GetString("GfxSetPath");
		lua_settop(L, top);
		return path;
	}
	lua_settop(L, top);
	return NULL;
}

// FUNCTION: FLATOUT 0x004407e0
// name: inferred - reads "TrackPath" of the level
const char *Game::GetLevelTrackPath(int level) const
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	int top = lua_gettop(L);
	LuaValue table = (*g_scriptHost->m_lua)["Levels"][level];
	if (!table["TrackPath"].IsNil())
	{
		const char *path = table.GetString("TrackPath");
		lua_settop(L, top);
		return path;
	}
	lua_settop(L, top);
	return NULL;
}

// FUNCTION: FLATOUT 0x004408a0
// name: inferred - reads "StagePath" of the level
const char *Game::GetLevelStagePath(int level) const
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	int top = lua_gettop(L);
	LuaValue table = (*g_scriptHost->m_lua)["Levels"][level];
	if (!table["StagePath"].IsNil())
	{
		const char *path = table.GetString("StagePath");
		lua_settop(L, top);
		return path;
	}
	lua_settop(L, top);
	return NULL;
}

// FUNCTION: FLATOUT 0x00440960
// name: inferred - called by the script function LevelUnlocked; reads "Locked" of the level
int Game::IsLevelUnlocked(int level) const
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	int top = lua_gettop(L);
	int unlocked = g_scriptHost->m_lua->GetGlobal("Levels")[level].GetInt("Locked") == 0;
	lua_settop(L, top);
	return unlocked;
}

// FUNCTION: FLATOUT 0x004409f0
// name: inferred - called by the script function LevelName; reads "Name" of the level
const char *Game::GetLevelName(int level) const
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	int top = lua_gettop(L);
	const char *name = (*g_scriptHost->m_lua)["Levels"][level].GetString("Name");
	lua_settop(L, top);
	return name;
}

// FUNCTION: FLATOUT 0x00440aa0
// name: inferred - targets of the high jump and of the curling, "Score" and "Winnings" of the level for the first seven places
void Game::LoadStuntData()
{
	if (m_eventType == EVENTTYPE_STUNT)
	{
		LuaState lua("unnamed");
		lua.RunFile("data/tracks/stunt/stunt1/a/data/dummies.bed", 0);
		lua.GetInt("Count");
		int numPositions = 0;
		LuaValue dummies = lua["Dummies"];
		lua_State *state = lua.m_state;
		switch (m_subEventType)
		{
		case 9:
			lua_pushnil(state);
			while (lua_next(state, dummies.m_index))
			{
				int key = lua_gettop(state) - 1;
				LuaValue value(state);
				if (!strncmp(lua_tostring(state, key), "Dummy_HiJump_", 13))
					m_eventInfo.m_positions[numPositions++] = value.ToVector3();
				lua_settop(state, -2);
			}
			break;
		case 12:
			m_eventInfo.m_positions[0] = dummies["curling_center"].GetVector3("Position");
			numPositions = 1;
			break;
		}
		m_eventInfo.m_unk0 = numPositions;
	}
	if (m_eventType == EVENTTYPE_STUNT || m_eventType == 1)
	{
		LuaStackGuard guard(g_scriptHost->m_lua->m_state);
		LuaValue level = (*g_scriptHost->m_lua)["Levels"][m_currentLevel];
		LuaValue scores = level["Score"];
		LuaValue winnings = level["Winnings"];
		for (int i = 0; i < 7; i++)
		{
			LuaStackGuard entryGuard(g_scriptHost->m_lua->m_state);
			m_eventInfo.m_unk464[i] = 0;
			m_eventInfo.m_unk480[i] = 0;
			if (scores.IsTable())
			{
				LuaValue score = scores[i + 1];
				if (!score.IsNil())
					m_eventInfo.m_unk464[i] = score.ToInt();
			}
			if (winnings.IsTable())
			{
				LuaValue money = winnings[i + 1];
				if (!money.IsNil())
					m_eventInfo.m_unk480[i] = money.ToInt();
			}
		}
	}
}

// FUNCTION: FLATOUT 0x00440f20
// name: inferred - "SetStuntModePlayerNameFromKeyboard" 0x441b80 calls it
void Game::SetStuntModePlayerName(int player, const wchar_t *name)
{
	int i;
	for (i = 0; name[i] && i < 14; i++)
		m_stuntModePlayerNames[player][i] = name[i];
	m_stuntModePlayerNames[player][i] = 0;
}

// FUNCTION: FLATOUT 0x004412b0
// name: script - registered in 0x43d770
static int SetGameMode(lua_State *L)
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
static int GetGameMode(lua_State *L)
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
static int SetEventType(lua_State *L)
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
static int GetEventType(lua_State *L)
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
static int GetSubEventType(lua_State *L)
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
static int SetSubEventType(lua_State *L)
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
static int IsCareerMode(lua_State *L)
{
	lua_pushboolean(L, g_game->m_careerMode != 0);
	return 1;
}

// FUNCTION: FLATOUT 0x00441a30
// name: script - registered in 0x43d770
static int SetCareerMode(lua_State *L)
{
	g_game->m_careerMode = lua_type(L, 1) != LUA_TNIL;
	return 0;
}

// FUNCTION: FLATOUT 0x00441a60
// name: script - registered in 0x43d770
static int IsArenaMode(lua_State *L)
{
	lua_pushboolean(L, g_game->m_arenaMode != 0);
	return 1;
}

// FUNCTION: FLATOUT 0x00441a90
// name: script - registered in 0x43d770
static int SetArenaMode(lua_State *L)
{
	g_game->m_arenaMode = lua_type(L, 1) != LUA_TNIL;
	return 0;
}

// FUNCTION: FLATOUT 0x00441ac0
// name: script - registered in 0x43d770
static int GetCurrentLevel(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_game->m_currentLevel);
	return 1;
}

// FUNCTION: FLATOUT 0x00441ae0
// name: script - registered in 0x43d770
static int SetCurrentLevel(lua_State *L)
{
	g_game->SelectLevel(LuaValue(L, 1).ToInt());
	return 0;
}

// FUNCTION: FLATOUT 0x00441b10
// name: script - registered in 0x43d770
static int GetPlayerName(lua_State *L)
{
	const wchar_t *name = g_game->m_localPlayer->m_name.c_str();
	lua_pushlstring(L, (const char *)name, (wcslen(name) + 1) * sizeof(wchar_t));
	return 1;
}

// FUNCTION: FLATOUT 0x00441b60
// name: string - registered in 0x43d770
static int SetPlayerName(lua_State *L)
{
	int top = lua_gettop(L);
	lua_settop(L, top);
	return 0;
}

// FUNCTION: FLATOUT 0x00441b80
// name: script - registered in 0x43d770
static int SetStuntModePlayerNameFromKeyboard(lua_State *L)
{
	int player = (int)luaL_checknumber(L, 1);
	g_game->SetStuntModePlayerName(player - 1, g_windowManager->m_textInput.c_str());
	return 0;
}

// FUNCTION: FLATOUT 0x00441be0
// name: script - registered in 0x43d770
static int SetStuntModePlayerNameToKeyboard(lua_State *L)
{
	int player = (int)luaL_checknumber(L, 1);
	g_windowManager->m_textInput = g_game->m_stuntModePlayerNames[player - 1];
	return 0;
}

// FUNCTION: FLATOUT 0x00441c30
// name: script - registered in 0x43d770
static int LocalPlayerIsAI(lua_State *L)
{
	lua_pushboolean(L, g_game->m_localPlayerIsAI);
	return 1;
}

// FUNCTION: FLATOUT 0x00441c50
// name: script - registered in 0x43d770
static int SetLocalPlayerIsAI(lua_State *L)
{
	int top = lua_gettop(L);
	g_game->m_localPlayerIsAI = LuaValue(L, 2).ToBool() != 0;
	lua_settop(L, top);
	return 0;
}

// FUNCTION: FLATOUT 0x00441ca0
// name: script - registered in 0x43d770
static int RaceLevel(lua_State *L)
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
static int LevelCompleted(lua_State *L)
{
	LuaValue(L, 1).ToInt();
	lua_pushnumber(L, 1);
	return 1;
}

// FUNCTION: FLATOUT 0x00441d50
// name: script - registered in 0x43d770
static int LevelUnlocked(lua_State *L)
{
	bool unlocked = GetGame()->IsLevelUnlocked(LuaValue(L, 1).ToInt()) != 0;
	lua_pushboolean(L, unlocked);
	return 1;
}

// FUNCTION: FLATOUT 0x00441da0
// name: script - registered in 0x43d770
static int LevelName(lua_State *L)
{
	lua_pushstring(L, GetGame()->GetLevelName(LuaValue(L, 1).ToInt()));
	return 1;
}

// FUNCTION: FLATOUT 0x00441de0
// name: script - registered in 0x43d770
static int LevelSelected(lua_State *L)
{
	lua_pushboolean(L, g_game->IsLevelSelected());
	return 1;
}

// FUNCTION: FLATOUT 0x00441e10
// name: script - registered in 0x43d770
static int SetPlayerClass(lua_State *L)
{
	Game *game = g_game;
	game->m_playerClass = LuaValue(L, 1).ToInt();
	return 0;
}

// FUNCTION: FLATOUT 0x00441e40
// name: string - registered in 0x43d770
static int GetPlayerCar(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_game->m_playerCar);
	return 1;
}

// FUNCTION: FLATOUT 0x00441e70
// name: script - registered in 0x43d770
static int SetAutoTransmission(lua_State *L)
{
	int on = (int)luaL_checknumber(L, 1);
	g_game->m_autoTransmission = on ? 1 : 0;
	return 0;
}

// FUNCTION: FLATOUT 0x00441ea0
// name: string - registered in 0x43d770
static int GetAutoTransmission(lua_State *L)
{
	lua_pushboolean(L, g_game->m_autoTransmission);
	return 1;
}

// FUNCTION: FLATOUT 0x00441ec0
// name: script - registered in 0x43d770
static int SetPlayerCar(lua_State *L)
{
	int car = LuaValue(L, 1).ToInt();
	g_game->m_playerCar = car;
	return 0;
}

// FUNCTION: FLATOUT 0x00441ef0
// name: script - registered in 0x43d770
static int GetPlayerCarSkin(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_game->m_playerCarSkin);
	return 1;
}

// FUNCTION: FLATOUT 0x00441f20
// name: script - registered in 0x43d770
static int SetPlayerCarSkin(lua_State *L)
{
	int skin = (int)luaL_checknumber(L, 1);
	g_game->m_playerCarSkin = skin;
	return 0;
}

// FUNCTION: FLATOUT 0x00441f50
// name: script - registered in 0x43d770
static int GetNumCars(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_settings.m_numCars);
	return 1;
}

// FUNCTION: FLATOUT 0x00441f70
// name: string - registered in 0x43d770
static int TimeToString(lua_State *L)
{
	char text[128];
	unsigned int time = LuaValue(L, 1).ToInt() / 10;
	sprintf(text, "%02d:%02d.%02d", time / 6000, time / 100 % 60, time % 100);
	lua_pushstring(L, text);
	return 1;
}

// FUNCTION: FLATOUT 0x00442000
// name: script - registered in 0x43d770
static int GetDateTime(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)time(NULL));
	return 1;
}

// FUNCTION: FLATOUT 0x00442030
// name: script - registered in 0x43d770
static int DateTimeToString(lua_State *L)
{
	char text[256];
	time_t date = LuaValue(L, 1).ToInt();
	strftime(text, sizeof(text), "%x %X", localtime(&date));
	lua_pushstring(L, text);
	return 1;
}

// FUNCTION: FLATOUT 0x004420a0
// name: script - registered in 0x43d770
static int GetPhrase(lua_State *L)
{
	lua_pushstring(L, (const char *)GetPhrase(LuaValue(L, 1).ToInt()));
	return 1;
}

// FUNCTION: FLATOUT 0x00442100
// name: script - registered in 0x43d770
static int QuitGame(lua_State *L)
{
	g_game->m_quit = 1;
	return 0;
}

// FUNCTION: FLATOUT 0x00442110
// name: script - registered in 0x43d770
static int ScriptsLoaded(lua_State *L)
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
static int SetNumSplitScreenPlayers(lua_State *L)
{
	int count = (int)lua_tonumber(L, 1);
	g_game->m_numSplitScreenPlayers = count;
	return 0;
}

// FUNCTION: FLATOUT 0x00442190
// name: script - registered in 0x43d770
static int GetNumSplitScreenPlayers(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_game->m_numSplitScreenPlayers);
	return 1;
}

// FUNCTION: FLATOUT 0x004421c0
// name: script - registered in 0x43d770
static int SetSplitScreenPlayerCar(lua_State *L)
{
	int player = (int)luaL_checknumber(L, 1);
	int car = (int)luaL_checknumber(L, 2);
	g_game->m_splitScreenPlayers[player].m_car = car;
	return 0;
}

// FUNCTION: FLATOUT 0x00442210
// name: script - registered in 0x43d770
static int SetSplitScreenPlayerController(lua_State *L)
{
	int player = (int)luaL_checknumber(L, 1);
	int controller = (int)luaL_checknumber(L, 2);
	g_game->m_splitScreenPlayers[player].m_controller = controller;
	return 0;
}

// FUNCTION: FLATOUT 0x00442260
// name: script - registered in 0x43d770
static int SetSplitScreenPlayerSkin(lua_State *L)
{
	int player = (int)luaL_checknumber(L, 1);
	int skin = (int)luaL_checknumber(L, 2);
	g_game->m_splitScreenPlayers[player].m_skin = skin;
	return 0;
}

// FUNCTION: FLATOUT 0x004422b0
// name: script - registered in 0x43d770
static int SetSplitScreenPlayerAutoTransmission(lua_State *L)
{
	int player = (int)luaL_checknumber(L, 1);
	int on = lua_toboolean(L, 2);
	g_game->m_splitScreenPlayers[player].m_autoTransmission = on ? 1 : 0;
	return 0;
}

// FUNCTION: FLATOUT 0x00442300
// name: script - registered in 0x43d770
static int GetLevelHighscore(lua_State *L)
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
static int GetPlayerLevelHighscore(lua_State *L)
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
	int index = (int)luaL_checknumber(L, 1);
	unsigned int color = g_palette[index];
	lua_newtable(L);
	int table = lua_gettop(L);
	lua_pushnumber(L, (lua_Number)((color >> 16) & 0xFF));
	lua_rawseti(L, table, 1);
	lua_pushnumber(L, (lua_Number)((color >> 8) & 0xFF));
	lua_rawseti(L, table, 2);
	lua_pushnumber(L, (lua_Number)(color & 0xFF));
	lua_rawseti(L, table, 3);
	lua_pushnumber(L, (lua_Number)(color >> 24));
	lua_rawseti(L, table, 4);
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
