// Script functions of the MenuScene object.
// File name: string - class name "MenuScene" 0x661eb8.
#include "MenuScene.h"
#include "GUI.h"
#include "LuaObject.h"
#include "LuaTable.h"

const char *MenuScene::s_className;

// FUNCTION: FLATOUT 0x00464f90
// name: inferred - registers the class "MenuScene" 0x661eb8 and its two constants
void MenuScene::Register(lua_State *L)
{
	RegisterObject(L, "MenuScene");
	AddClassFunctions(L, s_className, g_menuSceneFunctions);
	lua_pushnumber(L, 0);
	lua_setglobal(L, "CAMERARELATIVE");
	lua_pushnumber(L, 1);
	lua_setglobal(L, "CAMERAWORLD");
}

// FUNCTION: FLATOUT 0x00465040
// name: inferred - constructor, called by 0x461740
MenuScene::MenuScene()
{
	m_scene = NULL;
	m_particles = NULL;
	m_smoke = 0;
	m_loaded = 0;
	m_unk1EE4 = 0;
	m_fading = 0;
	m_fade = 1.0f;
	m_cameraTargetOffset.Clear();
	m_cameraPositionOffset = Vector3(1.0f, 1.0f, 1.0f);
	m_newCarMatrix.SetIdentity();
	m_targetMatrix.SetIdentity();
	m_newTargetMatrix.SetPosition(Vector3(0.0f, 0.0f, 0.0f));
	m_renderer = NULL;
	m_world = NULL;
	m_coordinateMode = 0;
	m_carSkin = 1;
}

// FUNCTION: FLATOUT 0x00466620
// name: inferred - body of the script function LoadCar 0x4671d0
void MenuScene::LoadCar(int car, int skin)
{
	if (car == m_carNumber && m_carSkin == skin)
		return;
	if (car == m_carNumber && m_carSkin != skin)
	{
		if (m_car.m_state == MENUCAR_READY)
		{
			m_car.SetSkin(skin);
			m_carSkin = skin;
		}
		return;
	}
	GUI *gui = m_gui;
	gui->m_background.Clear();
	gui->m_fadeOnRequested = 0;
	m_car.Load(car, skin);
	StartFadeOff();
	m_carNumber = car;
	m_carSkin = skin;
}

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

// FUNCTION: FLATOUT 0x004668e0
// name: script - registered in table 0x659b70
static int GetCameraPositionOffset(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	const Vector3 &offset = scene->m_cameraPositionOffset;
	lua_newtable(L);
	int table = lua_gettop(L);
	lua_pushnumber(L, offset.x);
	lua_rawseti(L, table, 1);
	lua_pushnumber(L, offset.y);
	lua_rawseti(L, table, 2);
	lua_pushnumber(L, offset.z);
	lua_rawseti(L, table, 3);
	return 1;
}

// FUNCTION: FLATOUT 0x00466980
// name: script - registered in table 0x659b70
static int SetCameraPositionOffset(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	LuaStackGuard guard(L);
	Vector3 offset;
	if (lua_gettop(L) == 4)
	{
		offset.x = lua_tonumber(L, 2);
		offset.y = lua_tonumber(L, 3);
		offset.z = lua_tonumber(L, 4);
	}
	else
		offset = LuaValue(L, 2).ToVector3();
	scene->m_newPositionOffset = offset;
	scene->m_setPositionOffset = 1;
	return 0;
}

// FUNCTION: FLATOUT 0x00466a70
// name: script - registered in table 0x659b70
static int GetCameraTargetOffset(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	const Vector3 &offset = scene->m_cameraTargetOffset;
	lua_newtable(L);
	int table = lua_gettop(L);
	lua_pushnumber(L, offset.x);
	lua_rawseti(L, table, 1);
	lua_pushnumber(L, offset.y);
	lua_rawseti(L, table, 2);
	lua_pushnumber(L, offset.z);
	lua_rawseti(L, table, 3);
	return 1;
}

