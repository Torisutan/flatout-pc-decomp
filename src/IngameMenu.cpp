// The menu that a race shows itself: start, pause, options, results and replay.
// File name: inferred (functions 0x458130..0x45fa50 work on the object in 0x6bfffc).
#include <math.h>
#include <stdio.h>
#include <wchar.h>
#include "Application.h"
#include "Controller.h"
#include "FMOD.h"
#include "FontManager.h"
#include "Game.h"
#include "IngameMenu.h"
#include "LuaTable.h"
#include "Memory.h"
#include "Network.h"
#include "Phrases.h"
#include "Race.h"
#include "RenderDevice.h"
#include "SaveScript.h"
#include "Scoring.h"
#include "Session.h"
#include "Settings.h"
#include "Setup.h"
#include "Sound.h"
#include "Texture.h"
#include "WindowBorder.h"

int g_countdownNumber;
IngameMenu *g_ingameMenu;

// FUNCTION: FLATOUT 0x00459970
// name: inferred - destructor, frees what 0x458130 loads
IngameMenu::~IngameMenu()
{
	g_ingameMenu = NULL;
	if (m_unk1F0)
	{
		m_unk1F0->Release();
		m_unk1F0 = NULL;
	}
	if (m_unk1F4)
	{
		m_unk1F4->Release();
		m_unk1F4 = NULL;
	}
	if (m_emptyMaterial)
	{
		delete m_emptyMaterial;
		m_emptyMaterial = NULL;
	}
	if (m_resultBarMaterial)
	{
		delete m_resultBarMaterial;
		m_resultBarMaterial = NULL;
	}
	if (m_resultWindowMaterial)
	{
		delete m_resultWindowMaterial;
		m_resultWindowMaterial = NULL;
	}
	if (m_stuntImageMaterial)
	{
		delete m_stuntImageMaterial;
		m_stuntImageMaterial = NULL;
	}
	if (m_boxMaterial)
	{
		delete m_boxMaterial;
		m_boxMaterial = NULL;
	}
	if (m_infoMeterMaterial)
	{
		delete m_infoMeterMaterial;
		m_infoMeterMaterial = NULL;
	}
	if (m_itemsMaterial)
	{
		delete m_itemsMaterial;
		m_itemsMaterial = NULL;
	}
	if (m_unk130)
	{
		delete m_unk130;
		m_unk130 = NULL;
	}
	if (g_numWindowBorderUsers > 0)
		g_numWindowBorderUsers--;
	if (g_windowBorder && !g_numWindowBorderUsers)
	{
		delete g_windowBorder;
		g_windowBorder = NULL;
	}
}

// FUNCTION: FLATOUT 0x00459c80
// name: inferred - text with the picture of a button in the middle
void IngameMenu::DrawSymbolText(float x, float y, Font *font, const wchar_t *before, int symbol, const wchar_t *after)
{
	unsigned int alignment = font->GetAlignment();
	font->SetAlignment(0);
	float scaleX = g_displayAdapter->m_width * (1.0f / 640.0f);
	float scaleY = g_displayAdapter->m_height * (1.0f / 480.0f);
	float right = x;
	if (before)
	{
		float width = 0.0f;
		float height = 0.0f;
		font->GetTextSize(before, &width, &height, 0);
		font->Draw(x, y, 0, 0, before);
		right = width + x;
	}
	if (symbol > -1)
	{
		float width = m_symbolSizes[symbol].x * scaleX;
		DrawSymbol(symbol, 0xFFFFFFFF, right, y, width, scaleY * m_symbolSizes[symbol].y);
		right += width;
	}
	if (after)
		font->Draw(right, y, 0, 0, after);
	font->SetAlignment(alignment);
}

// FUNCTION: FLATOUT 0x00459da0
// name: inferred - width of what DrawSymbolText draws
float IngameMenu::GetSymbolTextWidth(Font *font, const wchar_t *before, int symbol, const wchar_t *after)
{
	float scaleX = g_displayAdapter->m_width * (1.0f / 640.0f);
	unsigned int alignment = font->GetAlignment();
	font->SetAlignment(0);
	float total = 0.0f;
	if (before)
	{
		float width = 0.0f;
		float height = 0.0f;
		font->GetTextSize(before, &width, &height, 0);
		total = width;
	}
	if (symbol > -1)
		total += scaleX * m_symbolSizes[symbol].x;
	if (after)
	{
		float width = 0.0f;
		float height = 0.0f;
		font->GetTextSize(after, &width, &height, 0);
		total = width + total;
	}
	font->SetAlignment(alignment);
	return total;
}

// FUNCTION: FLATOUT 0x00459e70
// name: inferred - picture of a button
void IngameMenu::DrawSymbol(int symbol, unsigned int color, float x, float y, float width, float height)
{
	RenderDevice *device = g_renderDevice;
	device->SetMaterial(&m_commonMaterial);
	Quad quad;
	quad.m_color.m_value = color;
	quad.m_sourceLeft = m_symbols[symbol].x;
	quad.m_sourceTop = m_symbols[symbol].y;
	quad.m_sourceRight = m_symbols[symbol].z;
	quad.m_sourceBottom = m_symbols[symbol].w;
	quad.m_left = x;
	quad.m_top = y;
	quad.m_right = x + width;
	quad.m_bottom = y + height;
	device->DrawQuad(quad);
}

// FUNCTION: FLATOUT 0x00459f10
// name: inferred - runs the function of a state, returns the state for the next frame
int IngameMenu::Update(int state)
{
	if (state != m_state && state != INGAMEMENU_NONE)
	{
		m_stateChanged = 1;
		m_selectedItem = 0;
	}
	if ((g_game->m_eventType == EVENTTYPE_STUNT || g_game->m_eventType == EVENTTYPE_DERBY) && state == INGAMEMENU_START && !m_infoShown
		&& g_game->m_gameMode != GAMEMODE_HOST && g_game->m_gameMode != GAMEMODE_JOIN)
		state = INGAMEMENU_INFO;

	switch (state)
	{
	case INGAMEMENU_START:
		state = UpdateStart();
		break;
	case INGAMEMENU_START_REPLAY:
		g_raceSpeed = RACESPEED_NORMAL;
		g_race->Unk30();
		state = INGAMEMENU_REPLAY;
		m_countdownRunning = 1;
		m_replayButton = 0;
		m_unk68 = 0;
		break;
	case INGAMEMENU_REPLAY:
		if (m_countdownRunning && !UpdateCountdown())
			m_countdownRunning = 0;
		state = UpdateReplay();
		break;
	case INGAMEMENU_PAUSE:
		state = UpdatePause();
		break;
	case INGAMEMENU_AFTER_SAVE:
		state = UpdateAfterSave();
		break;
	case INGAMEMENU_REPLAY_QUIT:
		state = UpdateReplayQuit();
		break;
	case INGAMEMENU_STUNT_PAUSE:
		state = UpdateStuntPause();
		break;
	case INGAMEMENU_COUNTDOWN:
		state = UpdateCountdown();
		break;
	case INGAMEMENU_FINISH:
		state = UpdateFinish();
		break;
	case INGAMEMENU_SAVE:
		state = UpdateSave();
		break;
	case INGAMEMENU_STUNT_FINISH:
		state = UpdateStuntFinish();
		break;
	case INGAMEMENU_INFO:
		state = UpdateInfo();
		break;
	case INGAMEMENU_RESULTS:
		state = UpdateResults();
		break;
	case INGAMEMENU_SOUND_OPTIONS:
		state = UpdateSoundOptions();
		break;
	case INGAMEMENU_CONFIRM_QUIT:
		state = UpdateConfirmQuit();
		break;
	case INGAMEMENU_CONFIRM_RESTART:
		state = UpdateConfirmRestart();
		break;
	case INGAMEMENU_CONNECTION_LOST:
		state = UpdateConnectionLost();
		break;
	case INGAMEMENU_STUNT_CONFIRM_QUIT:
		state = UpdateStuntConfirmQuit();
		break;
	}

	if (state != m_state)
		m_stateChanged = 1;
	m_state = state;
	return state;
}

