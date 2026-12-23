// The parts of the screen that show the race, each with its camera.
// File name: inferred (functions 0x486e90..0x487430).
#include "Camera.h"
#include "Car.h"
#include "Game.h"
#include "Player.h"
#include "Race.h"
#include "RaceLoop.h"
#include "Random.h"

// FUNCTION: FLATOUT 0x004847a0
// name: inferred - follows the car, or the driver when he has left it
void CameraSelection::Update(float time)
{
	Car *car = m_player->m_car;
	if (!car->m_ragdoll.m_isSimulated)
	{
		SetCarMatrix(&car->m_body.m_matrix);
		SetTargetMatrix(&m_player->m_car->m_body.m_matrix);
		SetCamera(m_current);
		return;
	}
	SetCarMatrix(&car->m_ragdoll.m_bodies->m_matrix);
	SetTargetMatrix(&car->m_ragdoll.m_bodies->m_matrix);
	if (g_game->m_eventType == EVENTTYPE_STUNT)
		SetCamera(m_current);
	else
		SetCamera(g_raceScreens->m_ragdollCamera);
}

// FUNCTION: FLATOUT 0x004848b0
// name: inferred - makes a new copy of the camera
void CameraSelection::CameraChanged()
{
	delete m_copy;
	m_copy = m_camera->Clone();
	m_copy->Reset(m_view, m_carMatrix, m_targetMatrix);
}

// FUNCTION: FLATOUT 0x00484750
// name: inferred - see TrackCameraSelection::GetCamera
Camera *CameraSelection::GetCamera()
{
	return m_copy;
}

// FUNCTION: FLATOUT 0x00486e90
// name: inferred - constructor
RaceScreen::RaceScreen()
{
	m_unk344 = new CameraSelection(&m_view);
	m_unk348 = new TrackCameraSelection(&m_view);
	m_unk340 = m_unk344;
}

// FUNCTION: FLATOUT 0x00486f30
// name: inferred - destructor
RaceScreen::~RaceScreen()
{
	delete m_unk344;
	delete m_unk348;
}

// FUNCTION: FLATOUT 0x00486fa0
// name: inferred - constructor, loads the camera for a driver who has left the car
RaceScreens::RaceScreens()
{
	for (int i = 0; i < m_screens.GetCount(); i++)
		delete m_screens[i];
	String fileName("data/drivers/ragdoll/camera.ini");
	PointerList<Camera *> cameras;
	CameraScript *script = new CameraScript(fileName.c_str(), &cameras);
	script->LoadAll();
	delete script;
	m_ragdollCamera = cameras[0];
	m_ragdollTracker = new CameraTracker3(m_ragdollCamera);
	m_ragdollCamera->SetTracker(m_ragdollTracker);
}

// FUNCTION: FLATOUT 0x00487130
// name: inferred - destructor
RaceScreens::~RaceScreens()
{
	Camera **end = m_trackCameras.End();
	for (Camera **camera = m_trackCameras.Begin(); camera != end; camera++)
		delete *camera;
	delete m_ragdollCamera;
	for (int i = 0; i < m_screens.GetCount(); i++)
		delete m_screens[i];
}

// FUNCTION: FLATOUT 0x004871d0
// name: inferred - see the comment in the class
void RaceScreens::SetCount(int count)
{
	for (int i = 0; i < m_screens.GetCount(); i++)
		delete m_screens[i];
	m_screens.Clear();
	for (int j = 0; j < count; j++)
		m_screens.Add(new RaceScreen);
}

// FUNCTION: FLATOUT 0x004872a0
// name: inferred - loads the cameras of a player from the folder of the car
void RaceScreens::LoadCameras(Player *player)
{
	m_cameras = &player->m_cameras;
	String fileName(player->m_car->m_unk98);
	if (g_game->m_gameMode == GAMEMODE_SPLITSCREEN && g_game->m_eventType != EVENTTYPE_STUNT && g_game->m_numSplitScreenPlayers == 2)
		fileName += "splitcamera.ini";
	else
		fileName += "camera.ini";
	CameraScript *script = new CameraScript(fileName.c_str(), &player->m_cameras);
	script->LoadAll();
	delete script;
}

// FUNCTION: FLATOUT 0x00487380
// name: inferred - the cameras beside the track
void RaceScreens::LoadTrackCameras()
{
	String fileName(g_race->m_unk1E248->m_path);
	fileName += "data/camera.ini";
	CameraScript *script = new CameraScript(fileName.c_str(), &m_trackCameras);
	script->LoadAll();
	delete script;
}

