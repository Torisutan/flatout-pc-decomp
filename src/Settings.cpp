// The options of the game: saved in SaveGame/options.cfg, read and set by the menu scripts.
// File name: string ("Settings" is the script table that 0x439d20 makes).
#include <stdio.h>
#include <string.h>
#include "File.h"
#include "FloatToInt.h"
#include "Memory.h"
#include "ScriptHost.h"
#include "Settings.h"

Settings g_settings;

SettingEntry g_settingEntries[] =
{
	{ "Version", "Settings", &g_settings.m_version, SETTING_INT, 0.0f, 1000000.0f },
	{ "Game", "ImperialUnits", &g_settings.m_imperialUnits, SETTING_BOOL, 0.0f, 0.0f },
	{ "Game", "OverlayGauges", &g_settings.m_overlayGauges, SETTING_BOOL, 0.0f, 0.0f },
	{ "Game", "IngameMap", &g_settings.m_ingameMap, SETTING_BOOL, 0.0f, 0.0f },
	{ "Game", "Ragdoll", &g_settings.m_ragdoll, SETTING_BOOL, 0.0f, 0.0f },
	{ "Game", "DefaultPlayerName", g_settings.m_defaultPlayerName, SETTING_STRING, 0.0f, 0.0f },
	{ "Game", "Camera", &g_settings.m_camera, SETTING_INT, 0.0f, 9.0f },
	{ "Control", "ControllerGuid", g_selectedController.m_guidText, SETTING_STRING, 0.0f, 0.0f },
	{ "Control", "Controller", &g_selectedController.m_index, SETTING_INT, 0.0f, 2.0f },
	{ "Control", "ForceFeedback", &g_selectedController.m_forceFeedback, SETTING_BOOL, 0.0f, 0.0f },
	{ "Control", "ForceMagnitude", &g_selectedController.m_forceMagnitude, SETTING_INT, 0.0f, 100.0f },
	{ "Control", "ControllerSensitivity", &g_selectedController.m_sensitivity, SETTING_INT, 0.0f, 100.0f },
	{ "Control", "ControllerDeadzone", &g_selectedController.m_deadzone, SETTING_INT, 0.0f, 100.0f },
	{ "Control", "ControllerSaturation", &g_selectedController.m_saturation, SETTING_INT, 0.0f, 100.0f },
	{ "Control", "ControllerLayout", &g_selectedController.m_layout, SETTING_INT, 0.0f, 10.0f },
	{ "Control", "DigitalCenteringSpeed", &g_selectedController.m_digitalCenteringSpeed, SETTING_FLOAT, 0.0f, 100.0f },
	{ "Control", "DigitalSteeringMaxSpeed", &g_selectedController.m_digitalSteeringMaxSpeed, SETTING_FLOAT, 0.0f, 100.0f },
	{ "Control", "DigitalSteeringMinSpeed", &g_selectedController.m_digitalSteeringMinSpeed, SETTING_FLOAT, 0.0f, 100.0f },
	{ "Visual", "AlphaBlend", &g_settings.m_alphaBlend, SETTING_BOOL, 0.0f, 0.0f },
	{ "Visual", "SunFlare", &g_settings.m_sunFlare, SETTING_BOOL, 0.0f, 0.0f },
	{ "Visual", "TextureQuality", &g_settings.m_textureQuality, SETTING_INT, 0.0f, 4.0f },
	{ "Visual", "TrackDetail", &g_settings.m_trackDetail, SETTING_INT, 0.0f, 2.0f },
	{ "Visual", "PS2MotionBlurIngame", &g_settings.m_ps2MotionBlurIngame, SETTING_INT, 0.0f, 255.0f },
	{ "Visual", "Visibility", &g_settings.m_visibility, SETTING_INT, 0.0f, 100.0f },
	{ "Audio", "InterfaceMusicVolume", &g_settings.m_interfaceMusicVolume, SETTING_INT, 0.0f, 100.0f },
	{ "Audio", "InterfaceSfxVolume", &g_settings.m_interfaceSfxVolume, SETTING_INT, 0.0f, 100.0f },
	{ "Audio", "IngameMusicVolume", &g_settings.m_ingameMusicVolume, SETTING_INT, 0.0f, 100.0f },
	{ "Audio", "IngameAmbientVolume", &g_settings.m_ingameAmbientVolume, SETTING_INT, 0.0f, 100.0f },
	{ "Audio", "IngameSfxVolume", &g_settings.m_ingameSfxVolume, SETTING_INT, 0.0f, 100.0f },
	{ "Audio", "DopplerEffects", &g_settings.m_dopplerEffects, SETTING_BOOL, 0.0f, 0.0f },
	{ "Network", "Port", &g_settings.m_port, SETTING_INT, 0.0f, 65536.0f },
	{ "Network", "BroadcastPort", &g_settings.m_broadcastPort, SETTING_INT, 0.0f, 65536.0f },
	{ "Network", "FrameSendInterval", &g_settings.m_frameSendInterval, SETTING_INT, 0.0f, 1000.0f },
	{ "Network", "DamageSendInterval", &g_settings.m_damageSendInterval, SETTING_INT, 0.0f, 5000.0f },
	{ "Network", "UpdateDelayAfterCollision", &g_settings.m_updateDelayAfterCollision, SETTING_INT, 0.0f, 500.0f },
	{ "Network", "ForceUpdateAfter", &g_settings.m_forceUpdateAfter, SETTING_INT, 0.0f, 500.0f },
	{ "Network", "PingInterval", &g_settings.m_pingInterval, SETTING_INT, 0.0f, 5000.0f },
	{ "Network", "DeadReckonTimestep", &g_settings.m_deadReckonTimestep, SETTING_INT, 0.0f, 50.0f },
	{ "Network", "GhostModeLatency", &g_settings.m_ghostModeLatency, SETTING_INT, 0.0f, 5000.0f },
	{ "Network", "TrafficRelaying", &g_settings.m_trafficRelaying, SETTING_BOOL, 0.0f, 0.0f },
	{ "Network", "FirewallCheck", &g_settings.m_firewallCheck, SETTING_BOOL, 0.0f, 0.0f },
	{ NULL, NULL, NULL, SETTING_INT, 0.0f, 0.0f }
};