// FUNCTION: FLATOUT 0x0045a0c0
// name: inferred - items of the pause menu
int IngameMenu::UpdatePause()
{
	int state = INGAMEMENU_PAUSE;
	int stunt = g_game->m_eventType == EVENTTYPE_STUNT;
	if (m_stateChanged)
	{
		m_stateChanged = 0;
		ClearItems();
		if (stunt)
			AddItem(GetPhrase(0x31D));
		else
			AddItem(GetPhrase(0x31E));
		m_itemStates.Add(INGAMEMENU_NONE);
		if (!stunt)
		{
			AddItem(GetPhrase(0x321));
			m_itemStates.Add(INGAMEMENU_CONFIRM_RESTART);
		}
		AddItem(GetPhrase(0x324));
		m_itemStates.Add(INGAMEMENU_SOUND_OPTIONS);
		AddItem(GetPhrase(0x329));
		m_itemStates.Add(INGAMEMENU_CONFIRM_QUIT);
	}
	DrawWindow();
	DrawTitle(GetPhrase(0x31C));

	int move = 0;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_UP))
		move = -1;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_DOWN))
		move = 1;
	m_selectedItem += move;
	if (m_selectedItem < 0)
		m_selectedItem = m_numItems - 1;
	else if (m_selectedItem > m_numItems - 1)
		m_selectedItem = 0;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
		state = m_itemStates[m_selectedItem];
	if (state == INGAMEMENU_PAUSE)
		DrawItems(m_selectedItem, 0.0f, 0.0f, 8.0f);
	return state;
}

// FUNCTION: FLATOUT 0x0045a300
// name: inferred - question before the replay is left
int IngameMenu::UpdateReplayQuit()
{
	int state = INGAMEMENU_REPLAY_QUIT;
	RenderDevice *device = g_renderDevice;
	Font *font = g_fontManager->GetFont("Ingame14");
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	if (m_stateChanged)
	{
		ClearItems();
		AddItem(GetPhrase(0x32B));
		AddItem(GetPhrase(0x32C));
		m_stateChanged = 0;
	}
	if (g_game->m_eventType == EVENTTYPE_STUNT)
	{
		state = INGAMEMENU_RESTART;
		if (!g_scoringManager->m_scoring->IsPlayerLeft() && !g_scoringManager->m_scoring->IsRoundLeft())
			state = INGAMEMENU_RESULTS;
		return state;
	}

	int move = 0;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_UP))
		move = -1;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_DOWN))
		move = 1;
	m_selectedItem += move;
	if (m_selectedItem < 0)
		m_selectedItem = 0;
	else if (m_selectedItem > 1)
		m_selectedItem = 1;

	device->Unk40();
	DrawWindow();
	unsigned int oldColor = font->m_color.m_value;
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = m_unk9C;
	font->SetAlignment(1);
	DrawTitle(GetPhrase(0x32A));
	font->SetAlignment(0);
	DrawItems(m_selectedItem, 0.0f, 0.0f, 8.0f);
	device->Unk44();
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	font->m_color.m_value = oldColor;

	if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
	{
		if (m_selectedItem == 0)
			state = INGAMEMENU_REPLAY;
		else if (!g_scoringManager->m_scoring->m_running && g_game->m_eventType != EVENTTYPE_STUNT && g_game->m_gameMode == GAMEMODE_SINGLEPLAYER)
			state = FinishRace();
		else
			state = INGAMEMENU_QUIT;
	}
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_BACK))
		state = INGAMEMENU_REPLAY;
	if (state == INGAMEMENU_REPLAY)
	{
		g_raceSpeed = m_savedRaceSpeed;
		FSOUND_SetSFXMasterVolume(g_sfxMasterVolume);
		g_sfxMuted = false;
	}
	return state;
}

// FUNCTION: FLATOUT 0x0045a5e0
// name: inferred - items after the profile was saved
int IngameMenu::UpdateAfterSave()
{
	if (m_stateChanged)
	{
		ClearItems();
		if (g_game->m_eventType == EVENTTYPE_STUNT)
			AddItem(GetPhrase(0x31F));
		else
			AddItem(GetPhrase(0x321));
		AddItem(GetPhrase(0x329));
		m_stateChanged = 0;
	}
	DrawWindow();

	int move = 0;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_UP))
		move = -1;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_DOWN))
		move = 1;
	m_selectedItem += move;
	if (m_selectedItem < 0)
		m_selectedItem = 1;
	else if (m_selectedItem > 1)
		m_selectedItem = 0;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
	{
		switch (m_selectedItem)
		{
		case 0:
			return INGAMEMENU_RESTART;
		case 1:
			if (g_game->m_eventType == EVENTTYPE_STUNT && g_game->m_careerMode)
			{
				g_scoringManager->m_scoring->Unk1C();
				return INGAMEMENU_SAVE;
			}
			return INGAMEMENU_QUIT;
		}
	}
	DrawItems(m_selectedItem, 0.0f, 0.0f, 8.0f);
	return INGAMEMENU_AFTER_SAVE;
}

// FUNCTION: FLATOUT 0x0045a770
// name: inferred - items of the pause menu while a player of a stunt event is on the way
int IngameMenu::UpdateStuntPause()
{
	int state = INGAMEMENU_STUNT_PAUSE;
	if (m_stateChanged)
	{
		ClearItems();
		AddItem(GetPhrase(0x31E));
		m_itemStates.Add(INGAMEMENU_NONE);
		AddItem(GetPhrase(0x329));
		m_itemStates.Add(INGAMEMENU_STUNT_CONFIRM_QUIT);
		m_stateChanged = 0;
	}

	int move = 0;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_UP))
		move = -1;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_DOWN))
		move = 1;
	m_selectedItem += move;
	if (m_selectedItem < 0)
		m_selectedItem = m_numItems - 1;
	else if (m_selectedItem > m_numItems - 1)
		m_selectedItem = 0;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
	{
		state = m_itemStates[m_selectedItem];
		if (state == INGAMEMENU_NONE)
			g_race->GetLocalPlayer(0)->m_unk334 = 0;
	}
	if (state == INGAMEMENU_STUNT_PAUSE)
	{
		DrawWindow();
		DrawItems(m_selectedItem, 0.0f, 0.0f, 8.0f);
	}
	return state;
}

// FUNCTION: FLATOUT 0x0045a940
// name: inferred - items after an attempt in a stunt event
int IngameMenu::UpdateStuntFinish()
{
	int out = g_scoringManager->m_scoring->GetResult(g_game->m_unk30 + 1)->IsOut();
	int state;
	if (m_stateChanged)
	{
		m_stateTime = g_application->m_timer.m_time;
		if (out)
			g_race->GetLocalPlayer(0)->m_unk334 = 1;
		g_scoringManager->m_scoring->EnterHighScore();
		ClearItems();
		AddItem(GetPhrase(0x31D));
		AddItem(GetPhrase(0x32D));
		AddItem(GetPhrase(0x329));
		m_stateChanged = 0;
	}
	if (out && g_application->m_timer.m_time <= m_stateTime + 5000)
	{
		Font *font = g_ingameFont14;
		font->m_scaleX = 2.0f * g_screenScaleX;
		font->m_scaleY = 2.0f * g_screenScaleY;
		font->m_color.m_value = 0xFFFFFFFF;
		font->SetAlignment(1);
		font->Draw(512.0f * g_screenScaleX, 384.0f * g_screenScaleY, 0, 0, GetPhrase(0x30D));
		return INGAMEMENU_STUNT_FINISH;
	}
	DrawWindow();

	int move = 0;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_UP))
		move = -1;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_DOWN))
		move = 1;
	m_selectedItem += move;
	if (m_selectedItem < 0)
		m_selectedItem = 2;
	else if (m_selectedItem > 2)
		m_selectedItem = 0;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
	{
		switch (m_selectedItem)
		{
		case 0:
			state = INGAMEMENU_RESTART;
			if (!g_scoringManager->m_scoring->IsPlayerLeft() && !g_scoringManager->m_scoring->IsRoundLeft())
				state = INGAMEMENU_RESULTS;
			return state;
		case 1:
			return INGAMEMENU_START_REPLAY;
		case 2:
			return INGAMEMENU_CONFIRM_QUIT;
		}
	}
	DrawItems(m_selectedItem, 0.0f, 0.0f, 8.0f);
	return INGAMEMENU_STUNT_FINISH;
}

