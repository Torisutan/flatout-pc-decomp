// Script functions of the GUI object.
// File name: string - class name "GUI" 0x66195c.
#include "LuaScript.h"
#include "GUI.h"
#include "Bfs.h"
#include "Controller.h"
#include "LuaTable.h"
#include "Menu.h"
#include "ScriptHost.h"
#include "MenuScene.h"
#include "Phrases.h"
#include "Settings.h"
#include "Texture.h"
#include "VideoPlayer.h"
#include "Window.h"
#include <stdio.h>
#include <string.h>
#include <wchar.h>

const char *GUI::s_className;

// FUNCTION: FLATOUT 0x00461690
// name: inferred - registers the class "GUI" 0x66195c
void GUI::Register()
{
	LuaStackGuard guard(g_scriptHost->m_lua->m_state);
	RegisterObject(g_scriptHost->m_lua->m_state, "GUI", this);
	AddClassFunctions(g_scriptHost->m_lua->m_state, s_className, g_guiFunctions);
	m_unk16C = 0;
}

// FUNCTION: FLATOUT 0x00461740
// name: inferred - only called by the script function InitMenuLoop 0x463990
// Incomplete: start of the window manager, fonts, timer, menu scene and controller reset before the script table are not written yet.
void GUI::InitMenuLoop()
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	WindowManager::Create();
	m_menu = new Menu;
	lua_newtable(L);
	int table = lua_gettop(L);
	lua_pushstring(L, "Input");
	lua_pushvalue(L, table);
	lua_settable(L, LUA_GLOBALSINDEX);
	SetFunction(L, table, "GetControllerType", GetControllerType);
	SetFunction(L, table, "GetNumControllers", GetNumControllers);
	SetFunction(L, table, "GetControllerName", GetControllerName);
	SetFunction(L, table, "GetControllerGuid", GetControllerGuid);
	SetFunction(L, table, "GetButtonName", GetButtonName);
	SetFunction(L, table, "GetControllerFeedback", GetControllerFeedback);
	SetFunction(L, table, "RemapBegin", RemapBegin);
	SetFunction(L, table, "Remap", Remap);
	SetFunction(L, table, "RemapEnd", RemapEnd);
	SetFunction(L, table, "GetSensitivity", GetSensitivity);
	SetFunction(L, table, "SetSensitivity", SetSensitivity);
	SetFunction(L, table, "GetDeadZone", GetDeadZone);
	SetFunction(L, table, "SetDeadZone", SetDeadZone);
	SetFunction(L, table, "LoadActionMap", LoadActionMap);
	SetFunction(L, table, "SaveActionMap", SaveActionMap);
	SetFunction(L, table, "ResetActionMap", ResetActionMap);
	SetNumber(L, table, "CONTROLLER_TYPE_NONE", CONTROLLER_TYPE_NONE);
	SetNumber(L, table, "CONTROLLER_TYPE_GAMEPAD", CONTROLLER_TYPE_GAMEPAD);
	SetNumber(L, table, "CONTROLLER_TYPE_KEYBOARD", CONTROLLER_TYPE_KEYBOARD);
	SetNumber(L, table, "CONTROLLER_TYPE_WHEEL", CONTROLLER_TYPE_WHEEL);
	SetNumber(L, table, "CONTROLLER_TYPE_JOYSTICK", CONTROLLER_TYPE_JOYSTICK);
	SetNumber(L, table, "CONTROLLER_BUTTON_A", CONTROLLER_BUTTON_A);
	SetNumber(L, table, "CONTROLLER_BUTTON_B", CONTROLLER_BUTTON_B);
	SetNumber(L, table, "CONTROLLER_BUTTON_X", CONTROLLER_BUTTON_X);
	SetNumber(L, table, "CONTROLLER_BUTTON_Y", CONTROLLER_BUTTON_Y);
	SetNumber(L, table, "CONTROLLER_BUTTON_EXTRA1", CONTROLLER_BUTTON_EXTRA1);
	SetNumber(L, table, "CONTROLLER_BUTTON_EXTRA2", CONTROLLER_BUTTON_EXTRA2);
	SetNumber(L, table, "CONTROLLER_BUTTON_EXTRA3", CONTROLLER_BUTTON_EXTRA3);
	SetNumber(L, table, "CONTROLLER_BUTTON_EXTRA4", CONTROLLER_BUTTON_EXTRA4);
	SetNumber(L, table, "CONTROLLER_BUTTON_UP", CONTROLLER_BUTTON_UP);
	SetNumber(L, table, "CONTROLLER_BUTTON_DOWN", CONTROLLER_BUTTON_DOWN);
	SetNumber(L, table, "CONTROLLER_BUTTON_LEFT", CONTROLLER_BUTTON_LEFT);
	SetNumber(L, table, "CONTROLLER_BUTTON_RIGHT", CONTROLLER_BUTTON_RIGHT);
	SetNumber(L, table, "CONTROLLER_BUTTON_START", CONTROLLER_BUTTON_START);
	SetNumber(L, table, "CONTROLLER_BUTTON_SELECT", CONTROLLER_BUTTON_SELECT);
	SetNumber(L, table, "CONTROLLER_BUTTON_LEFT_TRIGGER", CONTROLLER_BUTTON_LEFT_TRIGGER);
	SetNumber(L, table, "CONTROLLER_BUTTON_RIGHT_TRIGGER", CONTROLLER_BUTTON_RIGHT_TRIGGER);
	SetNumber(L, table, "CONTROLLER_REMAP_DONE", CONTROLLER_REMAP_DONE);
	SetNumber(L, table, "CONTROLLER_REMAP_ERROR", CONTROLLER_REMAP_ERROR);
	SetNumber(L, table, "CONTROLLER_REMAP_PENDING", CONTROLLER_REMAP_PENDING);
	m_unk114 = 0;
	m_inMessageDialog = 0;
	m_unk230 = 0;
	m_showMusicInfo = 0;
	m_unk18 = 0.0f;
	m_unk100 = 0;
	m_unk0 = 0;
	m_unk104[0] = 0;
}

