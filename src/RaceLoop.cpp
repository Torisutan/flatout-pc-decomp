// The loop that loads and runs a race.
// File name: inferred, see RaceLoop.h.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "Application.h"
#include "Camera.h"
#include "Car.h"
#include "CarLights.h"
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
#include "TrackNodes.h"
#include "TrackObject.h"

int g_unk6BFFF0;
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
	g_unk6BFFF0 = 0;
	m_race = race;

	LoadingScreen *screen = new LoadingScreen;
	int numPlayers = g_game->IsTakingTurns() ? g_game->m_unk2C : race->GetNumPlayers();
	screen->Start(numPlayers + 2, g_fontManager->GetFont("Ingame12"), GetPhrase(0x308), UpdateSound);
	screen->AddProgress(0.0f);
	m_menu = new IngameMenu(this);
	LoadSongPicture();
	race->Load(screen, 0);
	m_track = race->m_unk1E248;
	g_raceScreens->LoadTrackCameras();
	TextureManager *textures = GetTextureManager();
	g_lampMaterial.m_texture = textures->Load("data/cars/shared/flares.tga", 2, 0);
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
	g_displayAdapter->Clear(Color(0), 1.0f, 1);
	g_displayAdapter->EndFrame();
	g_displayAdapter->Present();
	g_displayAdapter->BeginFrame(0.0f);
	g_displayAdapter->Clear(Color(0), 1.0f, 1);
	g_displayAdapter->EndFrame();
	g_displayAdapter->Present();
	ClearSkidMarks();
	g_controllerManager->SetUnk14(0);
	g_controllerManager->ClearInput();
	g_controllerManager->Poll();
	g_controllerManager->ClearPressed();
	TrackObjects *objects = race->m_unk1E248->m_objects;
	ActiveNodes &nodes = g_scene->m_nodes;
	if (objects)
	{
		TrackObject **p = objects->m_objects.Begin();
		while (p != objects->m_objects.End())
		{
			TrackObject *object = *p;
			nodes.Remove(object->m_node);
			race->m_world.Remove(&object->m_body);
			p++;
		}
	}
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

