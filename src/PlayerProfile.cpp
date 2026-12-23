// The player of the career: money, car, progress.
// File name: string ("PlayerProfile" is the name of the script class, 0x44d880).
#include <string.h>
#include <wchar.h>
#include "Game.h"
#include "LuaObject.h"
#include "LuaScript.h"
#include "PlayerProfile.h"
#include "ScriptHost.h"
#include "Window.h"

const char *PlayerProfile::s_className;

ProfileUnlockFunction g_unk6C0064;

// FUNCTION: FLATOUT 0x0044d760
// name: inferred - sets one of the three members that StartCareer looks at
static void SetProfileUnlock(int number)
{
	if (number == 0)
		g_game->m_profile.m_unlockAllClasses = 1;
	else if (number == 1)
		g_game->m_profile.m_unk180 = 1;
	else if (number == 2)
		g_game->m_profile.m_unk184 = 1;
}

// FUNCTION: FLATOUT 0x0044d7a0
// name: inferred - constructor of the member of the game object
PlayerProfile::PlayerProfile()
{
	g_unk6C0064 = SetProfileUnlock;
	m_unlockAllClasses = 0;
	m_unk180 = 0;
	m_unk184 = 0;
	Reset();
	RegisterScript();
	m_data.m_unkF8 = 0;
}

// FUNCTION: FLATOUT 0x0044d7f0
// name: inferred - destructor, takes the class and the global object away from the scripts
PlayerProfile::~PlayerProfile()
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	if (s_className)
	{
		UnregisterLuaClass(L, s_className);
		lua_pushstring(L, s_className);
		lua_pushnil(L);
		lua_rawset(L, LUA_GLOBALSINDEX);
		s_className = NULL;
	}
	g_unk6C0064 = NULL;
}

// FUNCTION: FLATOUT 0x0044d880
// name: inferred - makes the global "PlayerProfile" for the scripts
void PlayerProfile::RegisterScript()
{
	RegisterObject(g_scriptHost->m_lua->m_state, "PlayerProfile", this);
	AddClassFunctions(g_scriptHost->m_lua->m_state, s_className, g_playerProfileFunctions);
}

// FUNCTION: FLATOUT 0x0044d8f0
// name: string - the script functions "Reset" and "Defaults" call it
void PlayerProfile::Reset()
{
	memset(&m_data, 0, sizeof(m_data));
	memset(m_data.m_levelPosition, 0xFF, sizeof(m_data.m_levelPosition));
	wcscpy(m_data.m_name, L"PLAYER");
	m_data.m_easyDifficulty = 1;
	m_data.m_carType = -1;
	m_data.m_carSkin = 1;
	m_data.m_autoTransmission = 1;
	m_data.m_currentClass = 1;
	m_data.m_carPrice = 0;
	m_data.m_autosaveSlot = -1;
	m_data.m_finishedClass = 0;
	m_lastRaceWinning = 0;
	m_lastRacePosition = 0;
	m_lastRaceFinished = 0;
	m_lastStuntScore = L"";
	m_possibleToFinishClass = 0;
	m_classCompletionPrize = 0;
}

// FUNCTION: FLATOUT 0x0044d9a0
// name: string - the script function "SetLevelCompleted" contains it
void PlayerProfile::SetLevelCompleted(int level)
{
	if (level > 0)
		m_data.m_levelCompleted[level >> 3] |= 1 << (level & 7);
}

// FUNCTION: FLATOUT 0x0044d9c0
// name: string - the script function "GetLevelPosition" contains it
int PlayerProfile::GetLevelPosition(int level) const
{
	int position = 0xFF;
	if (level > 0)
		position = m_data.m_levelPosition[level];
	return position;
}

// FUNCTION: FLATOUT 0x0044d9e0
// name: string - the script function "StartCareer" calls it
void PlayerProfile::StartCareer()
{
	m_data.m_careerStarted = 1;
	if (m_unlockAllClasses)
	{
		for (int i = 0; i < 4; i++)
			m_data.m_classEnabled[i] = 1;
		for (int i = 0; i < 64; i++)
			m_data.m_levelPosition[i] = 0;
		m_unlockAllClasses = 0;
	}
	if (m_unk180)
	{
		m_data.m_money = 40000;
		m_unk180 = 0;
	}
	if (m_unk184)
	{
		m_data.m_unkF8 = 1;
		m_unk184 = 0;
	}
}