// FUNCTION: FLATOUT 0x004620f0
// name: inferred - only called by the script function of this name
void GUI::ResetMenuTimer()
{
	m_timer.Reset();
}

// FUNCTION: FLATOUT 0x00462500
// name: inferred - script function "CheckControllerDisconnect" sets the first condition
void GUI::CheckDisconnect()
{
	if (m_checkDisconnect && !m_unk118)
	{
		if (m_menuController == 0)
			m_disconnected = g_controllerManager->m_unk8 == 0;
		else
			m_disconnected = !g_controllerManager->m_controllers[m_menuController - 1]->IsActive();
	}
	else
		m_disconnected = 0;
}

// FUNCTION: FLATOUT 0x00462900
// name: inferred - lets the window manager handle its events
int UpdateWindows()
{
	WindowManager *windows = g_windowManager;
	if (windows->m_menuActive)
	{
		windows->m_timer.Update();
		windows->DispatchEvents();
	}
	return 1;
}

// FUNCTION: FLATOUT 0x00462f30
// name: inferred - same fade as MenuScene::StartFadeOff 0x4666f0, here for the background picture
void GUI::StartFadeOff()
{
	m_fadeOnRequested = 0;
	m_fadeStart = m_fade;
	m_fadeTarget = 1.0f;
	m_fadeSpeed = m_fade * 0.3f;
	m_fading = 1;
}

// FUNCTION: FLATOUT 0x00462f70
// name: inferred - same fade as MenuScene::StartFadeOn 0x466730
void GUI::StartFadeOn()
{
	m_fadeStart = m_fade;
	m_fadeTarget = 0.0f;
	m_fadeSpeed = (1.0f - m_fade) * 0.3f;
	m_fading = 1;
}