// FUNCTION: FLATOUT 0x00466b10
// name: script - registered in table 0x659b70
static int SetCameraTargetOffset(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	LuaStackGuard guard(L);
	Vector3 offset;
	if (lua_gettop(L) == 4)
	{
		offset.x = lua_tonumber(L, 2);
		offset.y = lua_tonumber(L, 3);
		offset.z = lua_tonumber(L, 4);
	}
	else
		offset = LuaValue(L, 2).ToVector3();
	scene->m_newTargetOffset = offset;
	scene->m_setTargetOffset = 1;
	return 0;
}

// FUNCTION: FLATOUT 0x00466c00
// name: script - registered in table 0x659b70
static int MoveCameraTargetOffset(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	LuaStackGuard guard(L);
	Vector3 offset;
	if (lua_gettop(L) == 4)
	{
		offset.x = lua_tonumber(L, 2);
		offset.y = lua_tonumber(L, 3);
		offset.z = lua_tonumber(L, 4);
	}
	else
		offset = LuaValue(L, 2).ToVector3();
	if (scene->m_coordinateMode != 1)
	{
		scene->m_moveTargetOffset = 1;
		scene->m_unk210C = 0;
	}
	else
		scene->m_unk210C = 1;
	scene->m_moveOffsetStart = scene->m_cameraTargetOffset;
	scene->m_moveOffsetEnd = offset;
	scene->m_moveOffsetTime = 0.0f;
	return 0;
}