// FUNCTION: FLATOUT 0x0045ac50
// name: inferred - waits for the players, then the race starts with a button
int IngameMenu::UpdateStart()
{
	Font *font = g_fontManager->GetFont("Ingame10");
	const wchar_t *text = NULL;
	int state = INGAMEMENU_START;
	m_stateChanged = 0;
	g_displayAdapter->Unk40();
	font->m_color.m_value = 0xFFFFFFFF;
	DrawWindow();
	float scaleX = g_displayAdapter->m_width * (1.0f / 640.0f);
	float scaleY = g_displayAdapter->m_height * (1.0f / 480.0f);
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	wchar_t title[128];
	wchar_t message[256];
	if ((g_game->m_gameMode == GAMEMODE_SINGLEPLAYER || g_game->m_gameMode == GAMEMODE_SPLITSCREEN) && g_game->m_eventType != EVENTTYPE_STUNT)
	{
		DrawTitle(GetPhrase(0x32E));
		text = GetPhrase(0x332);
		if (g_controllerManager->IsMenuActionPressed(MENUACTION_START) || g_controllerManager->IsMenuActionPressed(MENUACTION_OK))
		{
			state = INGAMEMENU_COUNTDOWN;
			g_race->Unk30();
			g_controllerManager->ClearInput();
		}
	}
	else if (g_game->m_gameMode == GAMEMODE_HOST)
	{
		if (g_session->GetNumConnectedPlayers() < 2)
		{
			swprintf(message, L"%s %s", GetPhrase(0x33C), GetPhrase(0x335));
			text = message;
			if (g_controllerManager->IsMenuActionPressed(MENUACTION_START) || g_controllerManager->IsMenuActionPressed(MENUACTION_OK))
			{
				state = INGAMEMENU_QUIT;
				g_race->Unk30();
				g_controllerManager->ClearInput();
				g_session->Unk8(1);
			}
		}
		else if (g_race->Unk2C())
		{
			DrawTitle(GetPhrase(0x32E));
			text = GetPhrase(0x332);
			if (g_controllerManager->IsMenuActionPressed(MENUACTION_START) || g_controllerManager->IsMenuActionPressed(MENUACTION_OK))
			{
				state = INGAMEMENU_COUNTDOWN;
				g_race->Unk30();
				g_controllerManager->ClearInput();
			}
		}
		else
			text = GetPhrase(0x339);
	}
	else if (g_game->m_gameMode == GAMEMODE_JOIN)
	{
		if (g_network->HostIsConnected())
		{
			text = GetPhrase(0x33A);
			if (g_race->m_unk1E254)
			{
				state = INGAMEMENU_COUNTDOWN;
				g_controllerManager->ClearInput();
			}
		}
		else
		{
			swprintf(message, L"%s %s", GetPhrase(0x33B), GetPhrase(0x335));
			text = message;
			if (g_controllerManager->IsMenuActionPressed(MENUACTION_START) || g_controllerManager->IsMenuActionPressed(MENUACTION_OK))
			{
				state = INGAMEMENU_QUIT;
				g_race->Unk30();
				g_controllerManager->ClearInput();
				g_session->Unk8(1);
			}
		}
	}
	else if (g_game->m_eventType == EVENTTYPE_STUNT)
	{
		m_unk58 = 0;
		if (g_race->Unk2C())
		{
			swprintf(title, L"%s - %s %d", g_game->m_stuntModePlayerNames[g_scoringManager->m_scoring->GetCurrentPlayer()], GetPhrase(0x32F),
				g_scoringManager->m_scoring->GetCurrentRound() + 1);
			DrawTitle(title);
			text = GetPhrase(0x332);
			if (g_controllerManager->IsMenuActionPressed(MENUACTION_START) || g_controllerManager->IsMenuActionPressed(MENUACTION_OK))
			{
				state = INGAMEMENU_COUNTDOWN;
				g_race->Unk30();
				g_controllerManager->ClearInput();
			}
		}
	}

	float width = GetSymbolTextWidth(font, text, -1, NULL);
	DrawSymbolText(scaleX * 312.0f - width * 0.5f, scaleY * 272.0f - font->m_lineHeight * font->m_scaleY * 0.5f, font, text, -1, NULL);
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	g_displayAdapter->Unk44();
	return state;
}

// FUNCTION: FLATOUT 0x0045b060
// name: inferred - rules of a derby or stunt event before it starts
int IngameMenu::UpdateInfo()
{
	if (m_stateChanged)
	{
		m_stateChanged = 0;
		g_scoringManager->m_scoring->m_unk18 = 1;
	}
	if (g_game->m_eventType == EVENTTYPE_DERBY)
		DrawDerbyInfo();
	else
	{
		switch (g_game->m_subEventType)
		{
		case SUBEVENTTYPE_STUNT_LONGJUMP:
			DrawLongJumpInfo();
			break;
		case SUBEVENTTYPE_STUNT_DARTS:
			DrawDartsInfo();
			break;
		case SUBEVENTTYPE_STUNT_BOWLING:
			DrawBowlingInfo();
			break;
		case SUBEVENTTYPE_STUNT_CLOWN:
			DrawClownInfo();
			break;
		case SUBEVENTTYPE_STUNT_CURLING:
			DrawCurlingInfo();
			break;
		case SUBEVENTTYPE_STUNT_HIGHJUMP:
			DrawHighJumpInfo();
			break;
		}
	}
	int state;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_START) || g_controllerManager->IsMenuActionPressed(MENUACTION_OK))
	{
		g_scoringManager->m_scoring->m_unk18 = 0;
		m_infoShown = 1;
		state = INGAMEMENU_START;
	}
	else
		state = INGAMEMENU_INFO;
	return state;
}

// FUNCTION: FLATOUT 0x0045b150
// name: inferred - "three", "two", "one" and "go", each grows and fades for a second
int IngameMenu::UpdateCountdown()
{
	int time = g_race->m_unk1E24C + 3000;
	m_stateChanged = 0;
	if (time < 0 || time >= 4000)
		return INGAMEMENU_NONE;

	int number = time / 1000;
	float part = (time % 1000) * 0.001f;
	if (number != g_countdownNumber)
		g_countdownNumber = number;
	RenderDevice *device = g_renderDevice;
	device->SetMaterial(&m_startItemsMaterial);
	Quad quad;
	quad.m_color.m_value = ((unsigned int)((1.0f - part) * 255.0f) << 24) | 0xFFFFFF;
	float screenWidth = (float)device->m_width;
	float screenHeight = (float)device->m_height;
	float centerX = screenWidth * 0.5f;
	float centerY = screenHeight * 0.5f;
	float scale = powf(centerY, part) + centerY;
	quad.m_sourceLeft = m_startItems[number].x;
	quad.m_sourceTop = m_startItems[number].y;
	quad.m_sourceRight = m_startItems[number].z;
	quad.m_sourceBottom = m_startItems[number].w;
	float scaleX = screenWidth * (1.0f / 640.0f);
	float scaleY = screenHeight * (1.0f / 480.0f);
	float halfWidth = scaleX * m_startItemSizes[number].x * 0.5f;
	float halfHeight = scaleY * m_startItemSizes[number].y * 0.5f;
	quad.m_left = centerX - halfWidth;
	quad.m_top = scale - halfHeight;
	quad.m_right = halfWidth + centerX;
	quad.m_bottom = halfHeight + scale;
	device->DrawQuad(quad);
	return INGAMEMENU_COUNTDOWN;
}

