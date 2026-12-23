// Script functions of the table "GameFlow", registered in 0x43d770.
// File name: inferred.
#ifndef GAMESCRIPT_H
#define GAMESCRIPT_H

struct lua_State;

// name: script - registered in 0x43d770
int GetPaletteColor(lua_State *L);
int GetPartUpgradeString(lua_State *L);
int SetCarController(lua_State *L);	// 0x00618e80
int SetStuntModePlayerNameToKeyboard(lua_State *L);
int SetStuntModePlayerNameFromKeyboard(lua_State *L);
int GetLevelHighscore(lua_State *L);
int GetPlayerLevelHighscore(lua_State *L);
int GetGameMode(lua_State *L);
int SetSubEventType(lua_State *L);
int SetEventType(lua_State *L);
int SetGameMode(lua_State *L);
int GetEventType(lua_State *L);
int GetSubEventType(lua_State *L);
int IsCareerMode(lua_State *L);
int SetCareerMode(lua_State *L);
int IsArenaMode(lua_State *L);
int SetArenaMode(lua_State *L);
int GetCurrentLevel(lua_State *L);
int SetCurrentLevel(lua_State *L);
int GetPlayerName(lua_State *L);
int SetPlayerName(lua_State *L);
int LocalPlayerIsAI(lua_State *L);
int SetLocalPlayerIsAI(lua_State *L);
int RaceLevel(lua_State *L);
int LevelCompleted(lua_State *L);
int LevelUnlocked(lua_State *L);
int LevelName(lua_State *L);
int LevelSelected(lua_State *L);
int SetPlayerClass(lua_State *L);
int GetPlayerCar(lua_State *L);
int SetAutoTransmission(lua_State *L);
int GetAutoTransmission(lua_State *L);
int SetPlayerCar(lua_State *L);
int GetPlayerCarSkin(lua_State *L);
int SetPlayerCarSkin(lua_State *L);
int GetNumCars(lua_State *L);
int TimeToString(lua_State *L);
int GetDateTime(lua_State *L);
int DateTimeToString(lua_State *L);
int GetPhrase(lua_State *L);
int QuitGame(lua_State *L);
int ScriptsLoaded(lua_State *L);
int SetNumSplitScreenPlayers(lua_State *L);
int GetNumSplitScreenPlayers(lua_State *L);
int SetSplitScreenPlayerCar(lua_State *L);
int SetSplitScreenPlayerController(lua_State *L);
int SetSplitScreenPlayerSkin(lua_State *L);
int SetSplitScreenPlayerAutoTransmission(lua_State *L);

#endif
