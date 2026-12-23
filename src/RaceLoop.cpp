// The loop that loads and runs a race.
// File name: inferred, see RaceLoop.h.
#include <math.h>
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
#include "Phrases.h"
#include "Player.h"
#include "Race.h"
#include "RaceLoop.h"
#include "Random.h"
#include "RenderDevice.h"
#include "Replay.h"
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

// FUNCTION: FLATOUT 0x00451ad0
// name: inferred - starts with the time of the network clock
void RaceClock::Reset()
{
	for (int i = 0; i < 12; i++)
		m_unk14[i] = 0;
	g_networkClock.Update();
	m_unk4 = m_unk0 = g_networkClock.m_totalTime;
	for (int j = 0; j < 3; j++)
		m_unk8[j] = 0;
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
	font->m_color.m_value = oldColor;
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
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
	for (int i = 0; i < m_race->m_numViewports; i++)
	{
		Player *player = m_race->m_viewports[i].m_player;
		if (player && player->m_unk328 == 1 && !player->m_car->m_unk1F00 && !player->m_unk374 && player->m_unk2B0->IsMenuButtonPressed(9))
		{
			screens->m_screens[i]->m_unk344->Next();
			if (screens->m_screens[i]->m_unk344->m_index == 2 && g_game->m_eventType == EVENTTYPE_STUNT)
				screens->m_screens[i]->m_unk344->Next();
			if (!g_game->IsTakingTurns())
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