// FUNCTION: FLATOUT 0x0045b430
// name: inferred - winner or loser of a derby, the results follow after five seconds or a button
int IngameMenu::UpdateFinish()
{
	int state = INGAMEMENU_FINISH;
	if (g_game->m_eventType == EVENTTYPE_STUNT)
		return INGAMEMENU_STUNT_FINISH;
	if (m_stateChanged)
	{
		m_stateTime = g_application->m_timer.m_time;
		m_stateChanged = 0;
		g_scoringManager->m_scoring->EnterHighScore();
	}
	if ((g_game->m_gameMode == GAMEMODE_HOST || g_game->m_gameMode == GAMEMODE_JOIN) && g_session->m_raceStarted
		&& g_scoringManager->IsEveryoneFinished() && !g_session->Unk451ab0())
		g_session->Unk8(0);
	if (g_application->m_timer.m_time - m_stateTime > 5000)
		return INGAMEMENU_RESULTS;

	Font *font = g_ingameFont14;
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->SetAlignment(1);
	font->m_scaleX = 2.0f * g_screenScaleX;
	font->m_scaleY = 2.0f * g_screenScaleY;
	font->m_color.m_value = 0xFFFFFFFF;
	if (g_game->m_eventType == EVENTTYPE_DERBY)
	{
		Player *player = g_race->GetLocalPlayer(0);
		if (g_scoringManager->m_scoring->GetResult(player->m_index)->IsOut())
			font->DrawFormatted(512.0f * g_screenScaleX, 384.0f * g_screenScaleY, GetPhrase(0x36B));
		else if (g_game->m_gameMode == GAMEMODE_HOST || g_game->m_gameMode == GAMEMODE_JOIN)
		{
			player = g_race->GetLocalPlayer(0);
			if (g_scoringManager->m_scoring->GetResult(player->m_index)->m_position == 1)
				font->DrawFormatted(512.0f * g_screenScaleX, 384.0f * g_screenScaleY, GetPhrase(0x36C));
		}
		else
			font->DrawFormatted(512.0f * g_screenScaleX, 384.0f * g_screenScaleY, GetPhrase(0x36C));
	}
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
		state = INGAMEMENU_RESULTS;
	return state;
}

// FUNCTION: FLATOUT 0x0045b650
// name: inferred - gives out the results of the race, the profile is saved next
int IngameMenu::FinishRace()
{
	g_scoringManager->m_scoring->Unk1C();
	return INGAMEMENU_SAVE;
}

// FUNCTION: FLATOUT 0x0045ce10
// name: inferred - saves the profile of the player
int IngameMenu::UpdateSave()
{
	int state = INGAMEMENU_SAVE;
	PlayerProfile *profile = &g_game->m_profile;
	if (m_stateChanged)
	{
		m_stateTime = g_application->m_timer.m_time;
		m_stateChanged = 0;
		g_game->StartSavePlayerProfile(profile->m_data.m_autosaveSlot);
	}
	g_game->AdvanceSaveFlow();
	if (g_game->m_saveFlowState == SAVEFLOW_NONE)
	{
		if (g_game->m_saveFlowResult == SAVEFLOW_OK)
		{
			if (g_game->m_eventType == EVENTTYPE_STUNT && !g_game->m_careerMode)
				state = INGAMEMENU_AFTER_SAVE;
			else if (g_game->m_gameMode == GAMEMODE_SINGLEPLAYER && g_game->m_eventType != EVENTTYPE_STUNT && !g_game->m_careerMode)
				state = INGAMEMENU_AFTER_SAVE;
			else
				state = INGAMEMENU_QUIT;
		}
		else if (g_game->m_saveFlowResult == SAVEFLOW_USER_BACK)
			g_game->StartSavePlayerProfile(profile->m_data.m_autosaveSlot);
	}
	return state;
}

// FUNCTION: FLATOUT 0x0045cf00
// name: inferred - question before the race is left
int IngameMenu::UpdateConfirmQuit()
{
	int state = INGAMEMENU_CONFIRM_QUIT;
	RenderDevice *device = g_renderDevice;
	Font *font = g_fontManager->GetFont("Ingame12");
	if (m_stateChanged)
	{
		ClearItems();
		AddItem(GetPhrase(0x32B));
		AddItem(GetPhrase(0x32C));
		m_stateChanged = 0;
	}

	int move = 0;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_UP))
		move = -1;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_DOWN))
		move = 1;
	m_selectedItem += move;
	if (m_selectedItem < 0)
		m_selectedItem = 0;
	else if (m_selectedItem > 1)
		m_selectedItem = 1;

	device->Unk40();
	DrawWindow();
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	unsigned int oldColor = font->m_color.m_value;
	float scaleX = g_displayAdapter->m_width * (1.0f / 640.0f);
	float scaleY = g_displayAdapter->m_height * (1.0f / 480.0f);
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = m_unk9C;
	unsigned int alignment = font->GetAlignment();
	font->SetAlignment(0);
	float lineHeight = scaleY * font->m_lineHeight;
	float y = scaleY * 228.0f;
	DrawTitle(GetPhrase(0x32A));
	DrawItems(m_selectedItem, 0.0f, 0.0f, 8.0f);
	if (g_scoringManager->m_scoring->m_running || g_game->m_eventType == EVENTTYPE_STUNT)
	{
		font->m_color.m_value = g_palette[12];
		y += lineHeight * 3.0f + scaleY * 6.0f;
		font->DrawWrapped(scaleX * 193.0f, y, scaleX * 220.0f, GetPhrase(0x307));
	}
	device->Unk44();
	font->SetAlignment(alignment);
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	font->m_color.m_value = oldColor;

	if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
	{
		if (m_selectedItem == 0)
		{
			if (g_game->m_eventType == EVENTTYPE_STUNT && (g_scoringManager->m_scoring->GetResult(g_game->m_unk30 + 1)->IsFinished()
				|| g_scoringManager->m_scoring->GetResult(g_game->m_unk30 + 1)->IsOut()))
				state = INGAMEMENU_STUNT_FINISH;
			else
				state = INGAMEMENU_PAUSE;
		}
		else
			state = QuitRace();
	}
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_BACK))
		return INGAMEMENU_PAUSE;
	return state;
}

// FUNCTION: FLATOUT 0x0045d240
// name: inferred - a finished race of one player gives out its results first
int IngameMenu::QuitRace()
{
	if (!g_scoringManager->m_scoring->m_running && (g_game->m_eventType != EVENTTYPE_STUNT || g_game->m_careerMode)
		&& g_game->m_gameMode == GAMEMODE_SINGLEPLAYER)
	{
		g_scoringManager->m_scoring->Unk1C();
		return INGAMEMENU_SAVE;
	}
	return INGAMEMENU_QUIT;
}

// FUNCTION: FLATOUT 0x0045d280
// name: inferred - question before the race starts again
int IngameMenu::UpdateConfirmRestart()
{
	int state = INGAMEMENU_CONFIRM_RESTART;
	RenderDevice *device = g_renderDevice;
	Font *font = g_fontManager->GetFont("Ingame12");
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	if (m_stateChanged)
	{
		ClearItems();
		AddItem(GetPhrase(0x32B));
		AddItem(GetPhrase(0x32C));
		m_stateChanged = 0;
	}

	int move = 0;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_UP))
		move = -1;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_DOWN))
		move = 1;
	m_selectedItem += move;
	if (m_selectedItem < 0)
		m_selectedItem = 0;
	else if (m_selectedItem > 1)
		m_selectedItem = 1;

	device->Unk40();
	DrawWindow();
	float lineHeight = scaleY * font->m_lineHeight;
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	unsigned int oldColor = font->m_color.m_value;
	float y = scaleY * 228.0f;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = m_unk9C;
	font->SetAlignment(0);
	const wchar_t *title = GetPhrase(0x322);
	if (g_game->m_subEventType == SUBEVENTTYPE_RACE_TIMETRIAL)
		title = GetPhrase(0x323);
	DrawTitle(title);
	DrawItems(m_selectedItem, 0.0f, 0.0f, 8.0f);
	font->m_color.m_value = g_palette[12];
	y += lineHeight * 3.0f + scaleY * 6.0f;
	font->DrawWrapped(scaleX * 193.0f, y, scaleX * 220.0f, GetPhrase(0x307));
	device->Unk44();
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	font->m_color.m_value = oldColor;

	if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
	{
		if (m_selectedItem == 0)
			state = INGAMEMENU_PAUSE;
		else if (!g_scoringManager->m_scoring->m_running && g_game->m_eventType != EVENTTYPE_STUNT && g_game->m_gameMode == GAMEMODE_SINGLEPLAYER)
		{
			g_scoringManager->m_scoring->Unk1C();
			state = INGAMEMENU_SAVE;
		}
		else
			state = INGAMEMENU_RESTART;
	}
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_BACK))
		return INGAMEMENU_PAUSE;
	return state;
}