// FUNCTION: FLATOUT 0x004398c0
// name: inferred - runs the options file as a script, an old one is written again
void Settings::Load(const char *fileName)
{
	if (FileExists(fileName, FILE_NOT_IN_ARCHIVE))
		g_scriptHost->m_lua->RunFile(fileName, FILE_NOT_IN_ARCHIVE);
	else
	{
		Reset();
		m_version = SETTINGS_VERSION;
	}
	memcpy(&m_controller->m_guid, StringToGuid(m_controller->m_guidText), sizeof(GUID));
	if (m_version < SETTINGS_VERSION)
	{
		m_version = SETTINGS_VERSION;
		Save("SaveGame/options.cfg");
	}
	m_changed = 0;
}

// FUNCTION: FLATOUT 0x00439940
// name: inferred - writes the options file, one assignment for each entry of the table
void Settings::Save(const char *fileName)
{
	File file;
	char text[1024];
	strcpy(m_controller->m_guidText, GuidToString((const unsigned char *)&m_controller->m_guid));
	file.Open(fileName, STREAM_WRITE | FILE_UNK8);
	sprintf(text, "\n\n");
	file.Write(text, strlen(text));
	int i = 0;
	while (g_settingEntries[i].m_category && g_settingEntries[i].m_name && g_settingEntries[i].m_value)
	{
		switch (g_settingEntries[i].m_type)
		{
		case SETTING_BOOL:
			sprintf(text, "Settings.%s.%s = %s\n", g_settingEntries[i].m_category, g_settingEntries[i].m_name, *(int *)g_settingEntries[i].m_value ? "TRUE" : "FALSE");
			break;
		case SETTING_INT:
			sprintf(text, "Settings.%s.%s = %d \t\t\t#[%d .. %d]\n", g_settingEntries[i].m_category, g_settingEntries[i].m_name, *(int *)g_settingEntries[i].m_value,
				FloatToInt(g_settingEntries[i].m_min), FloatToInt(g_settingEntries[i].m_max));
			break;
		case SETTING_FLOAT:
			sprintf(text, "Settings.%s.%s = %4.4f \t\t\t#[%4.1f .. %4.1f]\n", g_settingEntries[i].m_category, g_settingEntries[i].m_name, *(float *)g_settingEntries[i].m_value,
				g_settingEntries[i].m_min, g_settingEntries[i].m_max);
			break;
		case SETTING_STRING:
			sprintf(text, "Settings.%s.%s = \"%s\"\n", g_settingEntries[i].m_category, g_settingEntries[i].m_name, (char *)g_settingEntries[i].m_value);
			break;
		}
		file.Write(text, strlen(text));
		i++;
	}
	file.Close();
	m_changed = 0;
}