// FUNCTION: FLATOUT 0x0044da60
// name: inferred - expanded in the script function "AddMoney" 0x44db10
unsigned int PlayerProfile::AddMoney(int money)
{
	m_data.m_money += money;
	m_data.m_totalMoneyCollected += money;
	if (Unk44F330(0x33BA69D, 0x33BA69D))
		m_data.m_money = 0;
	return m_data.m_money;
}

// FUNCTION: FLATOUT 0x0044daa0
// name: inferred - copies the data to the saved game, returns the size
int PlayerProfile::Save(unsigned char *data)
{
	m_data.m_version = 0x12;
	m_data.m_autosaveEnabled = 1;
	memcpy(data, &m_data, sizeof(m_data));
	return sizeof(m_data);
}

// FUNCTION: FLATOUT 0x0044dad0
// name: inferred - copies the data of a saved game, returns its size; older versions have 4 bytes less
int PlayerProfile::Load(const unsigned char *data)
{
	int size = sizeof(m_data);
	if (data[0] < 0x12)
		size = sizeof(m_data) - 4;
	memcpy(&m_data, data, size);
	m_data.m_autosaveEnabled = 1;
	return size;
}

// FUNCTION: FLATOUT 0x0044db10
// name: script
static int AddMoney(lua_State *L)
{
	PlayerProfile *profile = *CheckObject<PlayerProfile>(L, 1);
	int money = (int)luaL_checknumber(L, 2);
	lua_pushnumber(L, (lua_Number)profile->AddMoney(money));
	return 1;
}

// FUNCTION: FLATOUT 0x0044dbc0
// name: script
static int SubtractMoney(lua_State *L)
{
	PlayerProfile *profile = *CheckObject<PlayerProfile>(L, 1);
	int money = (int)luaL_checknumber(L, 2);
	lua_pushnumber(L, (lua_Number)profile->SubtractMoney(money));
	return 1;
}

// FUNCTION: FLATOUT 0x0044dc50
// name: script
static int GetMoney(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->m_data.m_money);
	return 1;
}

// FUNCTION: FLATOUT 0x0044dcc0
// name: script
static int SetMoney(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	(*object)->m_data.m_money = (int)luaL_checknumber(L, 2);
	return 0;
}

// FUNCTION: FLATOUT 0x0044dd20
// name: script
static int EnoughMoney(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushboolean(L, (*object)->m_data.m_money >= (unsigned int)(int)luaL_checknumber(L, 2));
	return 1;
}

// FUNCTION: FLATOUT 0x0044dd90
// name: script
static int SetName(lua_State *L)
{
	PlayerProfile *profile = *CheckObject<PlayerProfile>(L, 1);
	size_t length;
	luaL_checklstring(L, 2, &length);
	profile->SetName(L"UNLOCKALL");
	return 0;
}

// FUNCTION: FLATOUT 0x0044de10
// name: script
static int SetNameFromKeyboard(lua_State *L)
{
	PlayerProfile *profile = *CheckObject<PlayerProfile>(L, 1);
	profile->SetName(g_windowManager->m_textInput.c_str());
	return 0;
}

// FUNCTION: FLATOUT 0x0044dea0
// name: script
static int GetName(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	PushWideString(L, (*object)->m_data.m_name);
	return 1;
}

// FUNCTION: FLATOUT 0x0044df20
// name: script
static int SetCharacterType(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	(*object)->m_data.m_characterType = (int)luaL_checknumber(L, 2);
	return 0;
}

// FUNCTION: FLATOUT 0x0044df80
// name: script
static int GetCharacterType(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->m_data.m_characterType);
	return 1;
}

// FUNCTION: FLATOUT 0x0044dfe0
// name: script
static int GetCurrentClass(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->m_data.m_currentClass);
	return 1;
}

// FUNCTION: FLATOUT 0x0044e040
// name: script
static int SetCurrentClass(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	(*object)->m_data.m_currentClass = (int)luaL_checknumber(L, 2);
	return 0;
}

// FUNCTION: FLATOUT 0x0044e0a0
// name: script
static int GetLevelCompleted(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	int level = (int)luaL_checknumber(L, 2);
	lua_pushboolean(L, (*object)->IsLevelCompleted(level) ? 1 : 0);
	return 1;
}

// FUNCTION: FLATOUT 0x0044e130
// name: script
static int SetLevelCompleted(lua_State *L)
{
	PlayerProfile *profile = *CheckObject<PlayerProfile>(L, 1);
	profile->SetLevelCompleted((int)luaL_checknumber(L, 2));
	return 0;
}

// FUNCTION: FLATOUT 0x0044e1b0
// name: script
static int GetLevelPosition(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	int level = (int)luaL_checknumber(L, 2);
	lua_pushnumber(L, (lua_Number)(*object)->GetLevelPosition(level));
	return 1;
}