// FUNCTION: FLATOUT 0x0045d590
// name: inferred - buttons of the replay: eject, stop, slow motion, play or pause, fast forward
int IngameMenu::UpdateReplay()
{
	RenderDevice *device = g_renderDevice;
	int state = INGAMEMENU_REPLAY;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
	{
		switch (m_replayButton)
		{
		case 0:
			m_savedRaceSpeed = g_raceSpeed;
			g_raceSpeed = RACESPEED_STOPPED;
			FSOUND_SetSFXMasterVolume(0);
			g_sfxMuted = true;
			if (g_game->m_gameMode == GAMEMODE_SINGLEPLAYER && g_game->m_eventType != EVENTTYPE_STUNT && !g_game->m_careerMode)
				state = FinishRace();
			else
				state = INGAMEMENU_REPLAY_QUIT;
			break;
		case 1:
			state = INGAMEMENU_START_REPLAY;
			break;
		case 2:
			g_raceSpeed = RACESPEED_SLOW;
			m_unk68 = 0;
			break;
		case 3:
			g_raceSpeed = g_raceSpeed == RACESPEED_NORMAL ? RACESPEED_STOPPED : RACESPEED_NORMAL;
			if (g_raceSpeed == RACESPEED_STOPPED)
			{
				m_unk68 = 1;
				FSOUND_SetSFXMasterVolume(0);
				g_sfxMuted = true;
			}
			else
			{
				FSOUND_SetSFXMasterVolume(g_sfxMasterVolume);
				g_sfxMuted = false;
				m_unk68 = 0;
			}
			break;
		case 4:
			g_raceSpeed = RACESPEED_FAST;
			m_unk68 = 0;
			break;
		}
	}
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_BACK))
	{
		m_savedRaceSpeed = g_raceSpeed;
		g_raceSpeed = RACESPEED_STOPPED;
		FSOUND_SetSFXMasterVolume(0);
		g_sfxMuted = true;
		if (g_game->m_gameMode == GAMEMODE_SINGLEPLAYER && g_game->m_eventType != EVENTTYPE_STUNT && !g_game->m_careerMode)
		{
			g_scoringManager->m_scoring->Unk1C();
			state = INGAMEMENU_SAVE;
		}
		else
			state = INGAMEMENU_REPLAY_QUIT;
	}
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_LEFT) && m_replayButton != 0)
		m_replayButton--;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_RIGHT) && m_replayButton != 4)
		m_replayButton++;

	device->Unk40();
	device->SetMaterial(m_itemsMaterial);
	Quad quad;
	quad.m_color.m_value = 0xFFFFFFFF;
	float texelWidth = 1.0f / m_itemsSize.x;
	quad.m_sourceLeft = texelWidth * m_barArea.x;
	float texelHeight = 1.0f / m_itemsSize.y;
	quad.m_sourceTop = texelHeight * m_barArea.y;
	quad.m_sourceRight = texelWidth * m_barArea.z + quad.m_sourceLeft;
	quad.m_sourceBottom = texelHeight * m_barArea.w + quad.m_sourceTop;
	quad.m_left = scaleX * 512.0f;
	quad.m_right = scaleX * m_barArea.z + quad.m_left;
	quad.m_top = scaleY * 424.0f;
	quad.m_bottom = scaleY * m_barArea.w + quad.m_top;
	device->DrawQuad(quad);

	int button = m_replayButton;
	float sourceX, sourceY;
	if (button == 0)
	{
		sourceX = m_ejectOn.x;
		sourceY = m_ejectOn.y;
	}
	else
	{
		sourceX = m_ejectOff.x;
		sourceY = m_ejectOff.y;
	}
	SetButtonSource(quad, texelWidth, texelHeight, sourceX, sourceY);
	quad.m_left = scaleX * 518.0f;
	quad.m_top = scaleY * 425.0f;
	quad.m_right = scaleX * m_buttonSize.x + quad.m_left;
	quad.m_bottom = scaleY * m_buttonSize.y + quad.m_top;
	device->DrawQuad(quad);

	if (button == 1)
	{
		sourceX = m_stopOn.x;
		sourceY = m_stopOn.y;
	}
	else
	{
		sourceX = m_stopOff.x;
		sourceY = m_stopOff.y;
	}
	SetButtonSource(quad, texelWidth, texelHeight, sourceX, sourceY);
	quad.m_left = scaleX * 540.0f;
	quad.m_top = scaleY * 425.0f;
	quad.m_right = scaleX * m_buttonSize.x + quad.m_left;
	quad.m_bottom = scaleY * m_buttonSize.y + quad.m_top;
	device->DrawQuad(quad);

	if (button == 2)
	{
		sourceX = m_slowMotionOn.x;
		sourceY = m_slowMotionOn.y;
	}
	else
	{
		sourceX = m_slowMotionOff.x;
		sourceY = m_slowMotionOff.y;
	}
	SetButtonSource(quad, texelWidth, texelHeight, sourceX, sourceY);
	quad.m_left = scaleX * 562.0f;
	quad.m_top = scaleY * 425.0f;
	quad.m_right = scaleX * m_buttonSize.x + quad.m_left;
	quad.m_bottom = scaleY * m_buttonSize.y + quad.m_top;
	device->DrawQuad(quad);

	if (button == 3)
	{
		if (g_raceSpeed != RACESPEED_NORMAL)
		{
			sourceX = m_playOn.x;
			sourceY = m_playOn.y;
		}
		else
		{
			sourceX = m_pauseOn.x;
			sourceY = m_pauseOn.y;
		}
	}
	else
	{
		if (g_raceSpeed != RACESPEED_NORMAL)
		{
			sourceX = m_playOff.x;
			sourceY = m_playOff.y;
		}
		else
		{
			sourceX = m_pauseOff.x;
			sourceY = m_pauseOff.y;
		}
	}
	SetButtonSource(quad, texelWidth, texelHeight, sourceX, sourceY);
	quad.m_left = scaleX * 584.0f;
	quad.m_top = scaleY * 425.0f;
	quad.m_right = scaleX * m_buttonSize.x + quad.m_left;
	quad.m_bottom = scaleY * m_buttonSize.y + quad.m_top;
	device->DrawQuad(quad);

	if (button == 4)
	{
		sourceX = m_fastForwardOn.x;
		sourceY = m_fastForwardOn.y;
	}
	else
	{
		sourceX = m_fastForwardOff.x;
		sourceY = m_fastForwardOff.y;
	}
	SetButtonSource(quad, texelWidth, texelHeight, sourceX, sourceY);
	quad.m_left = scaleX * 606.0f;
	quad.m_top = scaleY * 425.0f;
	quad.m_right = scaleX * m_buttonSize.x + quad.m_left;
	quad.m_bottom = scaleY * m_buttonSize.y + quad.m_top;
	device->DrawQuad(quad);
	device->Unk44();
	return state;
}

// FUNCTION: FLATOUT 0x0045db60
// name: inferred - volume of the music and of the sounds in a race
int IngameMenu::UpdateSoundOptions()
{
	int state = INGAMEMENU_SOUND_OPTIONS;
	float scaleX = g_renderDevice->m_width * (1.0f / 640.0f);
	float scaleY = g_renderDevice->m_height * (1.0f / 480.0f);
	if (m_stateChanged)
	{
		m_savedMusicVolume = g_settings.m_ingameMusicVolume;
		m_savedSfxVolume = g_settings.m_ingameSfxVolume;
		ClearItems();
		AddItem(GetPhrase(0x326));
		AddItem(GetPhrase(0x327));
		m_stateChanged = 0;
	}

	int move = 0;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_UP))
		move = -1;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_DOWN))
		move = 1;
	m_selectedItem += move;
	if (m_selectedItem < 0)
		m_selectedItem = 1;
	else if (m_selectedItem > 1)
		m_selectedItem = 0;

	int change = 0;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_LEFT))
		change = -1;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_RIGHT))
		change = 1;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_START) || g_controllerManager->IsMenuActionPressed(MENUACTION_OK))
		state = INGAMEMENU_PAUSE;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_BACK))
		state = INGAMEMENU_PAUSE;

	switch (m_selectedItem)
	{
	case 1:
		g_settings.m_ingameSfxVolume += change * 10;
		if (g_settings.m_ingameSfxVolume > 100)
			g_settings.m_ingameSfxVolume = 100;
		else if (g_settings.m_ingameSfxVolume < 0)
			g_settings.m_ingameSfxVolume = 0;
		break;
	case 0:
		g_settings.m_ingameMusicVolume += change * 10;
		if (g_settings.m_ingameMusicVolume > 100)
			g_settings.m_ingameMusicVolume = 100;
		else if (g_settings.m_ingameMusicVolume < 0)
			g_settings.m_ingameMusicVolume = 0;
		break;
	}

	DrawWindow();
	DrawTitle(GetPhrase(0x325));
	DrawItems(m_selectedItem, scaleX * 184.0f, scaleY * 223.0f, 25.0f);
	float x = scaleX * 246.0f;
	DrawSoundBar(x, scaleY * 245.0f, g_settings.m_ingameMusicVolume * 0.01f);
	DrawSoundBar(x, scaleY * 293.0f, g_settings.m_ingameSfxVolume * 0.01f);
	Font *font = g_fontManager->GetFont("Ingame10");
	unsigned int alignment = font->GetAlignment();
	font->SetAlignment(alignment);
	return state;
}

