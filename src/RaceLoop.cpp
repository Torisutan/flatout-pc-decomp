// The loop that loads and runs a race.
// File name: inferred, see RaceLoop.h.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "Application.h"
#include "Camera.h"
#include "Car.h"
#include "CollisionSound.h"
#include "Controller.h"
#include "DriverList.h"
#include "FontManager.h"
#include "Game.h"
#include "IngameMenu.h"
#include "LoadingScreen.h"
#include "Music.h"
#include "Network.h"
#include "NetworkScript.h"
#include "NodeTree.h"
#include "Phrases.h"
#include "Player.h"
#include "Race.h"
#include "RaceLoop.h"
#include "Random.h"
#include "RenderDevice.h"
#include "Replay.h"
#include "SceneRenderer.h"
#include "Session.h"
#include "Scoring.h"
#include "Settings.h"
#include "Setup.h"
#include "SkidMarks.h"
#include "Sound.h"
#include "Texture.h"
#include "TrackObject.h"

int g_unk6C029C;
int g_unk6BFFF0;
Texture *g_flareTexture;
unsigned int g_frameTime;
int g_songStartTime;
int g_numScreenshots;

// FUNCTION: FLATOUT 0x00451ad0
// name: inferred - starts with the time of the network clock
void RaceClock::Reset()
{
	m_average.Clear();
	g_networkClock.Update();
	m_time = m_unk0 = g_networkClock.GetTotalTime();
	m_frameTime = 0;
	m_frameSeconds = 0.0f;
	m_unk10 = 0;
}

// FUNCTION: FLATOUT 0x00451b50
// name: inferred - loads "musicbar.tga"
void RaceLoop::LoadSongPicture()
{
	GetRandom();
	m_songMaterial.m_texture = g_textureManager->Load("data/global/overlay/musicbar.tga", 1, 4);
	m_songMaterial.m_unk14 = 1;
	m_songMaterial.m_unk18 = 0;
	m_songMaterial.m_flags = 14;
}

// FUNCTION: FLATOUT 0x00451ba0
// name: inferred - loads the race, runs it until the player leaves and frees everything
int RaceLoop::Run(Race *race)
{
	int i;
	g_useSoundVelocity = g_settings.m_dopplerEffects;
	if (g_networkScript)
		g_networkScript->StartUpdateThread();
	m_race = race;
	g_unk6BFFF0 = 0;

	LoadingScreen *screen = new LoadingScreen;
	int numPlayers = g_game->IsTakingTurns() ? g_game->m_unk2C : race->GetNumPlayers();
	screen->Start(numPlayers + 2, g_fontManager->GetFont("Ingame12"), GetPhrase(0x308), UpdateSound);
	screen->AddProgress(0.0f);
	m_menu = new IngameMenu(this);
	LoadSongPicture();
	race->Load(screen, 0);
	m_track = race->m_unk1E248;
	g_raceScreens->LoadTrackCameras();
	TextureManager *textures = g_textureManager;
	g_flareTexture = textures->Load("data/cars/shared/flares.tga", 2, 0);
	int numTextures = textures->m_groups[1].m_textures.m_count + textures->m_groups[2].m_textures.m_count + textures->m_groups[3].m_textures.m_count;
	for (int group = 1; group < 4; group++)
	{
		for (i = 0; i < textures->m_groups[group].m_textures.m_count; i++)
		{
			textures->UploadNext(group);
			screen->AddProgress(1.0f / numTextures);
		}
	}
	LoadCollisionSounds("data/sound/collision_sounds.bed");
	g_scene->m_physics->m_collisionCallback = AddCollisionSound;
	g_scene->m_physics->m_unk1E148 = 0.5f;
	LoadMenuSounds();
	PlayPlaylist();
	screen->EndPart();
	screen->End();
	delete screen;
	g_controllerManager->ClearInput();

	int result = -1;
	int values[4];
	values[0] = 32;
	values[1] = 32;
	values[2] = 32;
	values[3] = 32;
	g_renderDevice->Unk120(4, values);
	if (g_networkScript)
		g_networkScript->StopUpdateThread();
	if (g_game->IsTakingTurns())
		AllocateReplayBuffers(numPlayers, 180, numPlayers, 60);
	else if (g_game->m_gameMode == GAMEMODE_HOST || g_game->m_gameMode == GAMEMODE_JOIN)
		AllocateReplayBuffers(race->GetNumPlayers(), 10, race->GetNumLocalPlayers(), 10);
	else
		AllocateReplayBuffers(race->GetNumPlayers(), 600, race->GetNumLocalPlayers(), 120);
	SceneRenderer *renderer = new SceneRenderer;
	renderer->SetNumViewports(race->m_numViewports);
	renderer->SetScene(g_scene);

	// -255 starts the race again, -1 as well but with the next song and new results
	for (;;)
	{
		if (result != -255)
			g_scoringManager->m_scoring->Reset();
		for (i = 0; i < race->GetNumPlayers(); i++)
		{
			Player *player = race->GetPlayer(i);
			if (player->m_car)
				player->m_car->RepairAll();
			player->m_unk334 = 1;
		}
		result = Drive(renderer, result == -255);
		race->Unk14();
		if (result == -1)
		{
			if (g_game->m_eventType != EVENTTYPE_STUNT)
				PlayPlaylist();
		}
		else if (result != -255)
			break;
	}

	CloseMusic();
	delete renderer;
	if (g_networkScript)
		g_networkScript->StartUpdateThread();
	FreeReplayBuffers();
	values[0] = 0;
	values[1] = 0;
	values[2] = 0;
	values[3] = 0;
	g_renderDevice->Unk120(4, values);
	FreeCollisionSounds();
	g_numSamples = 0;
	FMUSIC_FreeSong(g_sampleBankFile);
	g_sampleBankFile = NULL;
	g_displayAdapter->BeginFrame(0.0f);
	g_displayAdapter->Clear(Color(0, 0, 0, 0), 1.0f, 1);
	g_displayAdapter->EndFrame();
	g_displayAdapter->Present();
	g_displayAdapter->BeginFrame(0.0f);
	g_displayAdapter->Clear(Color(0, 0, 0, 0), 1.0f, 1);
	g_displayAdapter->EndFrame();
	g_displayAdapter->Present();
	ClearSkidMarks();
	g_controllerManager->SetUnk14(0);
	g_controllerManager->ClearInput();
	g_controllerManager->Poll();
	g_controllerManager->ClearPressed();
	race->m_unk1E248->m_objects->Hide(&g_scene->m_nodes, &race->m_world);
	g_driverList->Free();
	delete race->m_unk1E248;
	race->m_unk1E248 = NULL;
	m_track = NULL;
	textures->ReleaseGroup(1);
	textures->ReleaseGroup(3);
	textures->ReleaseGroup(2);
	delete m_menu;
	if (m_unkC)
	{
		m_unkC->Release();
		m_unkC = NULL;
	}
	if (m_unk10)
	{
		m_unk10->Release();
		m_unk10 = NULL;
	}
	if (m_unk14)
	{
		m_unk14->Release();
		m_unk14 = NULL;
	}

	screen = new LoadingScreen;	// stays until the menu is loaded
	screen->Start(2, g_fontManager->GetFont("Ingame12"), GetPhrase(0x308), UpdateSound);
	screen->AddProgress(0.0f);
	return result;
}

