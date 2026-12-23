// The loop that loads and runs a race.
// File name: inferred (0x451ba0 loads a race and 0x452470 draws and updates it until it is over).
#ifndef RACELOOP_H
#define RACELOOP_H

#include "Array.h"
#include "Camera.h"
#include "Material.h"
#include "Memory.h"
#include "Player.h"

class IngameMenu;
class Race;
class RaceTrack;
class SceneRenderer;

// VTABLE: FLATOUT 0x00662b80
// name: inferred - which player and which camera a part of the screen shows
// INSTANCE: FLATOUT 0x00484730 ??_GViewSelection@@UAEPAXI@Z
class ViewSelection
{
public:
	ViewSelection(CameraView *view) : m_camera(NULL), m_player(NULL), m_carMatrix(NULL), m_targetMatrix(NULL), m_view(view) {}
	virtual ~ViewSelection() {}
	virtual void Update(float time) = 0;
	virtual Camera *GetCamera() { return NULL; }
	virtual void CameraChanged() {}
	virtual void CarMatrixChanged() {}
	virtual void TargetMatrixChanged() {}

	// name: inferred - the next three are expanded in 0x4847a0 and 0x488f50
	void SetCamera(Camera *camera)
	{
		if (m_camera != camera)
		{
			m_camera = camera;
			CameraChanged();
		}
	}
	void SetCarMatrix(const Matrix *matrix)
	{
		if (m_carMatrix != matrix)
		{
			m_carMatrix = matrix;
			CarMatrixChanged();
		}
	}
	void SetTargetMatrix(const Matrix *matrix)
	{
		if (m_targetMatrix != matrix)
		{
			m_targetMatrix = matrix;
			TargetMatrixChanged();
		}
	}

	Camera *m_camera;				// +0x04, the original of the camera in use
	Player *m_player;				// +0x08
	const Matrix *m_carMatrix;		// +0x0C
	const Matrix *m_targetMatrix;	// +0x10
	CameraView *m_view;				// +0x14
};

// VTABLE: FLATOUT 0x00662b98
// name: inferred - the cameras of the car, one after the other with a button
// INSTANCE: FLATOUT 0x00484760 ??_GCameraSelection@@UAEPAXI@Z
class CameraSelection : public ViewSelection
{
public:
	CameraSelection(CameraView *view) : ViewSelection(view)
	{
		m_copy = NULL;
		m_current = NULL;
	}
	virtual ~CameraSelection() { delete m_copy; }
	virtual void Update(float time);		// 0x004847a0
	virtual Camera *GetCamera();			// 0x00484750
	virtual void CameraChanged();			// 0x004848b0

	void Next();			// 0x00484860
	// name: inferred - expanded in 0x484860, a number that is too high gives the last camera
	void Select(int index)
	{
		if (index >= m_player->GetNumCameras())
			index = m_player->GetNumCameras() - 1;
		m_index = index;
		m_current = m_player->m_cameras[index];
	}

	Camera *m_current;		// +0x18, one of Player::m_cameras
	Camera *m_copy;			// +0x1C, copy of m_camera that moves
	int m_index;			// +0x20
};

// VTABLE: FLATOUT 0x00662c3c
// name: inferred - the cameras at the track, the areas and the time choose one
// INSTANCE: FLATOUT 0x00488f00 ??_GTrackCameraSelection@@UAEPAXI@Z
class TrackCameraSelection : public ViewSelection
{
public:
	TrackCameraSelection(CameraView *view) : ViewSelection(view), m_time(0.0f), m_copy(NULL) {}
	virtual ~TrackCameraSelection() { delete m_copy; }
	virtual void Update(float time);		// 0x00488f50
	virtual Camera *GetCamera();			// 0x00488f40
	virtual void CameraChanged();			// 0x00489200

	void Choose(bool keep);					// 0x00489050

	float m_time;					// +0x18, since the camera was chosen
	PointerList<Camera *> m_found;	// +0x1C, cameras whose area holds the target
	Camera *m_copy;					// +0x28, copy of m_camera that moves
};

// name: inferred - a part of the screen with its two ways to choose a camera
class RaceScreen
{
public:
	RaceScreen();					// 0x00486e90
	~RaceScreen();					// 0x00486f30

