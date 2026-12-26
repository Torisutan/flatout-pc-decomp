// Scene behind the menu with a car, a camera and smoke.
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
#include "VectorTools.h"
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
	m_unk2170 = 0;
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
	m_carNode = NULL;
	m_cameraFov = 77.4f * 0.017453292f;
	m_cameraTargetOffset.Clear();
	m_cameraPositionOffset = Vector3(1.0f, 1.0f, 1.0f);
	m_setSmoke = 0;
	m_resetCar = 0;
	CameraView *view = m_camera;
	view->m_nearClipping = 1.0f;
	view->m_farClipping = 500.0f;
	view->m_fov = 77.4f * 0.017453292f;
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
	scene->LoadPlants();
	loadingScreen->AddProgress(0.1f);
	scene->m_physics = m_world;
	if (scene->m_objects)
		m_world->SetMatrix(scene->m_objects->m_unk60);

	TextureManager *textures = GetTextureManager();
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
	m_fadeTime = 0.0f;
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
	while (HasBfsRequests())
		g_bfsManager->UpdateRequests();
	m_car.Clear();
}

// FUNCTION: FLATOUT 0x00465a50
// name: inferred - takes over what the scripts have set while the picture is black, then moves the car, the fade and the camera.
// Stays open: the exe has the products of vectors and matrices in inline assembly.
void MenuScene::Update(float frameTime)
{
	if (m_fading)
		m_fadeTime += frameTime;
	if (m_fadeOnRequested)
		m_unk1EDC += frameTime;
	if (m_setSmoke && m_fade == 1.0f)
	{
		m_smoke = m_newSmoke;
		m_setSmoke = 0;
		if (m_smoke)
			g_particleRenderer.Add(m_particles);
		else
			g_particleRenderer.Remove(m_particles);
	}
	if (m_setCameraTarget && m_fade == 1.0f)
	{
		m_targetPosition = m_newTargetPosition;
		m_targetMatrix = m_newTargetMatrix;
		m_setCameraTarget = 0;
	}
	if (m_moveTargetOffset && m_fade == 1.0f)
	{
		m_moveTargetOffset = 0;
		if (m_coordinateMode == 0)
		{
			m_cameraTargetOffset = m_moveOffsetEnd;
			m_unk210C = 0;
		}
		else
			m_unk210C = 1;
	}
	if (m_unk210C)
	{
		m_moveOffsetTime += frameTime;
		float part = m_moveOffsetTime * 2.5f;
		if (part >= 1.0f)
		{
			m_cameraTargetOffset = m_moveOffsetEnd;
			m_unk210C = 0;
		}
		else
			m_cameraTargetOffset = (m_moveOffsetEnd - m_moveOffsetStart) * part + m_moveOffsetStart;
	}
	if (m_setCameraFov && m_fade == 1.0f)
	{
		m_cameraFov = m_newCameraFov;
		m_setCameraFov = 0;
		m_moveCameraFov = 0;
	}
	if (m_moveCameraFov)
	{
		m_moveFovTime += frameTime;
		float part = m_moveOffsetTime * 2.5f;	// the exe reads the time of the other movement here
		if (part >= 1.0f)
		{
			m_cameraFov = m_moveFovEnd;
			m_moveCameraFov = 0;
		}
		else
			m_cameraFov = (m_moveFovEnd - m_moveFovStart) * part + m_moveFovStart;
	}
	if (m_setCoordinateMode && m_fade == 1.0f)
	{
		m_coordinateMode = m_newCoordinateMode;
		m_setCoordinateMode = 0;
	}
	if (m_unk1EEC && m_fade == 1.0f)
	{
		m_spline.SetPoint(0, m_newSpline.m_points[0]);
		m_spline.SetPoint(1, m_newSpline.m_points[1]);
		m_spline.SetPoint(2, m_newSpline.m_points[2]);
		m_unk1EEC = 0;
	}
	if (m_setPositionOffset && m_fade == 1.0f)
	{
		m_cameraPositionOffset = m_newPositionOffset;
		m_setPositionOffset = 0;
	}
	if (m_setTargetOffset && m_fade == 1.0f)
	{
		m_cameraTargetOffset = m_newTargetOffset;
		m_setTargetOffset = 0;
	}
	if (m_resetCar && m_fade > 0.9f && m_car.m_state == MENUCAR_READY && m_carNode)
	{
		m_resetCar = 0;
		m_carNode->m_matrix = m_newCarMatrix;
		m_carNode->m_matrix.SetPosition(m_newCarPosition);
		m_carNode->UpdateTree();
	}
	if (!m_loaded)
		return;

	if (m_coordinateMode == 0)
		m_cameraPositionOffset = m_spline.GetPoint((cosf(m_gui->m_unk18 * 0.31415927f - 1.5707964f) + 1.0f) * 0.5f);
	m_car.Update();
	if (m_car.m_state == MENUCAR_LOADED && m_fade > 0.9f && !m_unk10)
	{
		if (m_carNode)
			m_scene->m_nodes.Remove(m_carNode);
		ObjectNode *node = m_car.GetNode();
		m_carNode = node;
		m_scene->m_nodes.m_list.Add(node, -1.0f);
		node->m_matrix = m_newCarMatrix;
		node->m_matrix.SetPosition(m_newCarPosition);
		node->UpdateTree();
		m_fadeOnRequested = 1;
		m_unk1EDC = 0.0f;
	}
	if (m_fadeOnRequested && m_gui->m_fading && m_gui->m_backgroundVisible)
		m_unk1EDC = 0.0f;
	if (m_fadeOnRequested && m_fade == 1.0f && !m_unk10 && !m_gui->m_fading && m_car.m_state == MENUCAR_READY)
	{
		StartFadeOn();
		m_fadeOnRequested = 0;
	}
	if (m_fading)
	{
		float part = m_fadeTime * 3.3333333f;
		if (part >= 1.0f)
		{
			m_fade = m_fadeTarget;
			m_fading = 0;
		}
		else
			m_fade = (m_fadeTarget - m_fadeStart) * part + m_fadeStart;
	}

	Vector3 &right = *(Vector3 *)m_camera->m_matrix.m[0];
	Vector3 &up = *(Vector3 *)m_camera->m_matrix.m[1];
	Vector3 &front = *(Vector3 *)m_camera->m_matrix.m[2];
	Vector3 position = m_cameraPositionOffset;
	Vector3 target;
	float height = 0.999f;
	float side = sqrtf((1.0f - height * height) * 0.5f);	// evidence: the exe has the number under the root as a double, 0.00099948713827124891
	Vector3 above(side, height, side);
	if (m_coordinateMode == 0)
	{
		position = m_spline.GetPoint((cosf(m_gui->m_unk18 * 0.31415927f - 1.5707964f) + 1.0f) * 0.5f);
		TransformPoint(*(Vector3 *)m_camera->m_matrix.m[3], position, m_targetMatrix);
		TransformPoint(target, m_cameraTargetOffset, m_targetMatrix);
	}
	else
	{
		m_camera->m_matrix.SetPosition(position);
		target = m_cameraTargetOffset;
	}
	front.SetDifference(target, *(const Vector3 *)m_camera->m_matrix.m[3]);
	float square = front.LengthSquared();
	if (square > 0.0f)
	{
		front *= 1.0f / sqrtf(square);
		SetCross(right, above, front);
		Normalize(right);
		SetCross(up, front, right);
	}
	else if (m_coordinateMode == 0)
	{
		TransformPoint(target, position, m_targetMatrix);
		m_camera->m_matrix.Reset();
		m_camera->m_matrix.SetPosition(target);
	}
	else
	{
		m_camera->m_matrix.SetIdentity();
		m_camera->m_matrix.SetPosition(position);
	}
}