// FUNCTION: FLATOUT 0x00463990
// name: script - registered in table 0x659a80
static int InitMenuLoop(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->InitMenuLoop();
	return 0;
}

// FUNCTION: FLATOUT 0x004639e0
// name: script - registered in table 0x659a80
static int DeinitMenuLoop(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->DeinitMenuLoop();
	return 0;
}

// FUNCTION: FLATOUT 0x00463a30
// name: script - registered in table 0x659a80
static int ResetMenuTimer(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->ResetMenuTimer();
	return 0;
}

// FUNCTION: FLATOUT 0x00463a80
// name: script - registered in table 0x659a80
static int MenuLoop(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	if (!(*gui)->MenuLoop())
	{
		lua_pushnil(L);
		return 1;
	}
	lua_pushnumber(L, 1);
	return 1;
}

// FUNCTION: FLATOUT 0x00463af0
// name: script - registered in table 0x659a80
static int MenuLoopIngame(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	if (!(*gui)->MenuLoopIngame())
	{
		lua_pushnil(L);
		return 1;
	}
	lua_pushnumber(L, 1);
	return 1;
}

// FUNCTION: FLATOUT 0x00463b60
// name: script - registered in table 0x659a80
static int LoadResources(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->LoadResources();
	return 0;
}

// FUNCTION: FLATOUT 0x00463bb0
// name: script - registered in table 0x659a80
static int FreeResources(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->FreeResources();
	return 0;
}

// FUNCTION: FLATOUT 0x00463c00
// name: script - registered in table 0x659a80
static int GetTime(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	lua_pushnumber(L, (lua_Number)(*gui)->m_timer.m_time);
	return 1;
}

// FUNCTION: FLATOUT 0x00463c70
// name: script - registered in table 0x659a80
static int SetRenderScene(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	unsigned int render = (unsigned int)luaL_checknumber(L, 2);
	(*gui)->SetRenderScene(render != 0);
	return 0;
}