// FUNCTION: FLATOUT 0x00439ba0
// name: inferred - sets the default values
void Settings::Reset()
{
	m_version = 0;
	m_imperialUnits = 1;
	m_overlayGauges = 1;
	m_ingameMap = 1;
	m_ragdoll = 1;
	m_unk24 = 0;
	m_unk28 = 3;
	m_unk2C = 4;
	m_numCars = 6;
	m_camera = 0;
	m_unk40 = 0.5f;
	m_unk38 = 0.5f;
	m_unk3C = 50.0f;
	m_unk44 = 100;
	sprintf(m_defaultPlayerName, "Player");
	memset(m_controller->m_guidText, 0, sizeof(m_controller->m_guidText));
	memset(&m_controller->m_guid, 0, sizeof(m_controller->m_guid));
	m_controller->m_index = 0;
	m_controller->m_forceFeedback = 1;
	m_controller->m_forceMagnitude = 100;
	m_controller->m_deadzone = 0;
	m_controller->m_saturation = 90;
	m_controller->m_sensitivity = 90;
	m_controller->m_layout = 0;
	m_controller->m_digitalCenteringSpeed = 0.999f;
	m_controller->m_digitalSteeringMaxSpeed = 1.85f;
	m_controller->m_digitalSteeringMinSpeed = 1.25f;
	m_alphaBlend = 1;
	m_unk60 = 1;
	m_sunFlare = 1;
	m_textureQuality = 2;
	m_trackDetail = 2;
	m_ps2MotionBlurIngame = 32;
	m_visibility = 100;
	m_interfaceMusicVolume = 70;
	m_ingameMusicVolume = 50;
	m_ingameAmbientVolume = 35;
	m_ingameSfxVolume = 35;
	m_interfaceSfxVolume = 35;
	m_dopplerEffects = 0;
	m_unk90 = 0;
	m_port = 23756;
	m_broadcastPort = 23757;
	m_frameSendInterval = 50;
	m_damageSendInterval = 500;
	m_updateDelayAfterCollision = 0;
	m_forceUpdateAfter = 300;
	m_deadReckonTimestep = 10;
	m_pingInterval = 500;
	m_ghostModeLatency = 500;
	m_trafficRelaying = 1;
	m_firewallCheck = 1;
	m_changed = 1;
}

static int GetSetting(lua_State *L);
static int SetSetting(lua_State *L);
static int GetValueMin(lua_State *L);
static int GetValueMax(lua_State *L);
static int LoadSettings(lua_State *L);
static int SaveSettings(lua_State *L);