// FUNCTION: FLATOUT 0x00452470
// name: inferred - runs the race or its replay until it ends, the result says what comes next
int RaceLoop::Drive(SceneRenderer *renderer, int isReplay)
{
	SeedRandom(0);
	srand(0);
	m_unkD4 = isReplay;
	if (!isReplay)
		g_controllerManager->SetUnk14(1);
	else
		g_controllerManager->SetUnk14(0);
	g_controllerManager->ClearInput();
	g_controllerManager->Poll();
	g_controllerManager->ClearPressed();

	Material material;
	material.m_shader = g_renderDevice->GetShader(16);
	int result = 1;
	RenderDevice *inactiveDevice = NULL;
	int i;
	for (i = 0; i < m_race->GetNumPlayers(); i++)
		m_race->GetPlayer(i)->Unk38(this);

	Race *race = m_race;
	race->Unk10(isReplay);
	renderer->m_unk198 = g_settings.m_alphaBlend;
	race->m_unk1E250 = 0;
	int numViews = race->m_numViewports;
	m_paused = false;
	m_watchedPlayer = race->GetLocalPlayer(0)->m_index - 1;
	RaceScreens *screens = g_raceScreens;
	g_displayAdapter->SetState(1, 3);
	CameraView *views[4];
	for (i = 0; i < numViews; i++)
	{
		Player *player = race->m_viewports[i].m_player;
		screens->m_screens[i]->SetTrackCameras(isReplay);
		screens->m_screens[i]->m_unk344->m_player = player;
		screens->m_screens[i]->m_unk348->m_player = player;
		if (g_game->m_gameMode == GAMEMODE_SPLITSCREEN && g_game->m_eventType != EVENTTYPE_STUNT)
			screens->m_screens[i]->m_unk344->Select(0);
		else
		{
			if (g_game->m_eventType == EVENTTYPE_STUNT && g_settings.m_camera >= 2)
				g_settings.m_camera = 0;
			screens->m_screens[i]->m_unk344->Select(g_settings.m_camera);
		}
		views[i] = &g_raceScreens->m_screens[i]->m_view;
	}
	g_displayAdapter->SetState(2, 1);
	g_displayAdapter->SetState(3, 4);

	unsigned int restTime = 0;
	int menuState;
	if (isReplay)
	{
		menuState = INGAMEMENU_START_REPLAY;
		g_raceSpeed = RACESPEED_NORMAL;
	}
	else
	{
		menuState = INGAMEMENU_START;
		g_raceSpeed = 0;
	}
	m_paused = false;
	int isFirstFrame = 1;
	RaceClock clock;
	clock.Reset();
	int quit = 0;
	int blinkTime = 0;
	race->StartSounds();
	int channel = 0;
	if (m_unkC)
		channel = StartSample(m_unkC->m_sample);
	int ambientVolume = g_settings.m_ingameAmbientVolume;
	if (channel)
	{
		FSOUND_SetVolume(channel, ambientVolume * 255 / 100);
		FSOUND_SetPaused(channel, false);
	}
	bool isMuted = false;
	FSOUND_SetSFXMasterVolume(g_sfxMasterVolume);
	g_sfxMuted = false;
	if (g_musicState == MUSIC_PAUSED)
	{
		FSOUND_SetPaused(g_musicChannel, false);
		g_musicState = MUSIC_PLAYING;
	}

	while (g_application->PumpMessages(inactiveDevice != NULL) && !quit)
	{
		if (isFirstFrame)
		{
			m_race->Restart(isReplay);
			isFirstFrame = 0;
		}
		if (!g_displayAdapter->m_unk1C[0])
		{
			m_paused = true;
			if (menuState == INGAMEMENU_NONE)
			{
				menuState = INGAMEMENU_PAUSE;
				isMuted = true;
				FSOUND_SetSFXMasterVolume(0);
				g_sfxMuted = true;
			}
			m_race->GetLocalPlayer(0)->m_unk2B0->ClearInput();
			inactiveDevice = g_displayAdapter;
			continue;
		}
		if (inactiveDevice)
		{
			clock.GetNextFrameTime();
			restTime = 0;
			inactiveDevice = NULL;
			continue;
		}
		g_frameTime = clock.GetNextFrameTime();
		if (g_networkScript)
			g_networkScript->Update(g_frameTime);
		blinkTime += g_frameTime;
		unsigned int time = g_frameTime + restTime;
		unsigned int step = 10;
		m_unk4 = 0;
		if ((g_game->m_gameMode == GAMEMODE_SINGLEPLAYER || g_game->IsTakingTurns()) && !isReplay)
		{
			Player *player = g_race->GetLocalPlayer(0);
			if (player->m_unk33C && player->m_unk2B0->IsMenuButtonDown(2))
			{
				m_unk4 = 1;
				step = 40;
			}
		}
		else if (isReplay && g_raceSpeed == RACESPEED_SLOW)
			step = 40;
		if (time < step)
		{
			restTime = time;
			if (time < step / 2)
				Sleep(1);
			continue;
		}
		g_controllerManager->Poll();
		restTime = time % step;
		time -= restTime;
		Race *race = m_race;
		race->m_unk1E250 += time;
		if (g_game->m_gameMode == GAMEMODE_SINGLEPLAYER && m_unk4)
			time /= 4;

		int vibration[4] = { 0, 0, 0, 0 };
		for (i = 0; i < m_race->m_numViewports; i++)
		{
			Player *player = race->GetLocalPlayer(i);
			player->UpdateNoise();
			vibration[i] = (int)(player->m_unk4C0 * 128.0f);
		}
		g_renderDevice->Unk120(race->m_numViewports, vibration);
		if (isReplay)
		{
			switch (g_raceSpeed)
			{
			case RACESPEED_SLOW:
				time /= 4;
				break;
			case RACESPEED_FAST:
				time *= 4;
				break;
			}
		}
		if (g_game->m_gameMode == GAMEMODE_SINGLEPLAYER && g_raceSpeed == 0 && g_game->m_profile.m_data.m_unkF8)
		{
			if (race->GetLocalPlayer(0)->m_unk2B0->IsMenuButtonPressed(6))
				race->GetLocalPlayer(0)->m_car->Unk414580(10.0f);
		}
		if (KeyboardController::IsKeyPressed('P') && g_game->m_eventType != EVENTTYPE_STUNT && g_raceSpeed == 0 && g_settings.m_unk24)
			race->GetLocalPlayer(0)->m_car->Unk414580(10.0f);
		UpdateCameraButtons();
		if (!m_paused && g_raceSpeed != RACESPEED_STOPPED)
			m_race->Update(time);
		if (isReplay)
		{
			if (g_game->IsTakingTurns())
			{
				if (g_game->m_unkEC[g_game->m_unk30]->m_car->m_recorder.m_time < m_race->m_unk1E24C)
				{
					result = -255;
					quit = 1;
				}
			}
			else if (m_race->GetLocalPlayer(0)->m_car->m_recorder.m_time < m_race->m_unk1E24C)
			{
				result = -255;
				quit = 1;
			}
		}

		g_scene->m_nodes.FreeFlaggedNodes();
		float farClipping = ((g_settings.m_visibility * 0.01f) * 0.65f + 0.35f) * g_scene->m_unkDD4;
		for (i = 0; i < numViews; i++)
		{
			CameraView *view = views[i];
			view->UpdateTree();
			if (view->m_farClipping > farClipping)
				view->m_farClipping = farClipping;
			if (view->m_nearClipping < 0.05f)
				view->m_nearClipping = 0.05f;
		}
		for (i = 0; i < m_race->GetNumLocalPlayers(); i++)
		{
			Car *car = m_race->GetLocalPlayer(i)->m_car;
			if (!g_game->m_localPlayerIsAI)
				car->UpdateForces(time, m_race->GetLocalPlayer(i)->m_unk2B0);
		}
		float zoom[4];
		for (i = 0; i < numViews; i++)
		{
			Player *player = m_race->GetLocalPlayer(i);
			float noise = player->m_unk4C0;
			if (!player->m_unk33C && noise > 0.25f)
				zoom[i] = ((noise - 0.25f) * 4.0f) * 0.3f + 1.0f;
			else
				zoom[i] = 1.0f;
		}

		if (!g_displayAdapter->BeginFrame(g_race->GetTime() * 0.001f))
			continue;
		renderer->DrawRace(views, !isReplay, zoom);
		g_displayAdapter->ResetWorldMatrix();
		g_displayAdapter->Unk40();
		g_displayAdapter->Unk84(0);
		if (!isReplay)
		{
			for (i = 0; i < m_race->GetNumLocalPlayers(); i++)
				m_race->GetLocalPlayer(i)->Unk30();
		}
		if (m_track->m_ingameMap && g_settings.m_ingameMap)
			m_track->m_ingameMap->Draw(m_race);
		if (blinkTime > 500)
			blinkTime = 0;
		if (!isReplay)
		{
			Race *race = m_race;
			g_scoringManager->m_scoring->Update(race->m_unk1E24C);
			g_scoringManager->m_scoring->m_ingameMenu = m_menu;
			g_scoringManager->m_scoring->Unk24();
			bool isFinished = false;
			if (g_scoringManager->IsEveryoneFinished() && menuState != INGAMEMENU_CONNECTION_LOST && menuState != INGAMEMENU_QUIT)
				isFinished = true;
			else if (g_game->m_gameMode == GAMEMODE_SINGLEPLAYER)
			{
				if (g_scoringManager->GetResult(race->GetLocalPlayer(0)->m_index)->IsFinished()
					|| g_scoringManager->GetResult(race->GetLocalPlayer(0)->m_index)->IsOut())
					isFinished = true;
			}
			else if ((g_game->m_gameMode == GAMEMODE_HOST || g_game->m_gameMode == GAMEMODE_JOIN)
				&& menuState != INGAMEMENU_CONNECTION_LOST && menuState != INGAMEMENU_QUIT)
			{
				if (g_scoringManager->GetResult(race->GetLocalPlayer(0)->m_index)->IsFinished())
					isFinished = true;
			}
			else if (g_game->m_eventType == EVENTTYPE_STUNT)
			{
				if (g_scoringManager->GetResult(g_game->m_unk30 + 1)->IsOut()
					|| g_scoringManager->GetResult(g_game->m_unk30 + 1)->IsFinished())
					isFinished = true;
			}
			if (g_game->m_gameMode != GAMEMODE_HOST && g_game->m_gameMode != GAMEMODE_JOIN && g_game->m_eventType == EVENTTYPE_DERBY)
				isFinished = g_scoringManager->GetResult(race->GetLocalPlayer(0)->m_index)->IsOut()
					|| g_scoringManager->GetResult(race->GetLocalPlayer(0)->m_index)->IsFinished();
			if (isFinished && g_scoringManager->m_scoring->m_running)
			{
				g_scoringManager->m_scoring->Sort();
				g_scoringManager->GetResult(race->GetLocalPlayer(0)->m_index);
				menuState = INGAMEMENU_FINISH;
				g_scoringManager->m_scoring->m_running = 0;
			}
		}
		m_race->Unk28();
		PauseMusic(m_paused);
		int songTime = m_race->m_unk1E24C - g_songStartTime;
		if (songTime > 0 && songTime < 5000 && g_settings.m_ingameMusicVolume > 0)
			DrawSong(songTime, 5000);
		if (g_game->m_gameMode == GAMEMODE_HOST || g_game->m_gameMode == GAMEMODE_JOIN)
		{
			Session *session = g_session;
			if (session->m_raceStarted && g_scoringManager->IsEveryoneFinished() && !session->Unk451ab0())
				session->Unk8(false);
		}

		if (menuState != INGAMEMENU_NONE)
		{
			menuState = m_menu->Update(menuState);
			switch (menuState)
			{
			case INGAMEMENU_NONE:
				if (isMuted)
				{
					FSOUND_SetSFXMasterVolume(g_sfxMasterVolume);
					g_sfxMuted = false;
				}
				isMuted = false;
				g_controllerManager->SetUnk14(1);
				m_paused = false;
				break;
			case INGAMEMENU_RESTART:
				FSOUND_SetSFXMasterVolume(0);
				g_sfxMuted = true;
				quit = 1;
				result = -1;
				break;
			case INGAMEMENU_QUIT:
				FSOUND_SetSFXMasterVolume(0);
				g_sfxMuted = true;
				quit = 1;
				result = 1;
				break;
			case INGAMEMENU_START_REPLAY:
				result = -255;
				quit = 1;
				break;
			}
		}
		else
		{
			int isPressed = 0;
			for (i = 0; i < m_race->GetNumLocalPlayers(); i++)
				isPressed |= m_race->GetLocalPlayer(i)->m_unk2B0->IsMenuButtonPressed(11);
			if (isPressed)
			{
				if (g_game->m_gameMode != GAMEMODE_JOIN && g_game->m_gameMode != GAMEMODE_HOST)
				{
					menuState = INGAMEMENU_PAUSE;
					isMuted = true;
					FSOUND_SetSFXMasterVolume(0);
					g_sfxMuted = true;
					g_controllerManager->SetUnk14(0);
					m_paused = true;
				}
				else
				{
					m_race->GetLocalPlayer(0)->m_unk334 = 1;
					g_controllerManager->SetUnk14(0);
					menuState = INGAMEMENU_STUNT_PAUSE;
				}
			}
		}
		g_displayAdapter->Unk44();
		g_displayAdapter->EndFrame();
		if (g_settings.m_ingameAmbientVolume != ambientVolume)
		{
			ambientVolume = g_settings.m_ingameAmbientVolume;
			SetChannelVolume(channel, ambientVolume * 255 / 100);
		}
		m_race->UpdateSounds(numViews, views, time);
		g_displayAdapter->Present();
		if (KeyboardController::IsKeyPressed(VK_F12))
		{
			char fileName[MAX_PATH];
			CreateDirectory("Screenshots", NULL);
			sprintf(fileName, "Screenshots/shot_%i.bmp", g_numScreenshots);
			g_displayAdapter->SaveScreen(fileName);
			g_numScreenshots++;
		}
		g_controllerManager->ClearPressed();
	}

	m_race->StopSounds();
	StopChannel(channel);
	if (g_application->m_unk2C)
		result = -2;
	FSOUND_SetSFXMasterVolume(0);
	g_sfxMuted = true;
	UpdateSound();
	g_controllerManager->SetUnk14(0);
	g_controllerManager->Poll();
	g_controllerManager->ClearPressed();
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
				g_settings.m_camera = screens->m_screens[i]->m_unk344->m_index;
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