// FUNCTION: FLATOUT 0x0044e240
// name: script
static int SetLevelPosition(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	int level = (int)luaL_checknumber(L, 2);
	int position = (int)luaL_checknumber(L, 3);
	(*object)->SetLevelPosition(level, position);
	return 0;
}

// FUNCTION: FLATOUT 0x0044e2c0
// name: script
static int CareerStarted(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushboolean(L, (*object)->m_data.m_careerStarted);
	return 1;
}

// FUNCTION: FLATOUT 0x0044e320
// name: script
static int StartCareer(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	(*object)->StartCareer();
	return 0;
}

// FUNCTION: FLATOUT 0x0044e370
// name: script
static int EnableClass(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	(*object)->m_data.m_classEnabled[(int)luaL_checknumber(L, 2) - 1] = 1;
	return 0;
}

// FUNCTION: FLATOUT 0x0044e3e0
// name: script
static int GetEnabledClasses(lua_State *L)
{
	PlayerProfile *profile = *CheckObject<PlayerProfile>(L, 1);
	lua_pushboolean(L, profile->m_data.m_classEnabled[0]);
	lua_pushboolean(L, profile->m_data.m_classEnabled[1]);
	lua_pushboolean(L, profile->m_data.m_classEnabled[2]);
	lua_pushboolean(L, profile->m_data.m_classEnabled[3]);
	return 4;
}

// FUNCTION: FLATOUT 0x0044e460
// name: script
static int Reset(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	(*object)->Reset();
	return 0;
}

// FUNCTION: FLATOUT 0x0044e4b0
// name: script
static int GetTotalKilometers(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->m_data.m_totalKilometers);
	return 1;
}

// FUNCTION: FLATOUT 0x0044e520
// name: script
static int GetTotalMoneyCollected(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->m_data.m_totalMoneyCollected);
	return 1;
}

// FUNCTION: FLATOUT 0x0044e590
// name: script
static int GetAutosaveEnabled(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushboolean(L, (*object)->m_data.m_autosaveEnabled);
	return 1;
}

// FUNCTION: FLATOUT 0x0044e5f0
// name: script
static int SetAutosaveEnabled(lua_State *L)
{
	PlayerProfile *profile = *CheckObject<PlayerProfile>(L, 1);
	profile->m_data.m_autosaveEnabled = !lua_isnil(L, 2);
	return 0;
}

// FUNCTION: FLATOUT 0x0044e650
// name: script
static int GetAutosaveSlot(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->m_data.m_autosaveSlot);
	return 1;
}

// FUNCTION: FLATOUT 0x0044e6b0
// name: script
static int SetAutosaveSlot(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	(*object)->m_data.m_autosaveSlot = (int)luaL_checknumber(L, 2);
	return 0;
}

// FUNCTION: FLATOUT 0x0044e710
// name: script
static int AddUpgrade(lua_State *L)
{
	PlayerProfile *profile = *CheckObject<PlayerProfile>(L, 1);
	profile->m_data.m_upgrades[profile->m_data.m_numUpgrades] = (int)luaL_checknumber(L, 2);
	profile->m_data.m_numUpgrades++;
	return 0;
}

// FUNCTION: FLATOUT 0x0044e790
// name: script
static int GetNumUpgrades(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->m_data.m_numUpgrades);
	return 1;
}

// FUNCTION: FLATOUT 0x0044e7f0
// name: script
static int GetUpgrade(lua_State *L)
{
	PlayerProfile *profile = *CheckObject<PlayerProfile>(L, 1);
	int index = (int)luaL_checknumber(L, 2);
	lua_pushnumber(L, (lua_Number)profile->GetUpgrade(index));
	return 1;
}

// FUNCTION: FLATOUT 0x0044e880
// name: script
static int FindUpgrade(lua_State *L)
{
	PlayerProfile *profile = *CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)profile->FindUpgrade((unsigned char)(int)luaL_checknumber(L, 2)));
	return 1;
}

// FUNCTION: FLATOUT 0x0044e920
// name: script
static int ResetUpgrades(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	(*object)->ResetUpgrades();
	return 0;
}

// FUNCTION: FLATOUT 0x0044e990
// name: script
static int SetAutoTransmission(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	int enabled = lua_toboolean(L, 2) != 0;
	(*object)->m_data.m_autoTransmission = enabled;
	return 0;
}