// FUNCTION: FLATOUT 0x00466d30
// name: script - registered in table 0x659b70
static int SetCameraTarget(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	int top = lua_gettop(L);
	Matrix matrix;
	matrix.SetIdentity();
	Vector3 position;
	if (lua_gettop(L) == 4)
	{
		position.x = lua_tonumber(L, 2);
		position.y = lua_tonumber(L, 3);
		position.z = lua_tonumber(L, 4);
	}
	else
	{
		position = LuaValue(L, 2).ToVector3();
		matrix.m[0][0] = LuaValue(L, 3)["x"][1].ToFloat();
		matrix.m[0][1] = LuaValue(L, 3)["x"][2].ToFloat();
		matrix.m[0][2] = LuaValue(L, 3)["x"][3].ToFloat();
		matrix.m[1][0] = LuaValue(L, 3)["y"][1].ToFloat();
		matrix.m[1][1] = LuaValue(L, 3)["y"][2].ToFloat();
		matrix.m[1][2] = LuaValue(L, 3)["y"][3].ToFloat();
		matrix.m[2][0] = LuaValue(L, 3)["z"][1].ToFloat();
		matrix.m[2][1] = LuaValue(L, 3)["z"][2].ToFloat();
		matrix.m[2][2] = LuaValue(L, 3)["z"][3].ToFloat();
	}
	scene->m_setCameraTarget = 1;
	scene->m_newTargetPosition = position;
	scene->m_newTargetMatrix = matrix;
	scene->m_newTargetMatrix.SetPosition(position);
	lua_settop(L, top);
	return 0;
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

// FUNCTION: FLATOUT 0x004671d0
// name: script - registered in table 0x659b70
static int LoadCar(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	int skin = 1;
	if (lua_isnumber(L, 3))
		skin = (int)(unsigned int)luaL_checknumber(L, 3);
	scene->LoadCar((int)(unsigned int)luaL_checknumber(L, 2), skin);
	return 0;
}

// FUNCTION: FLATOUT 0x00467260
// name: script - registered in table 0x659b70
static int ResetCar(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	int top = lua_gettop(L);
	Vector3 position;
	position.x = LuaValue(L, 2)[1].ToFloat();
	position.y = LuaValue(L, 2)[2].ToFloat();
	position.z = LuaValue(L, 2)[3].ToFloat();
	Matrix matrix;
	matrix.SetIdentity();
	matrix.m[0][0] = LuaValue(L, 3)["x"][1].ToFloat();
	matrix.m[0][1] = LuaValue(L, 3)["x"][2].ToFloat();
	matrix.m[0][2] = LuaValue(L, 3)["x"][3].ToFloat();
	matrix.m[1][0] = LuaValue(L, 3)["y"][1].ToFloat();
	matrix.m[1][1] = LuaValue(L, 3)["y"][2].ToFloat();
	matrix.m[1][2] = LuaValue(L, 3)["y"][3].ToFloat();
	matrix.m[2][0] = LuaValue(L, 3)["z"][1].ToFloat();
	matrix.m[2][1] = LuaValue(L, 3)["z"][2].ToFloat();
	matrix.m[2][2] = LuaValue(L, 3)["z"][3].ToFloat();
	scene->m_resetCar = 1;
	scene->m_newCarPosition = position;
	scene->m_newCarMatrix = matrix;
	scene->m_newCarMatrix.SetPosition(position);
	lua_settop(L, top);
	return 0;
}

// FUNCTION: FLATOUT 0x00467580
// name: script - registered in table 0x659b70
static int SetCarSkin(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	int skin = (int)(unsigned int)luaL_checknumber(L, 2);
	if (scene->m_carSkin != skin && !scene->m_car.m_state)
	{
		scene->m_car.SetSkin(skin);
		scene->m_carSkin = skin;
	}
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

// FUNCTION: FLATOUT 0x004676d0
// name: script - registered in table 0x659b70
static int StartSmoke(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	if (!scene->m_smoke)
	{
		scene->m_setSmoke = 1;
		scene->m_newSmoke = 1;
		scene->m_smokePosition = LuaValue(L, 2).ToVector3();
	}
	return 0;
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

// FUNCTION: FLATOUT 0x004677d0
// name: script - registered in table 0x659b70
static int SetCameraSplinePoint(lua_State *L)
{
	MenuScene *scene = *CheckObject<MenuScene>(L, 1);
	int point = (unsigned int)luaL_checknumber(L, 2);
	Vector3 position = LuaValue(L, 3).ToVector3();
	scene->SetSplinePoint(point, position);
	return 0;
}

// FUNCTION: FLATOUT 0x00467880
// name: script - registered in table 0x659b70
static int GetCameraSplinePoint(lua_State *L)
{
	MenuScene **scene = CheckObject<MenuScene>(L, 1);
	float position = luaL_checknumber(L, 2);
	Vector3 point = (*scene)->m_spline.GetPoint(position);
	lua_newtable(L);
	int table = lua_gettop(L);
	lua_pushnumber(L, point.x);
	lua_rawseti(L, table, 1);
	lua_pushnumber(L, point.y);
	lua_rawseti(L, table, 2);
	lua_pushnumber(L, point.z);
	lua_rawseti(L, table, 3);
	return 1;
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
	{ "SetCameraSplinePoint", SetCameraSplinePoint },
	{ "GetCameraSplinePoint", GetCameraSplinePoint },
	{ "GetCameraPositionOffset", GetCameraPositionOffset },
	{ "SetCameraPositionOffset", SetCameraPositionOffset },
	{ "SetCameraTarget", SetCameraTarget },
	{ "MoveCameraTargetOffset", MoveCameraTargetOffset },
	{ "GetCameraTargetOffset", GetCameraTargetOffset },
	{ "SetCameraTargetOffset", SetCameraTargetOffset },
	{ "GetCameraFov", GetCameraFov },
	{ "SetCameraFov", SetCameraFov },
	{ "MoveCameraFov", MoveCameraFov },
	{ "LoadCar", LoadCar },
	{ "ResetCar", ResetCar },
	{ "SetCarSkin", SetCarSkin },
	{ "SetCameraCoordinateMode", SetCameraCoordinateMode },
	{ "GetCameraCoordinateMode", GetCameraCoordinateMode },
	{ "StartSmoke", StartSmoke },
	{ "StopSmoke", StopSmoke },
	{ "ResetFadeOn", ResetFadeOn },
	{ "ResetFadeOff", ResetFadeOff },
	{ NULL, NULL }
};
