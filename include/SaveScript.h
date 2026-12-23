// Script functions and constants of the table "Save".
// File name: inferred (0x43d770 registers them together).
#ifndef SAVESCRIPT_H
#define SAVESCRIPT_H

#include "LuaScript.h"

// name: script - constants registered in 0x43d770; the names of the enum types are inferred from the functions GetSaveFlowState, GetSaveFlowResult ...
enum SaveFlowState
{
	SAVEFLOW_NONE = 0,
	SAVEFLOW_GETSAVEINFO = 1,
	SAVEFLOW_SAVEPLAYERPROFILE = 2,
	SAVEFLOW_LOADPLAYERPROFILE = 3
};

enum SaveFlowResult
{
	SAVEFLOW_OK = 0,
	SAVEFLOW_ERROR = 1,
	SAVEFLOW_USER_BACK = 2
};

enum SaveFlowDeviceStatus
{
	SAVEFLOW_DEVICESTATUS_OK = 0,
	SAVEFLOW_DEVICESTATUS_UNFORMATTED = 1,
	SAVEFLOW_DEVICESTATUS_NOTAVAILABLE = 2,
	SAVEFLOW_DEVICESTATUS_NOTENOUGHSPACE = 3,
	SAVEFLOW_DEVICESTATUS_CHANGED = 4
};

enum SaveError
{
	SAVE_ERROR_NONE = 0,
	SAVE_ERROR_SAVE_NOT_FOUND = 1,
	SAVE_ERROR_NOT_ENOUGH_SPACE = 2,
	SAVE_ERROR_TOO_MANY_SAVES = 3,
	SAVE_ERROR_DEVICE_UNPLUGGED = 4
};

enum SaveDeviceState
{
	SAVE_DEVICE_OK = 0,
	SAVE_DEVICE_CHANGED = 1,
	SAVE_DEVICE_NOT_ENOUGH_SPACE = 2,
	SAVE_DEVICE_NOT_AVAILABLE = 3,
	SAVE_DEVICE_UNFORMATTED = 4
};

enum SaveState
{
	SAVESTATE_NONE = 0,
	SAVESTATE_LOADPLAYER = 1,
	SAVESTATE_LOADPLAYERERROR = 3,
	SAVESTATE_SAVEPLAYER = 4,
	SAVESTATE_SAVEPLAYERERROR = 6,
	SAVESTATE_FORMAT = 7,
	SAVESTATE_FORMATFINISHED = 8,
	SAVESTATE_FORMATERROR = 9,
	SAVESTATE_SAVESYSTEMERROR = 12,
	SAVESTATE_LOADFINISHED = 16,
	SAVESTATE_SAVEFINISHED = 17,
	SAVESTATE_LOADERROR = 18,
	SAVESTATE_SAVEERROR = 19
};

// name: script - registered in 0x43d770
int GetSaveFlowResult(lua_State *L);	// 0x00445800
int GetSaveFlowState(lua_State *L);	// 0x00445830
int GetSaveFlowDeviceStatus(lua_State *L);	// 0x00445860
int UpdateSaveFlow(lua_State *L);	// 0x00446080
int UpdateSaveGameInfo(lua_State *L);	// 0x004460a0
int LoadPlayerProfile(lua_State *L);	// 0x00445d40
int SavePlayerProfile(lua_State *L);	// 0x00445da0
int LoadOptions(lua_State *L);	// 0x00445e10
int SaveOptions(lua_State *L);	// 0x00445e40
int GetSaveGameInfoValid(lua_State *L);	// 0x00445890
int CheckSaveDevice(lua_State *L);	// 0x004457a0
int CheckDeviceState(lua_State *L);	// 0x00445f00
int RefreshSaves(lua_State *L);	// 0x00445f40
int GetLastError(lua_State *L);	// 0x00445f70
int GetNumExistingSaves(lua_State *L);	// 0x00445f90
int FormatMemoryCard(lua_State *L);	// 0x00446060
int DeleteSave(lua_State *L);	// 0x00445e70
int LoadPlayerData(lua_State *L);	// 0x004460e0
int SavePlayerData(lua_State *L);	// 0x00446140
int LoadSystemData(lua_State *L);	// 0x00446190
int SaveSystemData(lua_State *L);	// 0x004461f0
int GetNumSlots(lua_State *L);	// 0x00445fd0
int GetNumUsableSlots(lua_State *L);	// 0x00446000
int GetNumFreeSlots(lua_State *L);	// 0x00446030
int GetSaveGameInfo(lua_State *L);	// 0x004458c0
int GetSaveDeviceInfo(lua_State *L);	// 0x00445c40
int GetLastSaveSlotUsed(lua_State *L);	// 0x00446250
int GetSaveStatus(lua_State *L);	// 0x00446280
int ResetSaveState(lua_State *L);	// 0x004462a0
int LaunchDashboard(lua_State *L);	// 0x00618e80

#endif