// FUNCTION: FLATOUT 0x0044e9f0
// name: script
static int SetEasyDifficulty(lua_State *L)
{
	PlayerProfile *profile = *CheckObject<PlayerProfile>(L, 1);
	profile->m_data.m_easyDifficulty = lua_isnumber(L, 2) != 0;
	return 0;
}

// FUNCTION: FLATOUT 0x0044ea50
// name: script
static int CareerModeCarSelected(lua_State *L)
{
	PlayerProfile *profile = *CheckObject<PlayerProfile>(L, 1);
	if (lua_isnumber(L, 2))
	{
		profile->m_data.m_careerModeCarSelected = (int)lua_tonumber(L, 2) != 0;
		return 0;
	}
	lua_pushboolean(L, profile->m_data.m_careerModeCarSelected);
	return 1;
}

// FUNCTION: FLATOUT 0x0044eae0
// name: script
static int GetCarClass(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->m_data.m_carClass);
	return 1;
}

// FUNCTION: FLATOUT 0x0044eb40
// name: script
static int SetCarClass(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	(*object)->m_data.m_carClass = (int)luaL_checknumber(L, 2);
	return 0;
}

// FUNCTION: FLATOUT 0x0044eba0
// name: script
static int GetCarType(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->m_data.m_carType);
	return 1;
}

// FUNCTION: FLATOUT 0x0044ec00
// name: script
static int SetCarType(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	(*object)->m_data.m_carType = (int)luaL_checknumber(L, 2);
	return 0;
}

// FUNCTION: FLATOUT 0x0044ec60
// name: script
static int GetCarSkin(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->m_data.m_carSkin);
	return 1;
}

// FUNCTION: FLATOUT 0x0044ecc0
// name: script
static int SetCarSkin(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	(*object)->m_data.m_carSkin = (int)luaL_checknumber(L, 2);
	return 0;
}

// FUNCTION: FLATOUT 0x0044ed20
// name: script
static int GetLastRaceWinning(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->m_lastRaceWinning);
	return 1;
}

// FUNCTION: FLATOUT 0x0044ed90
// name: script
static int GetLastRacePosition(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->m_lastRacePosition);
	return 1;
}

// FUNCTION: FLATOUT 0x0044edf0
// name: script
static int GetLastRaceFinished(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushboolean(L, (*object)->m_lastRaceFinished ? 1 : 0);
	return 1;
}

// FUNCTION: FLATOUT 0x0044ee50
// name: script
static int GetLastRaceSmashScore(lua_State *L)
{
	PlayerProfile *profile = *CheckObject<PlayerProfile>(L, 1);
	int index = (int)luaL_checknumber(L, 2);
	lua_pushnumber(L, (lua_Number)profile->m_smashScores[index].m_unk0);
	lua_pushnumber(L, (lua_Number)profile->m_smashScores[index].m_money);
	return 2;
}

// FUNCTION: FLATOUT 0x0044eed0
// name: script
static int GetLastRaceSmashTotalMoney(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->GetSmashTotalMoney());
	return 1;
}

// FUNCTION: FLATOUT 0x0044ef60
// name: script
static int GetLastStuntScore(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	PushWideString(L, (*object)->m_lastStuntScore.c_str());
	return 1;
}

// FUNCTION: FLATOUT 0x0044eff0
// name: script
static int ResetCarPrice(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	(*object)->m_data.m_carPrice = 0;
	return 0;
}

// FUNCTION: FLATOUT 0x0044f040
// name: script
static int AddToCarPrice(lua_State *L)
{
	PlayerProfile *profile = *CheckObject<PlayerProfile>(L, 1);
	profile->m_data.m_carPrice += (int)luaL_checknumber(L, 2);
	return 0;
}

// FUNCTION: FLATOUT 0x0044f0b0
// name: script
static int GetCarPrice(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->m_data.m_carPrice);
	return 1;
}

