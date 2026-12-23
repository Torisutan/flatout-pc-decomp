// Script functions of the GUI object.
// File name: string - class name "GUI" 0x66195c.
#include "LuaScript.h"
#include "GUI.h"

const char *GUI::s_className;
unsigned __int64 Timer::s_frequency;

// FUNCTION: FLATOUT 0x004620f0
// name: inferred - only called by the script function of this name
void GUI::ResetMenuTimer()
{
	m_timer.Reset();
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

// FUNCTION: FLATOUT 0x00463a30
// name: script - registered in table 0x659a80
static int ResetMenuTimer(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->ResetMenuTimer();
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
	GUI *gui = *CheckObject<GUI>(L, 1);
	gui->SetRenderScene((unsigned int)luaL_checknumber(L, 2) != 0);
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

// FUNCTION: FLATOUT 0x00464480
// name: script - registered in table 0x659a80
static int IsVideoPlaying(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	lua_pushboolean(L, (*gui)->m_videoPlaying);
	return 1;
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
	{ "ResetMenuTimer", ResetMenuTimer },
	{ "GetTime", GetTime },
	{ "SetRenderScene", SetRenderScene },
	{ "GetMenuController", GetMenuController },
	{ "BackgroundVisible", BackgroundVisible },
	{ "SetRaceController", SetRaceController },
	{ "InMessageDialog", InMessageDialog },
	{ "GetActiveControllers", GetActiveControllers },
	{ "GetLastActiveController", GetLastActiveController },
	{ "ResetAllowedControllers", ResetAllowedControllers },
	{ "SetControllerAllowed", SetControllerAllowed },
	{ "ShowMusicInfo", ShowMusicInfo },
	{ "IsVideoPlaying", IsVideoPlaying },
	{ "CheckControllerDisconnect", CheckControllerDisconnect },
	{ NULL, NULL }
};