// FUNCTION: FLATOUT 0x00466430
// name: inferred - the scene with the smoke of the car, and the fade over it
void MenuScene::Draw()
{
	if (m_loaded)
	{
		float width, height;
		g_renderDevice->GetAspectRatio(&width, &height);
		m_camera->m_fov = m_cameraFov;
		m_camera->m_volume.SetPerspective(m_camera->m_fov, height / width, m_camera->m_nearClipping, m_camera->m_farClipping);
		g_displayAdapter->SetProjection(m_camera->m_volume);
		if (m_smoke)
		{
			m_particles->AddFire(NULL, m_smokePosition, m_smokePosition, 0.35f, 1.0f);
			g_particleRenderer.Update(5);
			for (ParticleSystem **system = g_particleRenderer.m_unk4.Begin(); system != g_particleRenderer.m_unk4.End(); system++)
				(*system)->UpdateBounds();
		}
		g_scene->m_nodes.FreeFlaggedNodes();
		m_camera->UpdateTree();
		m_renderer->Draw(&m_camera);
		g_displayAdapter->ResetWorldMatrix();
		g_displayAdapter->Flush(3);
	}
	Color color(0, 0, 0, (int)(m_fade * 255.0f));
	g_displayAdapter->Unk40();
	Quad quad;
	quad.m_color = color;
	quad.m_left = 0.0f;
	quad.m_top = 0.0f;
	quad.m_right = (float)g_displayAdapter->m_width;
	quad.m_bottom = (float)g_displayAdapter->m_height;
	quad.m_sourceLeft = 0.0f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 1.0f;
	quad.m_sourceBottom = 1.0f;
	g_displayAdapter->SetMaterial(g_windowManager->m_emptyMaterial);
	g_displayAdapter->DrawQuad(quad);
	g_displayAdapter->Unk44();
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
	m_fadeTime = m_fade * 0.3f;
	m_fading = 1;
}

// FUNCTION: FLATOUT 0x00466730
// name: inferred - the opposite of StartFadeOff, fades to 0
void MenuScene::StartFadeOn()
{
	m_fadeStart = m_fade;
	m_fadeTarget = 0.0f;
	m_fadeTime = (1.0f - m_fade) * 0.3f;
	m_fading = 1;
}

// FOLDED: FLATOUT 0x00618e80 ?MakeMenuMaterial@@YAPAVMaterial@@PBUMaterialRecord@@PAX@Z
// name: inferred - the scene of the menu gets this address as the function that makes materials, it makes none
Material *MakeMenuMaterial(const MaterialRecord *record, void *object)
{
	return NULL;
}