// FUNCTION: FLATOUT 0x0045de50
// name: inferred - bar with a frame, value from 0 to 1
void IngameMenu::DrawSoundBar(float x, float y, float value)
{
	RenderDevice *device = g_renderDevice;
	device->Unk40();
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	Quad quad;
	quad.m_color.m_value = 0xFFFFFFFF;
	float texelWidth = 1.0f / m_itemsSize.x;
	quad.m_sourceLeft = texelWidth * m_soundBarArea.x;
	float texelHeight = 1.0f / m_itemsSize.y;
	quad.m_sourceTop = texelHeight * m_soundBarArea.y;
	quad.m_sourceRight = (m_soundBarArea.z + m_soundBarArea.x) * texelWidth * value;
	quad.m_sourceBottom = (m_soundBarArea.w + m_soundBarArea.y) * texelHeight;
	float borderX = (m_soundFrameArea.z - m_soundBarArea.z) * 0.5f;
	float borderY = (m_soundFrameArea.w - m_soundBarArea.w) * 0.5f;
	quad.m_left = borderX * scaleX + x;
	quad.m_top = borderY * scaleY + y;
	quad.m_right = scaleX * m_soundBarArea.z * value + quad.m_left;
	quad.m_bottom = scaleY * m_soundBarArea.w + quad.m_top;
	device->SetMaterial(m_itemsMaterial);
	device->DrawQuad(quad);

	float frameTexelWidth = 1.0f / m_itemsSize.x;
	float frameTexelHeight = 1.0f / m_itemsSize.y;
	quad.m_sourceLeft = frameTexelWidth * m_soundFrameArea.x;
	quad.m_sourceTop = frameTexelHeight * m_soundFrameArea.y;
	quad.m_sourceRight = frameTexelWidth * m_soundFrameArea.z + quad.m_sourceLeft;
	quad.m_sourceBottom = frameTexelHeight * m_soundFrameArea.w + quad.m_sourceTop;
	quad.m_left = x;
	quad.m_top = y;
	quad.m_right = scaleX * m_soundFrameArea.z + x;
	quad.m_bottom = scaleY * m_soundFrameArea.w + y;
	device->DrawQuad(quad);
	device->Unk44();
}

// FUNCTION: FLATOUT 0x0045e000
// name: inferred - half transparent black behind the rules of an event
void IngameMenu::DrawBackground(float x, float y, float width, float height)
{
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	Quad quad;
	quad.m_left = scaleX * x;
	quad.m_top = scaleY * y;
	quad.m_right = scaleX * width + quad.m_left;
	quad.m_bottom = scaleY * height + quad.m_top;
	quad.m_color.m_value = 0x7F000000;
	quad.m_sourceLeft = 0.0f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 1.0f;
	quad.m_sourceBottom = 1.0f;
	device->SetMaterial(m_emptyMaterial);
	device->DrawQuad(quad);
	device->Unk44();
}

// FUNCTION: FLATOUT 0x0045e0c0
// name: inferred - headline in the window of the menu
void IngameMenu::DrawTitle(const wchar_t *text)
{
	Font *font = g_fontManager->GetFont("Ingame14");
	float scaleX = g_renderDevice->m_width * (1.0f / 640.0f);
	float scaleY = g_renderDevice->m_height * (1.0f / 480.0f);
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->SetAlignment(0);
	unsigned int oldColor = font->m_color.m_value;
	font->m_color.m_value = g_palette[13];
	font->Draw(scaleX * 178.0f, scaleY * 185.0f, 0, 0, text);
	font->m_color.m_value = oldColor;
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
}

// FUNCTION: FLATOUT 0x0045e160
// name: inferred - picture "ingame_window" behind the items
void IngameMenu::DrawWindow()
{
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	Quad quad;
	quad.m_color.m_value = 0xFFFFFFFF;
	float texelWidth = 1.0f / m_itemsSize.x;
	quad.m_sourceLeft = texelWidth * m_windowArea.x;
	float texelHeight = 1.0f / m_itemsSize.y;
	quad.m_sourceTop = texelHeight * m_windowArea.y;
	quad.m_sourceRight = texelWidth * m_windowArea.z;
	quad.m_sourceBottom = texelHeight * m_windowArea.w;
	quad.m_left = scaleX * 169.0f;
	quad.m_top = scaleY * 182.0f;
	quad.m_right = scaleX * 317.0f + quad.m_left;
	quad.m_bottom = scaleY * 180.0f + quad.m_top;
	device->SetMaterial(m_itemsMaterial);
	device->DrawQuad(quad);
	device->Unk44();
}

// FUNCTION: FLATOUT 0x0045e240
// name: inferred - returns the index of the new item
int IngameMenu::AddItem(const wchar_t *text)
{
	m_items.Add(text);
	m_numItems++;
	return m_numItems - 1;
}

// FUNCTION: FLATOUT 0x0045e280
// name: inferred - the items below each other, the selected one pulses between two colours
void IngameMenu::DrawItems(int selected, float x, float y, float spacing)
{
	Font *font = g_fontManager->GetFont("Ingame12");
	float scaleX = g_renderDevice->m_width * (1.0f / 640.0f);
	float scaleY = g_renderDevice->m_height * (1.0f / 480.0f);
	if (x == 0.0f)
		x = scaleX * 193.0f;
	if (y == 0.0f)
		y = 223.0f * scaleY;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	spacing = scaleY * spacing;
	float part = (cosf((g_race->m_unk1E250 & 0x3FF) * (6.2831853f / 1024.0f) - 1.5707964f) + 1.0f) * 0.5f;
	unsigned int from = g_palette[4];
	unsigned int to = g_palette[5];
	float rest = 1.0f - part;
	unsigned int red = (unsigned int)(((from >> 16) & 0xFF) * rest + ((to >> 16) & 0xFF) * part);
	unsigned int green = (unsigned int)(((from >> 8) & 0xFF) * rest + ((to >> 8) & 0xFF) * part);
	unsigned int blue = (unsigned int)((from & 0xFF) * rest + (to & 0xFF) * part);
	unsigned int color = ((((red & 0xFF) << 8) | (green & 0xFF)) << 8) | (from & 0xFF000000) | (blue & 0xFF);
	unsigned int normalColor = g_palette[5];
	for (int i = 0; i < m_numItems; i++)
	{
		Font *itemFont = g_fontManager->GetFont("Ingame10");
		itemFont->m_scaleX = g_renderDevice->m_width * (1.0f / 640.0f);
		itemFont->m_scaleY = g_renderDevice->m_height * (1.0f / 480.0f);
		float width = 0.0f;
		float height = 0.0f;
		itemFont->GetTextSize(m_items[i], &width, &height, 0);
		font->m_color.m_value = i == selected ? color : normalColor;
		font->Draw(x, y, 0, 0, m_items[i]);
		y = height + y + spacing;
	}
}