	int m_unk0[4];					// +0x000
	CameraView m_view;				// +0x010
	ViewSelection *m_unk340;		// +0x340, the one in use
	CameraSelection *m_unk344;		// +0x344
	TrackCameraSelection *m_unk348;	// +0x348
	int m_unk34C;					// +0x34C
};

// VTABLE: FLATOUT 0x00662bec
// name: inferred
// INSTANCE: FLATOUT 0x00487110 ??_GRaceScreens@@UAEPAXI@Z
class RaceScreens
{
public:
	RaceScreens();					// 0x00486fa0
	virtual ~RaceScreens();			// 0x00487130

	void SetCount(int count);		// 0x004871d0, name: inferred - deletes the screens and makes new ones
	void LoadCameras(Player *player);	// 0x004872a0
	void LoadTrackCameras();		// 0x00487380
	void Update(float time);		// 0x00487430

	PointerList<RaceScreen *> m_screens;	// +0x04, one for each part of the screen
	PointerList<Camera *> *m_cameras;	// +0x10, those of the player that 0x4872a0 loaded last
	PointerList<Camera *> m_trackCameras;	// +0x14, name: inferred - 0x489050 chooses one whose area holds the car
	Camera *m_ragdollCamera;		// +0x20, name: string - from "data/drivers/ragdoll/camera.ini"
	CameraTracker *m_ragdollTracker;	// +0x24
	CameraView *m_view;				// +0x28, Update copies these four from the screen before it moves the camera
	Player *m_player;				// +0x2C
	const Matrix *m_targetMatrix;	// +0x30
	const Matrix *m_carMatrix;		// +0x34
};

extern RaceScreens *g_raceScreens;	// 0x006c5230
extern unsigned int g_numRaceScreensUsers;	// 0x006c524c, name: inferred - see g_numScriptHostUsers

// name: inferred - make the object unless it exists, and delete it with the last call. Expanded in 0x43e8c0, three and two times
inline void CreateRaceScreens()
{
	if (!g_raceScreens && g_numRaceScreensUsers == 0)
		g_raceScreens = new RaceScreens;
	g_numRaceScreensUsers++;
}

inline void ReleaseRaceScreens()
{
	if (g_numRaceScreensUsers > 0)
		g_numRaceScreensUsers--;
	if (g_raceScreens && g_numRaceScreensUsers == 0)
	{
		delete g_raceScreens;
		g_raceScreens = NULL;
	}
}
extern int g_unk6BFFF0;				// 0x006bfff0, 0 when a race is loaded
extern Texture *g_flareTexture;		// 0x00694f30, name: string - "data/cars/shared/flares.tga"
extern int g_unk6C029C;				// 0x006c029c, the camera that the player has chosen

// name: inferred - time of the frames, on the stack of 0x452470
class RaceClock
{
public:
	void Reset();			// 0x00451ad0

	int m_unk0;				// +0x00, time of the network clock
	int m_unk4;				// +0x04, the same
	int m_unk8[3];			// +0x08
	int m_unk14[12];		// +0x14
};

// name: inferred - 0x43ed70 has it inside the game, incomplete
class RaceLoop
{
public:
	int Run(Race *race);						// 0x00451ba0
	int Drive(SceneRenderer *renderer, int restarted);	// 0x00452470, name: inferred - returns when the race ends or starts again
	void LoadSongPicture();						// 0x00451b50
	void DrawSong(int time, int duration);		// 0x00453910
	void UpdateCameraButtons();					// 0x00453ad0

	int m_unk0[3];			// +0x00
	Texture *m_unkC;		// +0x0C, 0x451ba0 releases these three
	Texture *m_unk10;		// +0x10
	Texture *m_unk14;		// +0x14
	Race *m_race;			// +0x18
	RaceTrack *m_track;		// +0x1C
	IngameMenu *m_menu;		// +0x20
	char m_pad24[0xC];		// +0x24
	Material m_songMaterial;	// +0x30
	int m_watchedPlayer;	// +0xD0, an action of the keyboard goes to the next one
	int m_unkD4;			// +0xD4
};

#endif