// FUNCTION: FLATOUT 0x00439d20
// name: inferred - creates the script table Settings
void Settings::RegisterScript(lua_State *L)
{
	LuaValue top(L);	// evidence: the frame has 8 bytes and the saved top is in the second half, like m_index

	lua_newtable(L);
	int metatable = lua_gettop(L);
	SetFunction(L, metatable, "__index", GetSetting);
	SetFunction(L, metatable, "__newindex", SetSetting);

	lua_newtable(L);
	int table = lua_gettop(L);
	lua_pushstring(L, "Settings");
	lua_pushvalue(L, table);
	lua_settable(L, LUA_GLOBALSINDEX);

	lua_newtable(L);
	int version = lua_gettop(L);
	lua_pushstring(L, "Version");
	lua_pushvalue(L, version);
	lua_settable(L, table);
	SetString(L, version, "Category", "Version");
	lua_pushvalue(L, metatable);
	lua_setmetatable(L, version);

	lua_newtable(L);
	int game = lua_gettop(L);
	lua_pushstring(L, "Game");
	lua_pushvalue(L, game);
	lua_settable(L, table);
	SetString(L, game, "Category", "Game");
	lua_pushvalue(L, metatable);
	lua_setmetatable(L, game);

	lua_newtable(L);
	int control = lua_gettop(L);
	lua_pushstring(L, "Control");
	lua_pushvalue(L, control);
	lua_settable(L, table);
	SetString(L, control, "Category", "Control");
	lua_pushvalue(L, metatable);
	lua_setmetatable(L, control);

	lua_newtable(L);
	int visual = lua_gettop(L);
	lua_pushstring(L, "Visual");
	lua_pushvalue(L, visual);
	lua_settable(L, table);
	SetString(L, visual, "Category", "Visual");
	lua_pushvalue(L, metatable);
	lua_setmetatable(L, visual);

	lua_newtable(L);
	int audio = lua_gettop(L);
	lua_pushstring(L, "Audio");
	lua_pushvalue(L, audio);
	lua_settable(L, table);
	SetString(L, audio, "Category", "Audio");
	lua_pushvalue(L, metatable);
	lua_setmetatable(L, audio);

	lua_newtable(L);
	int network = lua_gettop(L);
	lua_pushstring(L, "Network");
	lua_pushvalue(L, network);
	lua_settable(L, table);
	SetString(L, network, "Category", "Network");
	lua_pushvalue(L, metatable);
	lua_setmetatable(L, network);

	SetFunction(L, table, "GetValueMin", GetValueMin);
	SetFunction(L, table, "GetValueMax", GetValueMax);
	SetFunction(L, table, "LoadSettings", LoadSettings);
	SetFunction(L, table, "SaveSettings", SaveSettings);
	lua_settop(L, top.m_index);
}

// FUNCTION: FLATOUT 0x0043a050
// name: inferred - "__index" of the category tables
static int GetSetting(lua_State *L)
{
	const char *category = LuaValue(L, 1).GetString("Category");
	const char *name = lua_tostring(L, 2);
	if (!name || !category)
	{
		lua_pushstring(L, "Settings::index or table not stringable");
		lua_error(L);
		return 0;
	}

	SettingEntry *entry = NULL;
	for (int i = 0; g_settingEntries[i].m_category && g_settingEntries[i].m_name && g_settingEntries[i].m_value; i++)
	{
		if (!strcmp(category, g_settingEntries[i].m_category) && !strcmp(g_settingEntries[i].m_name, name))
		{
			entry = &g_settingEntries[i];
			break;
		}
	}
	if (!entry || !entry->m_value)
		return 0;
	switch (entry->m_type)
	{
	case SETTING_BOOL:
		lua_pushboolean(L, *(int *)entry->m_value ? true : false);
		break;
	case SETTING_INT:
		lua_pushnumber(L, (lua_Number)*(int *)entry->m_value);
		break;
	case SETTING_FLOAT:
		lua_pushnumber(L, *(float *)entry->m_value);
		break;
	case SETTING_STRING:
		lua_pushstring(L, (char *)entry->m_value);
		break;
	}
	return 1;
}