// FUNCTION: FLATOUT 0x0045e510
// name: inferred - what the first seven places of a derby or stunt event need and earn
void IngameMenu::DrawScoreTable()
{
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	if (g_game->m_eventType == EVENTTYPE_STUNT)
	{
		Quad quad;
		quad.m_left = scaleX * m_stuntImageArea.x;
		quad.m_top = scaleY * m_stuntImageArea.y;
		quad.m_right = scaleX * m_stuntImageArea.z + quad.m_left;
		quad.m_bottom = scaleY * m_stuntImageArea.w + quad.m_top;
		quad.m_sourceLeft = 0.0f;
		quad.m_sourceTop = 0.0f;
		quad.m_sourceRight = 1.0f;
		quad.m_sourceBottom = 1.0f;
		quad.m_color.m_value = 0xFFFFFFFF;
		device->SetMaterial(m_stuntImageMaterial);
		device->DrawQuad(quad);
	}

	Font *font = g_fontManager->GetFont("Ingame18");
	unsigned int alignment = font->GetAlignment();
	unsigned int oldColor = font->m_color.m_value;
	font->SetAlignment(0);
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[10];
	font->Draw(scaleX * m_scoreTitlePosition.x, scaleY * m_scoreTitlePosition.y, 0, 0, GetPhrase(0x369));
	font->m_color.m_value = oldColor;
	font->SetAlignment(alignment);

	font = g_fontManager->GetFont("Ingame12");
	float y = scaleY * 286.0f;
	oldColor = font->m_color.m_value;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	if (g_game->m_subEventType != SUBEVENTTYPE_STUNT_CLOWN)
	{
		for (int i = 0; i < 7; i++)
		{
			wchar_t score[128];
			wchar_t money[128];
			swprintf(score, L"");
			swprintf(money, L"");
			int value = g_game->m_unk5C0[i];
			if (value > 0)
			{
				if (g_game->m_eventType == EVENTTYPE_DERBY)
				{
					swprintf(score, L"%d. %02d'%02d''%02d", i + 1, value / 60, value % 60, 0);
					swprintf(money, L"$%d", g_game->m_unk5DC[i]);
				}
				else
				{
					switch (g_game->m_subEventType)
					{
					case SUBEVENTTYPE_STUNT_LONGJUMP:
					case SUBEVENTTYPE_STUNT_HIGHJUMP:
						swprintf(score, L"%d %s", value, GetPhrase(PHRASE_METERS));
						swprintf(money, L"$%d", g_game->m_unk5DC[i]);
						break;
					case SUBEVENTTYPE_STUNT_DARTS:
					case SUBEVENTTYPE_STUNT_CURLING:
					case SUBEVENTTYPE_STUNT_BOWLING:
						swprintf(score, L"%d %s", value, GetPhrase(PHRASE_POINTS));
						swprintf(money, L"$%d", g_game->m_unk5DC[i]);
						break;
					case SUBEVENTTYPE_STUNT_CLOWN:
						swprintf(score, L"");
						swprintf(money, L"$%d", g_game->m_unk5DC[i]);
						break;
					}
				}
				font->m_color.m_value = g_palette[5];
				font->Draw(scaleX * 56.0f, y, 0, 0, score);
				font->m_color.m_value = g_palette[9];
				font->Draw(scaleX * 165.0f, y, 0, 0, money);
				y += scaleY * 19.0f;
			}
		}
	}
	font->m_color.m_value = oldColor;
	device->Unk44();
}

// FUNCTION: FLATOUT 0x0045e890
// name: inferred - rules of a derby
void IngameMenu::DrawDerbyInfo()
{
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	DrawBackground(0.0f, 0.0f, 640.0f, 480.0f);
	DrawResultBar(0.0f);
	DrawResultBar(243.0f);
	Font *font = g_fontManager->GetFont("Ingame18");
	unsigned int alignment = font->GetAlignment();
	font->SetAlignment(0);
	unsigned int oldColor = font->m_color.m_value;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[10];
	font->Draw(scaleX * m_infoTitlePosition.x, scaleY * m_infoTitlePosition.y, 0, 0, GetPhrase(0x36D));
	font->m_color.m_value = oldColor;
	font->SetAlignment(alignment);

	font = g_fontManager->GetFont("Ingame10");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[5];
	font->DrawWrapped(scaleX * m_infoTextPosition.x, scaleY * m_infoTextPosition.y, scaleX * 500.0f, GetPhrase(0x36E));
	if (g_game->m_careerMode)
		DrawScoreTable();
	DrawInfoMeter();
	DrawSymbolText(scaleX * 441.0f, scaleY * 412.0f, font, NULL, SYMBOL_XBOX_A, GetPhrase(0x36A));
	device->Unk44();
}

// FUNCTION: FLATOUT 0x0045ea70
// name: inferred - rules of the long jump
void IngameMenu::DrawLongJumpInfo()
{
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	DrawBackground(0.0f, 0.0f, 640.0f, 480.0f);
	DrawResultBar(0.0f);
	DrawResultBar(243.0f);
	Font *font = g_fontManager->GetFont("Ingame18");
	unsigned int oldColor = font->m_color.m_value;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[10];
	font->Draw(scaleX * m_infoTitlePosition.x, scaleY * m_infoTitlePosition.y, 0, 0, GetPhrase(0x370));
	font->m_color.m_value = oldColor;

	font = g_fontManager->GetFont("Ingame10");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[5];
	font->DrawWrapped(scaleX * m_infoTextPosition.x, scaleY * m_infoTextPosition.y, scaleX * 500.0f, GetPhrase(0x303));
	if (g_game->m_careerMode)
		DrawScoreTable();
	DrawInfoMeter();
	font = g_fontManager->GetFont("Ingame10");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[5];
	DrawSymbolText(scaleX * 441.0f, scaleY * 412.0f, font, NULL, SYMBOL_XBOX_A, GetPhrase(0x36A));
	device->Unk44();
}

// FUNCTION: FLATOUT 0x0045ec60
// name: inferred - rules of the darts event
void IngameMenu::DrawDartsInfo()
{
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	DrawBackground(0.0f, 0.0f, 640.0f, 480.0f);
	DrawResultBar(0.0f);
	DrawResultBar(243.0f);
	Font *font = g_fontManager->GetFont("Ingame18");
	unsigned int oldColor = font->m_color.m_value;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[10];
	font->Draw(scaleX * m_infoTitlePosition.x, scaleY * m_infoTitlePosition.y, 0, 0, GetPhrase(0x371));
	font->m_color.m_value = oldColor;

	font = g_fontManager->GetFont("Ingame10");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[5];
	font->DrawWrapped(scaleX * m_infoTextPosition.x, scaleY * m_infoTextPosition.y, scaleX * 500.0f, GetPhrase(0x301));
	if (g_game->m_careerMode)
		DrawScoreTable();
	DrawInfoMeter();
	DrawSymbolText(scaleX * 441.0f, scaleY * 412.0f, font, NULL, SYMBOL_XBOX_A, GetPhrase(0x36A));
	device->Unk44();
}

// FUNCTION: FLATOUT 0x0045ee20
// name: inferred - rules of the bowling event
void IngameMenu::DrawBowlingInfo()
{
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	DrawBackground(0.0f, 0.0f, 640.0f, 480.0f);
	DrawResultBar(0.0f);
	DrawResultBar(243.0f);
	Font *font = g_fontManager->GetFont("Ingame18");
	unsigned int oldColor = font->m_color.m_value;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[10];
	font->Draw(scaleX * m_infoTitlePosition.x, scaleY * m_infoTitlePosition.y, 0, 0, GetPhrase(0x372));
	font->m_color.m_value = oldColor;

	font = g_fontManager->GetFont("Ingame10");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[5];
	font->DrawWrapped(scaleX * m_infoTextPosition.x, scaleY * m_infoTextPosition.y, scaleX * 500.0f, GetPhrase(0x2FF));
	if (g_game->m_careerMode)
		DrawScoreTable();
	DrawInfoMeter();
	DrawSymbolText(scaleX * 441.0f, scaleY * 412.0f, font, NULL, SYMBOL_XBOX_A, GetPhrase(0x36A));
	device->Unk44();
}