// FUNCTION: FLATOUT 0x00487430
// name: inferred - moves the cameras of all parts of the screen
void RaceScreens::Update(float time)
{
	for (int i = 0; i < m_screens.GetCount(); i++)
	{
		RaceScreen *screen = m_screens[i];
		screen->m_unk340->Update(time);
		if (screen->m_unk340->GetCamera())
		{
			g_raceScreens->m_view = screen->m_unk340->m_view;
			g_raceScreens->m_carMatrix = screen->m_unk340->m_carMatrix;
			g_raceScreens->m_targetMatrix = screen->m_unk340->m_targetMatrix;
			g_raceScreens->m_player = screen->m_unk340->m_player;
			screen->m_unk340->GetCamera()->Update(time);
			screen->m_unk340->m_view->UpdateMatrices();
		}
	}
}

// FUNCTION: FLATOUT 0x004874e0
// name: inferred - starts the cameras again that look at a car or at its driver
void RaceScreens::ResetCameras(const Matrix *matrix)
{
	for (int i = 0; i < m_screens.GetCount(); i++)
	{
		m_screens[i]->m_unk344->ResetCamera(matrix);
		m_screens[i]->m_unk348->ResetCamera(matrix);
	}
}

// FUNCTION: FLATOUT 0x00488f40
// name: inferred - see CameraSelection::GetCamera
Camera *TrackCameraSelection::GetCamera()
{
	return m_copy;
}

// FUNCTION: FLATOUT 0x00488f50
// name: inferred - as in CameraSelection, and looks for a better camera after the shortest and the longest time
void TrackCameraSelection::Update(float time)
{
	m_time += time;
	Car *car = m_player->m_car;
	if (car->m_ragdoll.m_isSimulated)
	{
		SetCarMatrix(&car->m_ragdoll.m_bodies->m_matrix);
		SetTargetMatrix(&car->m_ragdoll.m_bodies->m_matrix);
		if (g_game->m_eventType != EVENTTYPE_STUNT)
		{
			SetCamera(g_raceScreens->m_ragdollCamera);
			return;
		}
	}
	else
	{
		SetCarMatrix(&car->m_body.m_matrix);
		SetTargetMatrix(&m_player->m_car->m_body.m_matrix);
	}
	if (!m_copy)
		Choose(false);
	if (m_time > m_copy->m_maxDisplayTime)
		Choose(false);
	else if (m_time > m_copy->m_minDisplayTime)
		Choose(true);
}

// FUNCTION: FLATOUT 0x00489050
// name: inferred - takes another camera whose area holds the target, or any camera of the player
void TrackCameraSelection::Choose(bool keep)
{
	const Vector3 &position = *(const Vector3 *)m_targetMatrix->m[3];
	Vector2 place(position.x, position.z);
	if (keep && m_camera->m_area && m_camera->m_area->Contains(place))
		return;
	m_time = 0.0f;
	m_found.Clear();
	RaceScreens *screens = g_raceScreens;
	int count = screens->m_trackCameras.GetCount();
	for (int i = 0; i < count; i++)
	{
		Camera *camera = screens->m_trackCameras[i];
		if (camera->m_area && camera->m_area->Contains(place))
			m_found.Add(camera);
	}
	if (m_found.End() != m_found.Begin())
	{
		for (int j = 0; j < m_found.GetCount(); j++)
		{
			if (m_found[j] != m_camera)
			{
				SetCamera(m_found[j]);
				return;
			}
		}
	}
	if (g_game->m_eventType == EVENTTYPE_STUNT && m_player->m_car->m_ragdoll.m_isSimulated)
		return;
	int numCameras = m_player->m_cameras.GetCount();
	int tries = 0;
	Camera *camera;
	do
	{
		camera = m_player->m_cameras[GetRandom() % numCameras];
		tries++;
	} while (m_camera == camera && tries < 10);
	SetCamera(camera);
}

// FUNCTION: FLATOUT 0x00489200
// name: inferred - makes a new copy of the camera and starts it
void TrackCameraSelection::CameraChanged()
{
	delete m_copy;
	Camera *camera = m_camera->Clone();
	m_copy = camera;
	camera->m_fixedFrame = -1;
	camera->m_animation->Restart();
	if (camera->m_position)
		camera->m_position->UpdateFrames();
	camera->UpdateFrame();
	camera->Reset(m_view, m_carMatrix, m_targetMatrix);
}
