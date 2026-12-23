// Script functions of the MenuScene object.
// File name: string - class name "MenuScene" 0x661eb8.
#include "MenuScene.h"
#include "Bfs.h"
#include "Camera.h"
#include "GUI.h"
#include "LoadingScreen.h"
#include "LuaObject.h"
#include "LuaTable.h"
#include "NodeTree.h"
#include "ParticleSystem.h"
#include "RenderDevice.h"
#include "SceneRenderer.h"
#include "ScriptHost.h"
#include "Setup.h"
#include "Texture.h"
#include "TrackObject.h"
#include "Window.h"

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
	m_newTargetMatrix.Reset();
	m_renderer = NULL;
	m_world = NULL;
	m_coordinateMode = 0;
	m_carSkin = 1;
}

// FUNCTION: FLATOUT 0x00465290
// name: inferred - destructor
MenuScene::~MenuScene()
{
	if (m_scene)
	{
		delete m_scene;
		m_scene = NULL;
	}
	if (m_world)
	{
		delete m_world;
		m_world = NULL;
	}
}

// FUNCTION: FLATOUT 0x00465320
// name: inferred - makes the scene and loads the menu track, called by 0x462150
void MenuScene::Load(GUI *gui, LoadingScreen *loadingScreen)
{
	m_gui = gui;
	m_loaded = 0;
	m_carNumber = -1;
	m_unk2170[0] = 0;
	SceneRenderer *renderer = new SceneRenderer;
	m_renderer = renderer;
	m_scene = new Scene;
	CameraView *camera = new CameraView;
	m_camera = camera;
	m_particles = new ExhaustParticleSystem;
	m_smoke = 0;
	renderer->SetNumViewports(1);
	camera->m_matrix.SetIdentity();
	camera->m_worldMatrix.SetIdentity();
	m_spline.SetNumPoints(3);
	m_newSpline.SetNumPoints(3);
	m_unk1EEC = 0;
	m_setPositionOffset = 0;
	m_setTargetOffset = 0;
	m_setCameraTarget = 0;
	m_coordinateMode = 0;
	m_setCoordinateMode = 0;
	m_unk210C = 0;
	m_unk2170[1] = 0;
	m_cameraFov = 77.4f * 0.017453292f;
	m_cameraTargetOffset.Clear();
	m_cameraPositionOffset = Vector3(1.0f, 1.0f, 1.0f);
	m_setSmoke = 0;
	m_resetCar = 0;
	CameraView *view = m_camera;
	view->m_nearClipping = 1.0f;
	view->m_farClipping = 500.0f;
	view->m_fov = m_cameraFov;
	m_targetMatrix.SetIdentity();
	if (!m_world)
		m_world = new PhysicsWorld;

	Scene *scene = m_scene;
	g_scene = scene;
	scene->m_makeMaterial = MakeMenuMaterial;
	scene->m_makeMaterialObject = NULL;
	scene->SetFolders("data/Tracks/Menu/", "data/Tracks/Menu/Menu1/", "data/Tracks/Menu/Menu1/A/");
	scene->Load("data/Tracks/Menu/Menu1/A/data/stage1.ini", "data/global/dynamics/surfaces.bed", "data/global/dynamics/tiredynamics.bed", 1, 0,
		loadingScreen, 0.2f, 1);
	scene->LoadObjects("stage1", "data/global/dynamics/dynamic_objects.bed", 0.5f, 2, loadingScreen);
	loadingScreen->AddProgress(0.1f);
	scene->Unk4bc860();
	loadingScreen->AddProgress(0.1f);
	scene->m_physics = m_world;
	if (scene->m_objects)
		m_world->m_matrix = scene->m_objects->m_unk60;

	TextureManager *textures = g_textureManager;
	TextureManager::SetDirectory("data/cars/shared");
	TextureManager::SetSharedDirectory("data/cars/shared");
	textures->Load("common.tga", 2, 0x20);
	textures->Load("interior.tga", 2, 0x20);
	textures->Load("lights.tga", 2, 0x20);
	textures->Load("tire_01.tga", 2, 0x20);
	textures->Load("tire_02.tga", 2, 0x20);
	textures->Load("tire_03.tga", 2, 0x20);
	textures->Load("tire_04.tga", 2, 0x20);
	textures->Load("windows.tga", 2, 0x20);
	g_textureDirectory[0] = '\0';
	g_sharedTextureDirectory[0] = '\0';
	textures->Load("data/cars/car_1/dashboard.tga", 2, 0x24);
	textures->Load("data/cars/car_2/dashboard.tga", 2, 0x24);
	textures->Load("data/cars/car_3/dashboard.tga", 2, 0x24);
	textures->Load("data/cars/car_4/dashboard.tga", 2, 0x24);
	textures->Load("data/cars/car_5/dashboard.tga", 2, 0x24);
	textures->Load("data/cars/car_6/dashboard.tga", 2, 0x24);
	textures->Load("data/cars/car_7/dashboard.tga", 2, 0x24);
	textures->Load("data/cars/car_8/dashboard.tga", 2, 0x24);
	textures->Load("data/cars/car_9/dashboard.tga", 2, 0x24);
	textures->Load("data/cars/car_10/dashboard.tga", 2, 0x24);
	textures->Load("data/cars/car_11/dashboard.tga", 2, 0x24);
	textures->Load("data/cars/car_12/dashboard.tga", 2, 0x24);
	textures->Load("data/cars/car_13/dashboard.tga", 2, 0x24);
	textures->Load("data/cars/car_14/dashboard.tga", 2, 0x24);
	textures->Load("data/cars/car_15/dashboard.tga", 2, 0x24);
	textures->Load("data/cars/car_16/dashboard.tga", 2, 0x24);
	loadingScreen->AddProgress(0.1f);
	loadingScreen->EndPart();

	renderer = m_renderer;
	scene = m_scene;
	renderer->SetScene(scene);
	renderer->m_unk198 = 1;
	m_particles->SetColor(g_scene->m_unkD60);
	float width;
	float height;
	g_renderDevice->GetAspectRatio(&width, &height);
	g_displayAdapter->SetState(1, 3);
	view = m_camera;
	view->m_farClipping = scene->m_unkDD4;
	view->m_volume.SetPerspective(view->m_fov, height / width, view->m_nearClipping, view->m_farClipping);
	g_displayAdapter->SetProjection(view->m_volume);
	m_unk1EE4 = 0;
	m_loaded = 1;
	m_car.Init();
	m_fadeSpeed = 0.0f;
	m_unk1EDC = 0.0f;
}