// FUNCTION: FLATOUT 0x00463ce0
// name: script - registered in table 0x659a80
static int LoadBackground(lua_State *L)
{
	GUI *gui = *CheckObject<GUI>(L, 1);
	if (!lua_isstring(L, 2))
	{
		gui->m_background.Clear();
		gui->m_backgroundName = "";
		gui->StartFadeOff();
		gui->m_unk100 = 1;
		return 0;
	}
	const char *name = luaL_checkstring(L, 2);
	if (gui->m_backgroundName != name)
	{
		gui->m_backgroundName = name;
		gui->m_background.Load(gui->m_backgroundName.c_str());
		if (gui->m_renderScene)
			gui->m_menuScene->StartFadeOff();
		else
			gui->StartFadeOff();
		gui->m_fadeOnRequested = 0;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00463e40
// name: script - registered in table 0x659a80
static int GetMenuController(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	lua_pushnumber(L, (lua_Number)(*gui)->m_menuController);
	return 1;
}

// FUNCTION: FLATOUT 0x00463ea0
// name: script - registered in table 0x659a80
static int UploadTextures(lua_State *L)
{
	CheckObject<GUI>(L, 1);
	if (g_windowManager->m_unk30)
	{
		TextureManager *textures = g_textureManager;
		int count = textures->m_groups[0].m_textures.m_count;
		for (int i = 0; i < count; i++)
			textures->UploadNext(0);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00463f10
// name: script - registered in table 0x659a80
static int BackgroundVisible(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	lua_pushboolean(L, (*gui)->m_backgroundVisible);
	return 1;
}

// FUNCTION: FLATOUT 0x00463f70
// name: script - registered in table 0x659a80
static int SetRaceController(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->m_raceController = (unsigned int)luaL_checknumber(L, 2);
	return 0;
}

// FUNCTION: FLATOUT 0x00463fd0
// name: script - registered in table 0x659a80
static int ConfirmationDialog(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	size_t length;
	const char *text = luaL_checklstring(L, 2, &length);
	lua_pushboolean(L, (*gui)->ConfirmationDialog((const wchar_t *)text));
	return 1;
}

// FUNCTION: FLATOUT 0x00464040
// name: script - registered in table 0x659a80
static int MessageDialog(lua_State *L)
{
	GUI *gui = *CheckObject<GUI>(L, 1);
	size_t length;
	const wchar_t *text = (const wchar_t *)luaL_checklstring(L, 2, &length);
	float time = 3.0f;
	if (lua_isnumber(L, 3))
		time = lua_tonumber(L, 3);
	gui->ShowMessage(text, time);
	return 0;
}

// FUNCTION: FLATOUT 0x00464100
// name: script - registered in table 0x659a80
static int InMessageDialog(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	lua_pushboolean(L, (*gui)->m_inMessageDialog);
	return 1;
}

// FUNCTION: FLATOUT 0x00464160
// name: script - registered in table 0x659a80
static int GetActiveControllers(lua_State *L)
{
	CheckObject<GUI>(L, 1);
	lua_newtable(L);
	int table = lua_gettop(L);
	lua_pushboolean(L, true);
	lua_rawseti(L, table, 1);
	return 1;
}

// FUNCTION: FLATOUT 0x004641d0
// name: script - registered in table 0x659a80
static int ResetAllowedControllers(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->ResetAllowedControllers();
	return 0;
}

// FUNCTION: FLATOUT 0x00464230
// name: script - registered in table 0x659a80
static int SetControllerAllowed(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	unsigned int controller = (unsigned int)luaL_checknumber(L, 2);
	unsigned int allowed = (unsigned int)luaL_checknumber(L, 3);
	(*gui)->SetControllerAllowed(controller, allowed != 0);
	return 0;
}

// FUNCTION: FLATOUT 0x004642b0
// name: script - registered in table 0x659a80
static int GetLastActiveController(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	lua_pushnumber(L, (lua_Number)(*gui)->m_lastActiveController);
	return 1;
}

// FUNCTION: FLATOUT 0x00464310
// name: script - registered in table 0x659a80
static int PlayVideo(lua_State *L)
{
	GUI *gui = *CheckObject<GUI>(L, 1);
	char fileName[128];
	sprintf(fileName, "%s.avi", luaL_checkstring(L, 2));
	gui->m_videoPlaying = OpenVideo(&gui->m_videoPlayer, fileName, 0);
	if (gui->m_videoPlaying)
	{
		g_controllerManager->Poll();
		g_controllerManager->ClearPressed();
		if (gui->m_videoPlayer->m_file)
			gui->m_videoPlaying = PlayVideo(gui->m_videoPlayer);
		else
			gui->m_videoPlaying = 1;
		VideoPlayer *player = gui->m_videoPlayer;
		if (player->m_file)
		{
			delete player->m_file;
			player->m_file = NULL;
		}
		gui->m_videoPlaying = 0;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00464430
// name: script - registered in table 0x659a80
static int PlayCredits(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->PlayCredits();
	return 0;
}

// FUNCTION: FLATOUT 0x00464480
// name: script - registered in table 0x659a80
static int IsVideoPlaying(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	lua_pushboolean(L, (*gui)->m_videoPlaying);
	return 1;
}

// FUNCTION: FLATOUT 0x004644d0
// name: script - registered in table "Input" by 0x461690
int GetControllerType(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_controllerManager->m_controllers[LuaValue(L, 1).ToInt()]->m_type);
	return 1;
}

// FUNCTION: FLATOUT 0x00464520
// name: string - "GetNumControllers" 0x661868 is passed to Lua together with this function in 0x461690
int GetNumControllers(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_controllerManager->m_numControllers);
	return 1;
}

// FUNCTION: FLATOUT 0x00464550
// name: script - registered in the table "Input" by 0x461740
int GetControllerName(lua_State *L)
{
	const char *name = g_controllerManager->m_controllers[LuaValue(L, 1).ToInt()]->m_name;
	wchar_t text[256];
	if (strcmp(name, "Keyboard") == 0)
		wcscpy(text, GetPhrase(901));
	else
	{
		char buffer[256];
		strcpy(buffer, name);
		if (strlen(buffer) > 15)
		{
			buffer[12] = 0;
			swprintf(text, L"%S...", buffer);
		}
		else
			swprintf(text, L"%S", buffer);
	}
	lua_pushlstring(L, (const char *)text, (wcslen(text) + 1) * sizeof(wchar_t));
	return 1;
}

// FUNCTION: FLATOUT 0x00464670
// name: script - registered in the table "Input" by 0x461740
int GetControllerGuid(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	lua_pushstring(L, GuidToString((const unsigned char *)&g_controllerManager->m_controllers[controller]->m_guid));
	return 1;
}

// FUNCTION: FLATOUT 0x004646c0
// name: script - registered in table "Input" by 0x461690
int GetControllerFeedback(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	bool hasForces = g_controllerManager->m_controllers[controller]->HasForces();
	lua_pushboolean(L, hasForces);
	return 1;
}

// FUNCTION: FLATOUT 0x00464710
// name: script - registered in table "Input" by 0x461690
int GetButtonName(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	int action = LuaValue(L, 2).ToInt();
	wchar_t name[256];
	swprintf(name, L"%S", g_controllerManager->m_controllers[controller]->m_bindingNames[action]);
	lua_pushlstring(L, (const char *)name, (wcslen(name) + 1) * sizeof(wchar_t));
	return 1;
}

// FUNCTION: FLATOUT 0x004647a0
// name: script - registered in table "Input" by 0x461690
int RemapBegin(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	int action = LuaValue(L, 2).ToInt();
	g_controllerManager->m_controllers[controller]->RemapBegin(action);
	return 0;
}

// FUNCTION: FLATOUT 0x004647f0
// name: script - registered in table "Input" by 0x461690
int Remap(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	int action = LuaValue(L, 2).ToInt();	// read by the original too, Controller::Remap has no parameter for it
	lua_Number result = (lua_Number)g_controllerManager->m_controllers[controller]->Remap();
	lua_pushnumber(L, result);
	return 1;
}

// FUNCTION: FLATOUT 0x00464860
// name: string - "RemapEnd" 0x6617f8 is passed to Lua together with this function in 0x461690
int RemapEnd(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	g_controllerManager->m_controllers[controller]->RemapEnd();
	return 0;
}

// FUNCTION: FLATOUT 0x00464890
// name: script - registered in table "Input" by 0x461690
int GetSensitivity(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	lua_Number sensitivity = (lua_Number)g_controllerManager->m_controllers[controller]->GetSensitivity();
	lua_pushnumber(L, sensitivity);
	return 1;
}

// FUNCTION: FLATOUT 0x004648e0
// name: script - registered in table "Input" by 0x461690
int SetSensitivity(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	int sensitivity = LuaValue(L, 2).ToInt();
	g_controllerManager->m_controllers[controller]->SetSensitivity(sensitivity);
	return 0;
}

// FUNCTION: FLATOUT 0x00464930
// name: script - registered in table "Input" by 0x461690
int GetDeadZone(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	lua_Number deadZone = (lua_Number)g_controllerManager->m_controllers[controller]->GetDeadZone();
	lua_pushnumber(L, deadZone);
	return 1;
}

// FUNCTION: FLATOUT 0x00464980
// name: script - registered in table "Input" by 0x461690
int SetDeadZone(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	int deadZone = LuaValue(L, 2).ToInt();
	g_controllerManager->m_controllers[controller]->SetDeadZone(deadZone);
	return 0;
}

// FUNCTION: FLATOUT 0x004649d0
// name: script - registered in the table "Input" by 0x461740
int LoadActionMap(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	g_controllerManager->m_controllers[controller]->LoadActionMap();
	return 0;
}

// FUNCTION: FLATOUT 0x00464a10
// name: script - registered in the table "Input" by 0x461740
int SaveActionMap(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	g_controllerManager->m_controllers[controller]->SaveActionMap();
	return 0;
}

// FUNCTION: FLATOUT 0x00464a40
// name: string - "ResetActionMap" 0x661790 is passed to Lua together with this function in 0x461690
int ResetActionMap(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	g_controllerManager->m_controllers[controller]->ResetActionMap();
	return 0;
}

// FUNCTION: FLATOUT 0x00464a70
// name: script - registered in table 0x659a80
static int SetVibration(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	if (lua_toboolean(L, 2))
		g_controllerManager->m_controllers[(*gui)->m_lastActiveController - 1]->SetVibration();
	return 0;
}

// FUNCTION: FLATOUT 0x00464ae0
// name: script - registered in table 0x659a80
static int SetControllerLayout(lua_State *L)
{
	CheckObject<GUI>(L, 1);
	int layout = (int)(unsigned int)luaL_checknumber(L, 2);
	g_settings.m_controller->m_layout = layout;
	for (unsigned int i = 0; i < g_controllerManager->m_numControllers; i++)
	{
		if (g_controllerManager->m_controllers[i])
			g_controllerManager->m_controllers[i]->SetLayout(layout);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00464b80
// name: script - registered in table 0x659a80
static int CheckControllerDisconnect(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->m_checkDisconnect = (unsigned int)luaL_checknumber(L, 2) != 0;
	return 0;
}

// FUNCTION: FLATOUT 0x00464dc0
// name: script - registered in table 0x659a80
static int ShowMusicInfo(lua_State *L)
{
	GUI *gui = *CheckObject<GUI>(L, 1);
	if (!gui->m_showMusicInfo && !gui->m_unk230)
	{
		gui->m_showMusicInfo = 1;
		gui->m_musicInfoTime = (unsigned int)(gui->m_unk18 * 1000.0f);
	}
	return 0;
}

// Incomplete: the retail table has 29 entries, the others are not written yet.
const luaL_reg g_guiFunctions[] =
{
	{ "InitMenuLoop", InitMenuLoop },
	{ "DeinitMenuLoop", DeinitMenuLoop },
	{ "ResetMenuTimer", ResetMenuTimer },
	{ "MenuLoop", MenuLoop },
	{ "MenuLoopIngame", MenuLoopIngame },
	{ "LoadResources", LoadResources },
	{ "FreeResources", FreeResources },
	{ "GetTime", GetTime },
	{ "SetRenderScene", SetRenderScene },
	{ "LoadBackground", LoadBackground },
	{ "GetMenuController", GetMenuController },
	{ "UploadTextures", UploadTextures },
	{ "BackgroundVisible", BackgroundVisible },
	{ "SetRaceController", SetRaceController },
	{ "ConfirmationDialog", ConfirmationDialog },
	{ "MessageDialog", MessageDialog },
	{ "InMessageDialog", InMessageDialog },
	{ "GetActiveControllers", GetActiveControllers },
	{ "GetLastActiveController", GetLastActiveController },
	{ "ResetAllowedControllers", ResetAllowedControllers },
	{ "SetControllerAllowed", SetControllerAllowed },
	{ "PlayCredits", PlayCredits },
	{ "PlayVideo", PlayVideo },
	{ "ShowMusicInfo", ShowMusicInfo },
	{ "IsVideoPlaying", IsVideoPlaying },
	{ "SetVibration", SetVibration },
	{ "SetControllerLayout", SetControllerLayout },
	{ "CheckControllerDisconnect", CheckControllerDisconnect },
	{ NULL, NULL }
};