// FUNCTION: FLATOUT 0x00453910
// name: inferred - shows artist and title of the song, the bar slides in during the first second and out during the last one
void RaceLoop::DrawSong(int time, int duration)
{
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	float shown = 1.0f;
	if ((float)time < 1000.0f)
		shown = cosf((float)time * (3.14159265f / 2000.0f) - 3.14159265f / 2.0f);
	else if (time > duration - 1000)
		shown = cosf((float)(duration - time) * (3.14159265f / 2000.0f) - 3.14159265f / 2.0f);
	float x = shown * 399.0f - 256.0f;

	Quad quad;
	quad.m_color.m_value = 0xFFFFFFFF;
	quad.m_left = x * scaleX;
	quad.m_sourceLeft = 0.0f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 1.0f;
	quad.m_sourceBottom = 1.0f;
	quad.m_top = scaleY * 416.0f;
	quad.m_right = (x + 256.0f) * scaleX;
	quad.m_bottom = scaleY * 480.0f;
	device->SetMaterial(&m_songMaterial);
	device->DrawQuad(quad);

	Font *font = g_fontManager->GetFont("Ingame10");
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	unsigned int oldColor = font->m_color.m_value;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = 0xFFFFFFFF;
	float textX = (x + 12.0f) * scaleX;
	float textY = scaleY * 428.0f;
	font->DrawFormatted(textX, textY, L"%S:", GetCurrentArtist());
	font->m_color.m_value = g_palette[2];
	font->DrawFormatted(textX, scaleY * 17.0f + textY, L"%S", GetCurrentSong());
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	font->m_color.m_value = oldColor;
}

// FUNCTION: FLATOUT 0x00453ad0
// name: inferred - buttons for the next player to watch and for the next camera
void RaceLoop::UpdateCameraButtons()
{
	RaceScreens *screens = g_raceScreens;
	if (g_controllerManager->IsActionPressed(2))
	{
		if (++m_watchedPlayer >= m_race->GetNumPlayers())
			m_watchedPlayer = 0;
	}
	screens->m_screens[0]->m_unk344->m_player = m_race->GetPlayer(m_watchedPlayer);
	screens->m_screens[0]->m_unk348->m_player = m_race->GetPlayer(m_watchedPlayer);
	int numViewports = m_race->m_numViewports;
	for (int i = 0; i < numViewports; i++)
	{
		Player *player = m_race->m_viewports[i].m_player;
		if (player && player->m_unk328 == 1 && !player->m_car->m_ragdoll.m_isSimulated && !player->m_unk374 && player->m_unk2B0->IsMenuButtonPressed(9))
		{
			screens->m_screens[i]->m_unk344->Next();
			if (screens->m_screens[i]->m_unk344->m_index == 2 && g_game->m_eventType == EVENTTYPE_STUNT)
				screens->m_screens[i]->m_unk344->Next();
			if (g_game->m_gameMode != GAMEMODE_SPLITSCREEN || g_game->m_eventType == EVENTTYPE_STUNT)
				g_unk6C029C = screens->m_screens[i]->m_unk344->m_index;
		}
	}
}

// FUNCTION: FLATOUT 0x00484860
// name: inferred - goes to the next camera of the player, after the last one to the first one
void CameraSelection::Next()
{
	m_index++;
	if (m_index >= m_player->GetNumCameras())
		m_index = 0;
	Select(m_index);
}