// FUNCTION: FLATOUT 0x00465910
// name: inferred - the opposite of Load, called by 0x462010
void MenuScene::Unload()
{
	g_textureManager->ReleaseGroup(1);
	g_textureManager->ReleaseGroup(2);
	if (g_scene->m_objects)
		g_scene->m_objects->Hide(&g_scene->m_nodes, m_world);
	if (m_scene)
	{
		delete m_scene;
		m_scene = NULL;
	}
	if (m_camera)
	{
		delete m_camera;
		m_camera = NULL;
	}
	if (m_renderer)
	{
		delete m_renderer;
		m_renderer = NULL;
	}
	if (m_world)
	{
		delete m_world;
		m_world = NULL;
	}
	ExhaustParticleSystem *particles = m_particles;
	g_particleRenderer.Remove(particles);
	if (particles)
	{
		delete particles;
		m_particles = NULL;
	}
	lua_State *L = g_scriptHost->m_lua->m_state;
	m_renderer = NULL;
	m_world = NULL;
	m_loaded = 0;
	if (s_className)
	{
		UnregisterLuaClass(L, s_className);
		lua_pushstring(L, s_className);
		lua_pushnil(L);
		lua_rawset(L, LUA_GLOBALSINDEX);
		s_className = NULL;
	}
	while (g_bfsManager && g_bfsManager->m_requests.GetCount())
		g_bfsManager->UpdateRequests();
	m_car.Clear();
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