// FUNCTION: FLATOUT 0x0043a240
// name: inferred - "__newindex" of the category tables
static int SetSetting(lua_State *L)
{
	const char *category = LuaValue(L, 1).GetString("Category");
	const char *name = lua_tostring(L, 2);
	if (!name || !category)
	{
		lua_pushstring(L, "Settings::index or table not stringable");
		lua_error(L);
		return 0;
	}

	SettingEntry *entry = NULL;
	for (int i = 0; g_settingEntries[i].m_category && g_settingEntries[i].m_name && g_settingEntries[i].m_value; i++)
	{
		if (!strcmp(category, g_settingEntries[i].m_category) && !strcmp(g_settingEntries[i].m_name, name))
		{
			entry = &g_settingEntries[i];
			break;
		}
	}
	if (!entry || !entry->m_value)
		return 0;
	switch (entry->m_type)
	{
	case SETTING_BOOL:
		*(int *)entry->m_value = lua_tonumber(L, 3) != 0.0f ? 1 : 0;
		break;
	case SETTING_INT:
		{
			float value = lua_tonumber(L, 3);
			if (value < entry->m_min)
				value = entry->m_min;
			else if (value > entry->m_max)
				value = entry->m_max;
			*(int *)entry->m_value = FloatToInt(value);
		}
		break;
	case SETTING_FLOAT:
		{
			float value = lua_tonumber(L, 3);
			if (value < entry->m_min)
				value = entry->m_min;
			else if (value > entry->m_max)
				value = entry->m_max;
			*(float *)entry->m_value = value;
		}
		break;
	case SETTING_STRING:
		{
			char *text = (char *)entry->m_value;
			strcpy(text, lua_tostring(L, 3));
			if (!strcmp(entry->m_name, "ControllerGuid"))
				memcpy(&g_settings.m_controller->m_guid, StringToGuid(text), sizeof(GUID));
		}
		break;
	}
	g_settings.m_changed = 1;
	return 0;
}

// FUNCTION: FLATOUT 0x0043a560
// name: script - registered in 0x439d20
static int GetValueMin(lua_State *L)
{
	const char *name = lua_tostring(L, 1);
	if (name)
	{
		int i = 0;
		while (g_settingEntries[i].m_category && g_settingEntries[i].m_name)
		{
			char text[256];
			SettingEntry *entry = &g_settingEntries[i++];
			sprintf(text, "%s.%s", entry->m_category, entry->m_name);
			if (!strcmp(text, name))
			{
				lua_pushnumber(L, entry->m_min);
				return 1;
			}
		}
	}
	lua_pushnumber(L, 0.0f);
	return 1;
}

// FUNCTION: FLATOUT 0x0043a630
// name: script - registered in 0x439d20
static int GetValueMax(lua_State *L)
{
	const char *name = lua_tostring(L, 1);
	if (name)
	{
		int i = 0;
		while (g_settingEntries[i].m_category && g_settingEntries[i].m_name)
		{
			char text[256];
			SettingEntry *entry = &g_settingEntries[i++];
			sprintf(text, "%s.%s", entry->m_category, entry->m_name);
			if (!strcmp(text, name))
			{
				lua_pushnumber(L, entry->m_max);
				return 1;
			}
		}
	}
	lua_pushnumber(L, 0.0f);
	return 1;
}

// FUNCTION: FLATOUT 0x0043a700
// name: script - registered in 0x439d20
static int LoadSettings(lua_State *L)
{
	g_settings.Load("SaveGame/options.cfg");
	return 0;
}

// FUNCTION: FLATOUT 0x0043a720
// name: script - registered in 0x439d20
static int SaveSettings(lua_State *L)
{
	g_settings.Save("SaveGame/options.cfg");
	return 0;
}
