// Script functions of the MenuScene object.
// File name: string - class name "MenuScene" 0x661eb8.
#include "MenuScene.h"

const char *MenuScene::s_className;

// FUNCTION: FLATOUT 0x004666f0
// name: inferred - inlined in the script function FadeOff
void MenuScene::StartFadeOff()
{
	m_fadeOnRequested = 0;
	m_fadeStart = m_fade;
	m_fadeTarget = 1.0f;
	m_fadeSpeed = m_fade * 0.3f;
	m_fading = 1;
}

// FUNCTION: FLATOUT 0x00466730
// name: inferred - the opposite of StartFadeOff, fades to 0
void MenuScene::StartFadeOn()
{
	m_fadeStart = m_fade;
	m_fadeTarget = 0.0f;
	m_fadeSpeed = (1.0f - m_fade) * 0.3f;
	m_fading = 1;
}

// FUNCTION: FLATOUT 0x00466760
// name: script - registered in table 0x659b70
static int FadeOff(lua_State *L)
{
	MenuScene **scene = CheckObject<MenuScene>(L, 1);
	(*scene)->StartFadeOff();
	return 0;
}

// FUNCTION: FLATOUT 0x004667e0
// name: script - registered in table 0x659b70
static int FadeOn(lua_State *L)
{
	MenuScene **scene = CheckObject<MenuScene>(L, 1);
	(*scene)->m_fadeOnRequested = 1;
	return 0;
}

// FUNCTION: FLATOUT 0x00466830
// name: script - registered in table 0x659b70
static int IsLoaded(lua_State *L)
{
	MenuScene **scene = CheckObject<MenuScene>(L, 1);
	lua_pushboolean(L, (*scene)->m_loaded);
	return 1;
}

// FUNCTION: FLATOUT 0x00466890
// name: script - registered in table 0x659b70
static int IsFading(lua_State *L)
{
	MenuScene **scene = CheckObject<MenuScene>(L, 1);
	lua_pushboolean(L, (*scene)->m_fading);
	return 1;
}

// FUNCTION: FLATOUT 0x00467080
// name: script - registered in table 0x659b70
static int GetCameraFov(lua_State *L)
{
	MenuScene **scene = CheckObject<MenuScene>(L, 1);
	lua_pushnumber(L, (*scene)->m_cameraFov * (180.0f / 3.1415927f));
	return 1;
}

// FUNCTION: FLATOUT 0x004670e0
// name: script - registered in table 0x659b70
static int SetCameraFov(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	scene->m_newCameraFov = luaL_checknumber(L, 2) * 0.017453292f;
	scene->m_setCameraFov = 1;
	return 0;
}

// FUNCTION: FLATOUT 0x00467150
// name: script - registered in table 0x659b70
static int MoveCameraFov(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	scene->m_moveCameraFov = 1;
	scene->m_moveFovStart = scene->m_cameraFov;
	scene->m_moveFovEnd = luaL_checknumber(L, 2) * 0.017453292f;
	scene->m_moveFovTime = 0.0f;
	return 0;
}

// FUNCTION: FLATOUT 0x00467600
// name: script - registered in table 0x659b70
static int SetCameraCoordinateMode(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	scene->m_newCoordinateMode = (unsigned int)luaL_checknumber(L, 2);
	scene->m_setCoordinateMode = 1;
	return 0;
}

// FUNCTION: FLATOUT 0x00467670
// name: script - registered in table 0x659b70
static int GetCameraCoordinateMode(lua_State *L)
{
	MenuScene **scene = CheckObject<MenuScene>(L, 1);
	lua_pushnumber(L, (lua_Number)(*scene)->m_coordinateMode);
	return 1;
}

// FUNCTION: FLATOUT 0x00467770
// name: script - registered in table 0x659b70
static int StopSmoke(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	if (scene->m_smoke)
	{
		scene->m_setSmoke = 1;
		scene->m_newSmoke = 0;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00467940
// name: script - registered in table 0x659b70
static int ResetFadeOn(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	scene->m_fade = 0.0f;
	scene->m_fadeTarget = 0.0f;
	scene->m_fadeSpeed = 0.0f;
	scene->m_fading = 0;
	return 0;
}

// FUNCTION: FLATOUT 0x004679a0
// name: script - registered in table 0x659b70
static int ResetFadeOff(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	scene->m_fade = 1.0f;
	scene->m_fadeTarget = 1.0f;
	scene->m_fadeSpeed = 0.0f;
	scene->m_fading = 0;
	return 0;
}

// Incomplete: the retail table has 25 entries, the others are not written yet.
const luaL_reg g_menuSceneFunctions[] =
{
	{ "FadeOn", FadeOn },
	{ "StartFadeOn", FadeOn },
	{ "FadeOff", FadeOff },
	{ "IsLoaded", IsLoaded },
	{ "IsFading", IsFading },
	{ "GetCameraFov", GetCameraFov },
	{ "SetCameraFov", SetCameraFov },
	{ "MoveCameraFov", MoveCameraFov },
	{ "SetCameraCoordinateMode", SetCameraCoordinateMode },
	{ "GetCameraCoordinateMode", GetCameraCoordinateMode },
	{ "StopSmoke", StopSmoke },
	{ "ResetFadeOn", ResetFadeOn },
	{ "ResetFadeOff", ResetFadeOff },
	{ NULL, NULL }
};