// FUNCTION: FLATOUT 0x0045efe0
// name: inferred - rules of the high jump
void IngameMenu::DrawHighJumpInfo()
{
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	DrawBackground(0.0f, 0.0f, 640.0f, 480.0f);
	DrawResultBar(0.0f);
	DrawResultBar(243.0f);
	Font *font = g_fontManager->GetFont("Ingame18");
	unsigned int oldColor = font->m_color.m_value;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[10];
	font->Draw(scaleX * m_infoTitlePosition.x, scaleY * m_infoTitlePosition.y, 0, 0, GetPhrase(0x373));
	font->m_color.m_value = oldColor;

	font = g_fontManager->GetFont("Ingame10");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[5];
	font->DrawWrapped(scaleX * m_infoTextPosition.x, scaleY * m_infoTextPosition.y, scaleX * 500.0f, GetPhrase(0x302));
	if (g_game->m_careerMode)
		DrawScoreTable();
	DrawInfoMeter();
	DrawSymbolText(scaleX * 441.0f, scaleY * 412.0f, font, NULL, SYMBOL_XBOX_A, GetPhrase(0x36A));
	device->Unk44();
}

// FUNCTION: FLATOUT 0x0045f1a0
// name: inferred - rules of the clown event
void IngameMenu::DrawClownInfo()
{
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	DrawBackground(0.0f, 0.0f, 640.0f, 480.0f);
	DrawResultBar(0.0f);
	DrawResultBar(243.0f);
	Font *font = g_fontManager->GetFont("Ingame18");
	unsigned int oldColor = font->m_color.m_value;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[10];
	font->Draw(scaleX * m_infoTitlePosition.x, scaleY * m_infoTitlePosition.y, 0, 0, GetPhrase(0x374));
	font->m_color.m_value = oldColor;

	font = g_fontManager->GetFont("Ingame10");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[5];
	font->DrawWrapped(scaleX * m_infoTextPosition.x, scaleY * m_infoTextPosition.y, scaleX * 500.0f, GetPhrase(0x300));
	if (g_game->m_careerMode)
		DrawScoreTable();
	DrawInfoMeter();
	DrawSymbolText(scaleX * 441.0f, scaleY * 412.0f, font, NULL, SYMBOL_XBOX_A, GetPhrase(0x36A));
	device->Unk44();
}

// FUNCTION: FLATOUT 0x0045f360
// name: inferred - rules of the curling event
void IngameMenu::DrawCurlingInfo()
{
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	DrawBackground(0.0f, 0.0f, 640.0f, 480.0f);
	DrawResultBar(0.0f);
	DrawResultBar(243.0f);
	Font *font = g_fontManager->GetFont("Ingame18");
	unsigned int oldColor = font->m_color.m_value;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[10];
	font->Draw(scaleX * m_infoTitlePosition.x, scaleY * m_infoTitlePosition.y, 0, 0, GetPhrase(0x375));
	font->m_color.m_value = oldColor;

	font = g_fontManager->GetFont("Ingame10");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[5];
	font->DrawWrapped(scaleX * m_infoTextPosition.x, scaleY * m_infoTextPosition.y, scaleX * 500.0f, GetPhrase(0x2FE));
	if (g_game->m_careerMode)
		DrawScoreTable();
	DrawInfoMeter();
	DrawSymbolText(scaleX * 441.0f, scaleY * 412.0f, font, NULL, SYMBOL_XBOX_A, GetPhrase(0x36A));
	device->Unk44();
}

// FUNCTION: FLATOUT 0x0045f520
// name: inferred - picture "resultbalk" across the screen
void IngameMenu::DrawResultBar(float y)
{
	if (y == 0.0f)
		y = 44.0f;
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	Quad quad;
	quad.m_top = scaleY * y;
	quad.m_color.m_value = 0xFFFFFFFF;
	quad.m_sourceLeft = 0.55f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 0.9f;
	quad.m_sourceBottom = 1.0f;
	quad.m_left = 0.0f;
	quad.m_right = scaleX * 640.0f;
	quad.m_bottom = scaleY * 32.0f + quad.m_top;
	device->SetMaterial(m_resultBarMaterial);
	device->DrawQuad(quad);
	device->Unk44();
}

// FUNCTION: FLATOUT 0x0045f5f0
// name: inferred - picture "infometer" with its headline
void IngameMenu::DrawInfoMeter()
{
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	Font *font = g_fontManager->GetFont("Ingame18");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[10];
	const wchar_t *text;
	if (g_game->m_eventType == EVENTTYPE_DERBY)
		text = GetPhrase(0x36F);
	else
		text = GetPhrase(0x376);
	font->Draw(scaleX * m_infoMeterTextPosition.x, scaleY * m_infoMeterTextPosition.y, 0, 0, text);
	Quad quad;
	quad.m_left = scaleX * m_infoMeterArea.x;
	quad.m_top = scaleY * m_infoMeterArea.y;
	quad.m_right = scaleX * m_infoMeterArea.z + quad.m_left;
	quad.m_bottom = scaleY * m_infoMeterArea.w + quad.m_top;
	quad.m_sourceLeft = 0.0f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 1.0f;
	quad.m_sourceBottom = 1.0f;
	quad.m_color.m_value = 0xFFFFFFFF;
	device->SetMaterial(m_infoMeterMaterial);
	device->DrawQuad(quad);
	device->Unk44();
}

// FUNCTION: FLATOUT 0x0045f740
// name: inferred - question before a stunt event is left while a player is on the way
int IngameMenu::UpdateStuntConfirmQuit()
{
	int state = INGAMEMENU_STUNT_CONFIRM_QUIT;
	RenderDevice *device = g_renderDevice;
	Font *font = g_fontManager->GetFont("Ingame12");
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	if (m_stateChanged)
	{
		ClearItems();
		AddItem(GetPhrase(0x32B));
		AddItem(GetPhrase(0x32C));
		m_stateChanged = 0;
	}

	int move = 0;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_UP))
		move = -1;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_DOWN))
		move = 1;
	m_selectedItem += move;
	if (m_selectedItem < 0)
		m_selectedItem = 0;
	else if (m_selectedItem > 1)
		m_selectedItem = 1;

	device->Unk40();
	DrawWindow();
	float lineHeight = scaleY * font->m_lineHeight;
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	unsigned int oldColor = font->m_color.m_value;
	float y = scaleY * 228.0f;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = m_unk9C;
	font->SetAlignment(0);
	DrawTitle(GetPhrase(0x32A));
	DrawItems(m_selectedItem, 0.0f, 0.0f, 8.0f);
	font->m_color.m_value = g_palette[12];
	y += lineHeight * 2.0f + scaleY * 6.0f;
	WideString text = GetPhrase(0x33E);
	font->DrawWrapped(scaleX * 193.0f, y, scaleX * 260.0f, text.c_str());
	device->Unk44();
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	font->m_color.m_value = oldColor;

	if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
		state = m_selectedItem ? INGAMEMENU_CONNECTION_LOST : INGAMEMENU_STUNT_PAUSE;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_BACK))
		state = INGAMEMENU_STUNT_PAUSE;
	return state;
}

// FUNCTION: FLATOUT 0x0045fa50
// name: inferred - message until the race of the session is over
int IngameMenu::UpdateConnectionLost()
{
	int state = INGAMEMENU_CONNECTION_LOST;
	RenderDevice *device = g_renderDevice;
	device->Unk40();
	float scaleX = device->m_width * (1.0f / 640.0f);
	Font *font = g_fontManager->GetFont("Ingame10");
	float oldScaleX = font->m_scaleX;
	font->m_scaleX = scaleX;
	float oldScaleY = font->m_scaleY;
	float height = (float)device->m_height;
	font->m_scaleY = height * (1.0f / 480.0f);
	font->m_color.m_value = 0xFFFFFFFF;
	if (g_session->m_raceStarted)
	{
		if (g_session->Unk451ab0())
		{
			DrawWindow();
			font->m_color.m_value = 0xFFFFFFFF;
			const wchar_t *text = GetPhrase(0x33D);
			font->GetTextWidth(text);
			font->DrawWrapped(scaleX * 193.0f, height * 0.5f - font->m_lineHeight * font->m_scaleY * 0.5f, scaleX * 220.0f, text);
		}
		else
		{
			g_session->Unk8(1);
			g_network->Disconnect();
		}
	}
	else
	{
		g_session->DeleteLeftPlayers();
		state = INGAMEMENU_QUIT;
	}
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	device->Unk44();
	return state;
}