// FUNCTION: FLATOUT 0x0044f110
// name: script
static int PossibleToFinishClass(lua_State *L)
{
	PlayerProfile *profile = *CheckObject<PlayerProfile>(L, 1);
	int possible = (int)luaL_checknumber(L, 2);
	if (possible == 0)
	{
		profile->m_possibleToFinishClass = 0;
		profile->m_classCompletionPrize = 0;
	}
	else
	{
		profile->m_possibleToFinishClass = possible;
		profile->m_classCompletionPrize = (int)luaL_checknumber(L, 3);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x0044f1a0
// name: script
static int GetClassCompletionPrize(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->m_classCompletionPrize);
	return 1;
}

// FUNCTION: FLATOUT 0x0044f210
// name: script
static int FinishedClass(lua_State *L)
{
	PlayerProfile **object = CheckObject<PlayerProfile>(L, 1);
	lua_pushnumber(L, (lua_Number)(*object)->m_data.m_finishedClass);
	return 1;
}

// name: inferred - functions of the script class, 0x6598c0.
const luaL_reg g_playerProfileFunctions[] =
{
	{ "GetName", GetName },
	{ "SetName", SetName },
	{ "SetNameFromKeyboard", SetNameFromKeyboard },
	{ "GetMoney", GetMoney },
	{ "SetCharacterType", SetCharacterType },
	{ "GetCharacterType", GetCharacterType },
	{ "SetCarType", SetCarType },
	{ "GetCarType", GetCarType },
	{ "SetCarSkin", SetCarSkin },
	{ "GetCarSkin", GetCarSkin },
	{ "GetCarClass", GetCarClass },
	{ "SetCarClass", SetCarClass },
	{ "SetAutoTransmission", SetAutoTransmission },
	{ "SetEasyDifficulty", SetEasyDifficulty },
	{ "SetMoney", SetMoney },
	{ "CareerModeCarSelected", CareerModeCarSelected },
	{ "AddMoney", AddMoney },
	{ "SubtractMoney", SubtractMoney },
	{ "Defaults", Reset },
	{ "EnoughMoney", EnoughMoney },
	{ "GetCurrentClass", GetCurrentClass },
	{ "SetCurrentClass", SetCurrentClass },
	{ "GetLevelCompleted", GetLevelCompleted },
	{ "SetLevelCompleted", SetLevelCompleted },
	{ "GetLevelPosition", GetLevelPosition },
	{ "SetLevelPosition", SetLevelPosition },
	{ "GetTotalKilometers", GetTotalKilometers },
	{ "GetTotalMoneyCollected", GetTotalMoneyCollected },
	{ "ResetCarPrice", ResetCarPrice },
	{ "AddToCarPrice", AddToCarPrice },
	{ "GetCarPrice", GetCarPrice },
	{ "CareerStarted", CareerStarted },
	{ "StartCareer", StartCareer },
	{ "EnableClass", EnableClass },
	{ "GetEnabledClasses", GetEnabledClasses },
	{ "Reset", Reset },
	{ "GetAutosaveEnabled", GetAutosaveEnabled },
	{ "SetAutosaveEnabled", SetAutosaveEnabled },
	{ "SetAutosaveSlot", SetAutosaveSlot },
	{ "GetAutosaveSlot", GetAutosaveSlot },
	{ "AddUpgrade", AddUpgrade },
	{ "GetNumUpgrades", GetNumUpgrades },
	{ "GetUpgrade", GetUpgrade },
	{ "FindUpgrade", FindUpgrade },
	{ "ResetUpgrades", ResetUpgrades },
	{ "GetLastRaceWinning", GetLastRaceWinning },
	{ "GetLastRacePosition", GetLastRacePosition },
	{ "GetLastRaceFinished", GetLastRaceFinished },
	{ "GetLastRaceSmashScore", GetLastRaceSmashScore },
	{ "GetLastRaceSmashTotalMoney", GetLastRaceSmashTotalMoney },
	{ "GetLastStuntScore", GetLastStuntScore },
	{ "GetClassCompletionPrize", GetClassCompletionPrize },
	{ "PossibleToFinishClass", PossibleToFinishClass },
	{ "FinishedClass", FinishedClass },
	{ NULL, NULL }
};

// FUNCTION: FLATOUT 0x0044f270
// name: inferred - makes the metatable and a global userdata with the pointer to the object
void PlayerProfile::RegisterObject(lua_State *L, const char *name, PlayerProfile *object)
{
	s_className = name;
	if (!name)
	{
		lua_pushstring(L, "Class name not given!");
		lua_error(L);
	}
	lua_newtable(L);
	int methods = lua_gettop(L);
	luaL_newmetatable(L, name);
	int metatable = lua_gettop(L);
	lua_pushliteral(L, "__index");
	lua_pushvalue(L, methods);
	lua_settable(L, metatable);
	lua_pushliteral(L, "__newindex");
	lua_pushvalue(L, methods);
	lua_settable(L, metatable);
	lua_settop(L, -3);
	lua_pushstring(L, name);
	*(PlayerProfile **)lua_newuserdata(L, sizeof(PlayerProfile *)) = object;
	luaL_getmetatable(L, name);
	lua_setmetatable(L, -2);
	lua_settable(L, LUA_GLOBALSINDEX);
}
