// The menu that a race shows itself: start, pause, options, results and replay.
// File name: inferred (functions 0x458130..0x45fa50 work on the object in 0x6bfffc).
#include <math.h>
#include <stdio.h>
#include <wchar.h>
#include "Application.h"
#include "Car.h"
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

int g_countdownNumber = -1;
IngameMenu *g_ingameMenu;

// FUNCTION: FLATOUT 0x00458130
// name: inferred - constructor, loads the pictures and their places
IngameMenu::IngameMenu(void *unk50)
{
	m_unk50 = unk50;
	m_state = -10;
	m_stateChanged = 1;
	m_gui = g_game->m_gui;
	m_unk1F0 = NULL;
	m_unk1F4 = NULL;
	m_itemsMaterial = NULL;
	m_unk64 = 0;
	m_unk58 = 0;
	m_unk54 = 0;
	m_infoShown = 0;
	m_resultBarMaterial = NULL;
	m_unk130 = NULL;
	m_stuntImageMaterial = NULL;
	m_boxMaterial = NULL;
	m_infoMeterMaterial = NULL;
	g_ingameMenu = this;
	m_items.Reserve(10);
	m_numItems = 0;
	int i;
	for (i = 0; i < 4; i++)
		m_unk0[i] = 0;
	if (!g_game->IsTakingTurns())
	{
		for (i = 0; i < g_race->GetNumLocalPlayers(); i++)
			m_unk0[i] = g_race->GetLocalPlayer(i)->m_unk2B0;
	}
	else
	{
		for (i = 0; i < g_game->m_unk2C; i++)
			m_unk0[i] = g_game->m_unkEC[i]->m_unk2B0;
	}

	g_textureDirectory[0] = '\0';
	g_sharedTextureDirectory[0] = '\0';
	m_startItemsMaterial.m_texture = g_textureManager->Load("data/menu/race_start_items.tga", 1, 4);
	m_startItemsMaterial.m_unk14 = 1;
	m_startItemsMaterial.m_flags = 0x42;
	m_startItemsMaterial.m_unk18 = 1;
	m_startItemsMaterial.m_shader = g_renderDevice->GetShader(SHADER_SPRITE);
	m_boxMaterial = new Material("stuntbox");
	m_boxMaterial->m_texture = g_textureManager->Load("data/menu/big_box.tga", 1, 4);
	m_boxMaterial->m_unk14 = 1;
	m_boxMaterial->m_unk40.Set(1.0f, 1.0f, 1.0f, 1.0f);
	m_boxMaterial->m_unk20.Set(1.0f, 1.0f, 1.0f, 1.0f);
	m_boxMaterial->m_flags = 0x42;
	m_boxMaterial->m_shader = g_renderDevice->GetShader(SHADER_SPRITE);
	m_unk9C = g_palette[4];
	m_unkA0 = g_palette[5];
	m_unkA4 = g_palette[5];

	char directory[] = "data/Menu/";
	String path(directory);
	path += "ingame_menuitems.tga";
	m_itemsMaterial = new Material("ingameitems");
	m_itemsMaterial->m_texture = g_textureManager->Load(path.c_str(), 1, 0x26);
	m_itemsMaterial->m_unk14 = 1;
	m_itemsMaterial->m_flags = 2;
	m_itemsMaterial->m_flags |= 0x42;
	m_itemsMaterial->m_unk40.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_itemsMaterial->m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_resultBarMaterial = new Material("resultbalk");
	m_resultBarMaterial->m_texture = g_textureManager->Load("data/global/overlay/raceresult_balk.tga", 1, 0x26);
	m_resultBarMaterial->m_unk14 = 1;
	m_resultBarMaterial->m_flags = 2;
	m_resultBarMaterial->m_flags |= 0x42;
	m_resultBarMaterial->m_unk40.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_resultBarMaterial->m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_resultWindowMaterial = new Material("resultwindow");
	m_resultWindowMaterial->m_texture = g_textureManager->Load("data/menu/timetrial_window.tga", 1, 0x26);
	m_resultWindowMaterial->m_unk14 = 1;
	m_resultWindowMaterial->m_flags = 2;
	m_resultWindowMaterial->m_flags |= 0x42;
	m_resultWindowMaterial->m_unk40.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_resultWindowMaterial->m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_emptyMaterial = new Material("ingameempty");
	m_emptyMaterial->m_unk14 = 1;
	m_emptyMaterial->m_flags = 2;
	m_emptyMaterial->m_unk40.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_emptyMaterial->m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_emptyMaterial->m_shader = g_renderDevice->GetShader(16);
	path = directory;
	path += "voice_items.tga";

	LuaState script("unnamed");
	m_commonMaterial.m_texture = g_textureManager->Load("data/menu/common.tga", 1, 4);
	m_commonMaterial.m_unk14 = 1;
	m_commonMaterial.m_flags = 0x42;
	m_commonMaterial.m_unk18 = 1;
	script.RunFile("data/menu/common.bed", 0);
	LuaValue table = script["common_size"];	// one variable for all tables: from the second one on the exe stores the state behind the index
	{
		Vector2 size = table.ToVector2();
		table = script["common"];
		m_symbols[0] = table.GetVector4("ps2_nelio");
		m_symbols[1] = table.GetVector4("ps2_risti");
		m_symbols[2] = table.GetVector4("ps2_ympyra");
		m_symbols[3] = table.GetVector4("ps2_kolmio");
		m_symbols[4] = table.GetVector4("xbox_a");
		m_symbols[5] = table.GetVector4("xbox_b");
		m_symbols[6] = table.GetVector4("xbox_x");
		m_symbols[7] = table.GetVector4("xbox_y");
		m_symbols[8] = table.GetVector4("xbox_black");
		m_symbols[9] = table.GetVector4("xbox_white");
		m_symbols[10] = table.GetVector4("nuoliylos");
		m_symbols[11] = table.GetVector4("nuolialas");
		m_symbols[12] = table.GetVector4("mininuolivasen");
		m_symbols[13] = table.GetVector4("mininuolioikea");
		float texelWidth = 1.0f / size.x;
		float texelHeight = 1.0f / size.y;
		i = 0;
		while (i < NUM_SYMBOLS)
		{
			m_symbolSizes[i].x = m_symbols[i].z;
			m_symbolSizes[i].y = m_symbols[i].w;
			m_symbols[i].x *= texelWidth;
			m_symbols[i].y *= texelHeight;
			m_symbols[i].z = texelWidth * m_symbols[i].z + m_symbols[i].x;
			m_symbols[i].w = texelHeight * m_symbols[i].w + m_symbols[i].y;
			i++;
		}
	}

	script.RunFile("data/Menu/race_start_items.bed", 0);
	{
		table = script["race_start_items_size"];
		Vector2 size = table.ToVector2();
		table = script["race_start_items"];
		m_startItems[0] = table.GetVector4("start_three");
		m_startItems[1] = table.GetVector4("start_two");
		m_startItems[2] = table.GetVector4("start_one");
		m_startItems[3] = table.GetVector4("go");
		float texelWidth = 1.0f / size.x;
		float texelHeight = 1.0f / size.y;
		for (i = 0; i < 4; i++)
		{
			m_startItemSizes[i].x = m_startItems[i].z;
			m_startItemSizes[i].y = m_startItems[i].w;
			m_startItems[i].x *= texelWidth;
			m_startItems[i].y *= texelHeight;
			m_startItems[i].z = texelWidth * m_startItems[i].z + m_startItems[i].x;
			m_startItems[i].w = texelHeight * m_startItems[i].w + m_startItems[i].y;
		}
		m_finishItems[0] = table.GetVector4("finish");
		m_finishItems[1] = table.GetVector4("finish_blur");
		for (i = 0; i < 2; i++)
		{
			m_finishItemSizes[i].x = m_finishItems[i].z;
			m_finishItemSizes[i].y = m_finishItems[i].w;
			m_finishItems[i].x *= texelWidth;
			m_finishItems[i].y *= texelHeight;
			m_finishItems[i].z = texelWidth * m_finishItems[i].z + m_finishItems[i].x;
			m_finishItems[i].w = texelHeight * m_finishItems[i].w + m_finishItems[i].y;
		}
	}

	script.RunFile("data/Menu/ingame_menuitems.bed", 0);
	table = script["ingame_menuitems_size"];
	m_itemsSize.x = table[1].ToFloat();
	m_itemsSize.y = table[2].ToFloat();
	table = script["ingame_menuitems"];
	LuaValue window = table["ingame_window"];
	m_windowArea.x = window[1].ToFloat();
	m_windowArea.y = window[2].ToFloat();
	m_windowArea.z = window[3].ToFloat();
	m_windowArea.w = window[4].ToFloat();
	m_soundFrameArea = table.GetVector4("sound_frame");
	m_soundBarArea = table.GetVector4("sound_bar");
	if (!g_windowBorder && !g_numWindowBorderUsers)
		g_windowBorder = new WindowBorder;
	g_numWindowBorderUsers++;

	{
		LuaValue item = table["rewind_off"];
		m_buttonSize.x = item[3].ToFloat();
		m_buttonSize.y = item[4].ToFloat();
		m_rewindOff.x = item[1].ToFloat();
		m_rewindOff.y = item[2].ToFloat();
	}
	{
		LuaValue item = table["rewind_on"];
		m_rewindOn.x = item[1].ToFloat();
		m_rewindOn.y = item[2].ToFloat();
	}
	{
		LuaValue item = table["stop_off"];
		m_stopOff.x = item[1].ToFloat();
		m_stopOff.y = item[2].ToFloat();
	}
	{
		LuaValue item = table["stop_on"];
		m_stopOn.x = item[1].ToFloat();
		m_stopOn.y = item[2].ToFloat();
	}
	{
		LuaValue item = table["play_off"];
		m_playOff.x = item[1].ToFloat();
		m_playOff.y = item[2].ToFloat();
	}
	{
		LuaValue item = table["play_on"];
		m_playOn.x = item[1].ToFloat();
		m_playOn.y = item[2].ToFloat();
	}
	{
		LuaValue item = table["ffwd_off"];
		m_fastForwardOff.x = item[1].ToFloat();
		m_fastForwardOff.y = item[2].ToFloat();
	}
	{
		LuaValue item = table["ffwd_on"];
		m_fastForwardOn.x = item[1].ToFloat();
		m_fastForwardOn.y = item[2].ToFloat();
	}
	{
		LuaValue item = table["slowmo_off"];
		m_slowMotionOff.x = item[1].ToFloat();
		m_slowMotionOff.y = item[2].ToFloat();
	}
	{
		LuaValue item = table["slowmo_on"];
		m_slowMotionOn.x = item[1].ToFloat();
		m_slowMotionOn.y = item[2].ToFloat();
	}
	{
		LuaValue item = table["pause_off"];
		m_pauseOff.x = item[1].ToFloat();
		m_pauseOff.y = item[2].ToFloat();
	}
	{
		LuaValue item = table["pause_on"];
		m_pauseOn.x = item[1].ToFloat();
		m_pauseOn.y = item[2].ToFloat();
	}
	{
		LuaValue item = table["eject_off"];
		m_ejectOff.x = item[1].ToFloat();
		m_ejectOff.y = item[2].ToFloat();
	}
	{
		LuaValue item = table["eject_on"];
		m_ejectOn.x = item[1].ToFloat();
		m_ejectOn.y = item[2].ToFloat();
	}
	LuaValue bar = table["balk"];
	m_barArea.x = bar[1].ToFloat();
	m_barArea.y = bar[2].ToFloat();
	m_barArea.z = bar[3].ToFloat();
	m_barArea.w = bar[4].ToFloat();

	m_infoMeterArea.Set(449.0f, 281.0f, 128.0f, 128.0f);
	m_infoMeterTextPosition = Vector2(435.0f, 244.0f);
	m_infoTitlePosition = Vector2(56.0f, 44.0f);
	m_scoreTitlePosition = Vector2(56.0f, 244.0f);
	m_infoTextPosition = Vector2(56.0f, 79.0f);
	m_unkE0 = Vector2(56.0f, 166.0f);
	if (g_game->m_eventType == EVENTTYPE_STUNT || g_game->m_eventType == EVENTTYPE_DERBY)
	{
		m_infoMeterMaterial = new Material("infometer");
		m_infoMeterMaterial->m_texture = g_textureManager->Load("data/menu/nitro_indicator.tga", 1, 4);
		m_infoMeterMaterial->m_unk14 = 1;
		m_infoMeterMaterial->m_unk40.Set(1.0f, 1.0f, 1.0f, 1.0f);
		m_infoMeterMaterial->m_unk20.Set(1.0f, 1.0f, 1.0f, 1.0f);
		m_infoMeterMaterial->m_flags = 0x42;
		m_infoMeterMaterial->m_shader = g_renderDevice->GetShader(SHADER_SPRITE);
	}
	if (g_game->m_eventType == EVENTTYPE_STUNT)
	{
		m_stuntImageMaterial = new Material;
		m_stuntImageMaterial->m_name = "StuntImage";
		switch (g_game->m_subEventType)
		{
		case SUBEVENTTYPE_STUNT_LONGJUMP:
			m_stuntImageMaterial->m_texture = g_textureManager->Load("data/Menu/longjump.tga", 1, 0x26);
			m_stuntImagePosition = Vector2(228.0f, 281.0f);
			m_stuntImageSize = Vector2(128.0f, 128.0f);
			break;
		case SUBEVENTTYPE_STUNT_HIGHJUMP:
			m_stuntImageMaterial->m_texture = g_textureManager->Load("data/Menu/highjump.tga", 1, 0x26);
			m_stuntImagePosition = Vector2(228.0f, 281.0f);
			m_stuntImageSize = Vector2(128.0f, 128.0f);
			break;
		case SUBEVENTTYPE_STUNT_DARTS:
			m_stuntImageMaterial->m_texture = g_textureManager->Load("data/Menu/darts.tga", 1, 0x26);
			m_stuntImagePosition = Vector2(228.0f, 281.0f);
			m_stuntImageSize = Vector2(128.0f, 128.0f);
			break;
		case SUBEVENTTYPE_STUNT_CLOWN:
			m_stuntImageMaterial->m_texture = g_textureManager->Load("data/Menu/clown.tga", 1, 0x26);
			m_stuntImagePosition = Vector2(56.0f, 281.0f);
			m_stuntImageSize = Vector2(256.0f, 128.0f);
			break;
		case SUBEVENTTYPE_STUNT_BOWLING:
			m_stuntImageMaterial->m_texture = g_textureManager->Load("data/Menu/bowling.tga", 1, 0x26);
			m_stuntImagePosition = Vector2(228.0f, 281.0f);
			m_stuntImageSize = Vector2(128.0f, 128.0f);
			break;
		case SUBEVENTTYPE_STUNT_CURLING:
			m_stuntImageMaterial->m_texture = g_textureManager->Load("data/Menu/bullseye.tga", 1, 0x26);
			m_stuntImagePosition = Vector2(228.0f, 281.0f);
			m_stuntImageSize = Vector2(128.0f, 64.0f);
			break;
		}
		m_stuntImageMaterial->m_unk40.Set(0.0f, 0.0f, 0.0f, 0.0f);
		m_stuntImageMaterial->m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
		m_stuntImageMaterial->m_unk14 = 1;
		m_stuntImageMaterial->m_flags |= 0x4E;
	}
}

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
		Color white;
		white.Set(255, 255, 255, 255);
		DrawSymbol(symbol, white, right, y, width, scaleY * m_symbolSizes[symbol].y);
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
void IngameMenu::DrawSymbol(int symbol, Color color, float x, float y, float width, float height)
{
	RenderDevice *device = g_renderDevice;
	device->SetMaterial(&m_commonMaterial);
	Quad quad;
	quad.m_color = color;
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
		m_selectedItem = 0;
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
	int last = m_numItems - 1;
	m_selectedItem += move;
	if (m_selectedItem < 0)
		m_selectedItem = last;
	else if (m_selectedItem > last)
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
		m_selectedItem = 0;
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
	int state = INGAMEMENU_AFTER_SAVE;
	if (m_stateChanged)
	{
		m_selectedItem = 0;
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
			state = INGAMEMENU_RESTART;
			break;
		case 1:
			if (g_game->m_eventType == EVENTTYPE_STUNT && g_game->m_careerMode)
			{
				g_scoringManager->m_scoring->Unk1C();
				state = INGAMEMENU_SAVE;
			}
			else
				state = INGAMEMENU_QUIT;
			break;
		}
	}
	if (state == INGAMEMENU_AFTER_SAVE)
		DrawItems(m_selectedItem, 0.0f, 0.0f, 8.0f);
	return state;
}

// FUNCTION: FLATOUT 0x0045a770
// name: inferred - items of the pause menu while a player of a stunt event is on the way
int IngameMenu::UpdateStuntPause()
{
	int state = INGAMEMENU_STUNT_PAUSE;
	if (m_stateChanged)
	{
		m_selectedItem = 0;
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
	int out = g_scoringManager->GetResult(g_game->m_unk30 + 1)->IsOut();
	if (m_stateChanged)
	{
		m_stateTime = g_application->m_timer.m_time;
		if (out)
			g_race->GetLocalPlayer(0)->m_unk334 = 1;
		g_scoringManager->m_scoring->EnterHighScore();
		m_selectedItem = 0;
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
	int state = INGAMEMENU_STUNT_FINISH;
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
	{
		switch (m_selectedItem)
		{
		case 0:
			state = INGAMEMENU_RESTART;
			if (!g_scoringManager->m_scoring->IsPlayerLeft() && !g_scoringManager->m_scoring->IsRoundLeft())
				state = INGAMEMENU_RESULTS;
			break;
		case 1:
			return INGAMEMENU_START_REPLAY;
		case 2:
			return INGAMEMENU_CONFIRM_QUIT;
		}
	}
	if (state != INGAMEMENU_STUNT_FINISH)
		return state;
	DrawItems(m_selectedItem, 0.0f, 0.0f, 8.0f);
	return INGAMEMENU_STUNT_FINISH;
}

// FUNCTION: FLATOUT 0x0045ac50
// name: inferred - waits for the players, then the race starts with a button
int IngameMenu::UpdateStart()
{
	Font *font = g_fontManager->GetFont("Ingame10");
	m_stateChanged = 0;
	const wchar_t *text = NULL;
	// evidence: only indirect. With the number in the calls 0x459da0 is expanded here, the exe calls it
	int symbol = -1;
	int state = INGAMEMENU_START;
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
			int player = g_scoringManager->m_scoring->GetCurrentPlayer();
			swprintf(title, L"%s - %s %d", g_game->m_stuntModePlayerNames[player], GetPhrase(0x32F),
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

	float halfWidth = GetSymbolTextWidth(font, text, symbol, NULL) * 0.5f;
	DrawSymbolText(scaleX * 312.0f - halfWidth, scaleY * 272.0f - font->m_lineHeight * font->m_scaleY * 0.5f, font, text, symbol, NULL);
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	g_displayAdapter->Unk44();
	return state;
}

// FUNCTION: FLATOUT 0x0045b060
// name: inferred - rules of a derby or stunt event before it starts
int IngameMenu::UpdateInfo()
{
	int state = INGAMEMENU_INFO;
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
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_START) || g_controllerManager->IsMenuActionPressed(MENUACTION_OK))
	{
		g_scoringManager->m_scoring->m_unk18 = 0;
		m_infoShown = 1;
		state = INGAMEMENU_START;
	}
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

// FUNCTION: FLATOUT 0x0045b2d0
// name: inferred - "finish" in the middle of a part of the screen, for a second a second picture falls down on it
void IngameMenu::DrawFinish(float x, float y, float width, float height, int time)
{
	RenderDevice *device = g_renderDevice;
	Quad quad;
	device->SetMaterial(&m_startItemsMaterial);
	int item = 0;
	quad.m_color.m_value = 0xFFFFFFFF;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	float centerX = width * 0.5f + x;
	float centerY = height * 0.5f + y;
	if (time < 1000)
	{
		item = 1;
		quad.m_color.m_value = ((time * 255 / 1000) << 24) | 0xFFFFFF;
		centerY = (height - scaleY * m_finishItemSizes[0].y) * (1.0f - powf(time * 0.001f, 2.0f)) + centerY;
	}
	quad.m_sourceLeft = m_finishItems[item].x;
	quad.m_sourceTop = m_finishItems[item].y;
	quad.m_sourceRight = m_finishItems[item].z;
	quad.m_sourceBottom = m_finishItems[item].w;
	float halfWidth = scaleX * m_finishItemSizes[item].x * 0.5f;
	float halfHeight = scaleY * m_finishItemSizes[item].y * 0.5f;
	quad.m_left = centerX - halfWidth;
	quad.m_top = centerY - halfHeight;
	quad.m_right = centerX + halfWidth;
	quad.m_bottom = centerY + halfHeight;
	device->DrawQuad(quad);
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
	if (g_game->IsNetworkGame())
	{
		Session *session = g_session;
		if (session->m_raceStarted && g_scoringManager->IsEveryoneFinished() && !session->Unk451ab0())
			session->Unk8(0);
	}
	if (g_application->m_timer.m_time - m_stateTime > 5000)
		return INGAMEMENU_RESULTS;

	Font *font = g_ingameFont14;
	font->SetAlignment(1);
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_scaleX = 2.0f * g_screenScaleX;
	font->m_scaleY = 2.0f * g_screenScaleY;
	font->m_color.m_value = 0xFFFFFFFF;
	if (g_game->m_eventType == EVENTTYPE_DERBY)
	{
		Player *player = g_race->GetLocalPlayer(0);
		if (g_scoringManager->GetResult(player->m_index)->IsOut())
			font->DrawFormatted(512.0f * g_screenScaleX, 384.0f * g_screenScaleY, GetPhrase(0x36B));
		else if (!g_game->IsNetworkGame()
			|| g_scoringManager->GetResult(g_race->GetLocalPlayer(0)->m_index)->m_position == 1)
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

// FUNCTION: FLATOUT 0x0045b670
// name: inferred - table with the drivers and their times
int IngameMenu::UpdateResults()
{
	int state = INGAMEMENU_RESULTS;
	if (g_game->m_eventType == EVENTTYPE_STUNT)
		return UpdateStuntResults();
	if (m_stateChanged)
	{
		m_stateTime = g_race->m_unk1E24C;
		m_stateChanged = 0;
		g_scoringManager->m_scoring->m_unk18 = 1;
	}
	if (g_game->m_eventType == EVENTTYPE_RACE && g_game->m_subEventType == SUBEVENTTYPE_RACE_TIMETRIAL)
		return UpdateTimeTrialResults();

	RenderDevice *device = g_renderDevice;
	device->Unk40();
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	Quad quad;
	quad.m_color.m_value = 0x7F000000;
	quad.m_sourceLeft = 0.0f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 1.0f;
	quad.m_sourceBottom = 1.0f;
	quad.m_left = 0.0f;
	quad.m_top = 0.0f;
	quad.m_right = (float)device->m_width;
	quad.m_bottom = (float)device->m_height;
	device->SetMaterial(m_emptyMaterial);
	device->DrawQuad(quad);

	Font *font = g_fontManager->GetFont("Ingame24");
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	g_scoringManager->m_scoring->Sort();
	DriverResult **results = g_scoringManager->m_scoring->GetResults();
	float top = scaleY * 36.0f;
	float y = scaleY * 100.0f + top;
	for (int i = 0; i < g_scoringManager->m_scoring->m_numResults; i++)
	{
		DriverResult *result = results[i];
		if (!result->IsFinished() && !result->IsOut())
			continue;

		quad.m_left = 0.0f;
		quad.m_top = y - scaleY * 5.0f;
		quad.m_right = scaleX * 640.0f;
		quad.m_bottom = scaleY * 32.0f + quad.m_top;
		quad.m_sourceLeft = 0.1f;
		quad.m_sourceTop = 0.0f;
		quad.m_sourceRight = 0.45f;
		quad.m_sourceBottom = 1.0f;
		quad.m_color.m_value = 0xFFFFFFFF;
		device->SetMaterial(m_resultBarMaterial);
		device->DrawQuad(quad);

		int player = result->m_index;
		unsigned int color = g_race->GetPlayer(player)->m_unk328 == 1 ? g_palette[4] : g_palette[5];
		font = g_fontManager->GetFont("Ingame18");
		float x = scaleX * 48.0f;
		unsigned int oldColor = font->m_color.m_value;
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
		font->m_color.m_value = color;
		font->DrawFormatted(scaleX * 11.0f + x, y - scaleY * 7.0f, L"%d.", result->m_position);
		font->m_color.m_value = oldColor;

		font = g_fontManager->GetFont("Ingame12");
		oldColor = font->m_color.m_value;
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
		font->m_color.m_value = color;
		font->DrawFormatted(scaleX * 45.0f + x, y, g_race->GetPlayer(result->m_index)->m_name.c_str());
		font->DrawFormatted(scaleX * 276.0f + x, y, L"%S", g_race->GetPlayer(result->m_index)->m_car->m_name.c_str());
		if (g_game->m_eventType == EVENTTYPE_RACE && g_game->m_subEventType == SUBEVENTTYPE_RACE_NORMAL && result->IsOut())
			font->DrawFormatted(scaleX * 396.0f + x, y, GetPhrase(0x311));
		else if (!g_game->IsNetworkGame()
			|| (g_game->m_eventType == EVENTTYPE_DERBY && result->IsOut()) || g_game->m_eventType == EVENTTYPE_RACE)
		{
			int time = result->GetEndTime() / 10;
			font->DrawFormatted(scaleX * 396.0f + x, y, L"%02d'%02d''%02d", time / 6000, time / 100 % 60, time % 100);
		}
		font->m_color.m_value = oldColor;
		y += scaleY * 32.0f;
	}
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;

	font = g_ingameFont14;
	font->SetAlignment(0);
	oldScaleX = font->m_scaleX;
	oldScaleY = font->m_scaleY;
	font->m_scaleX = 2.0f * g_screenScaleX;
	font->m_scaleY = 2.0f * g_screenScaleY;
	font->m_color.m_value = g_palette[11];
	quad.m_left = 0.0f;
	quad.m_top = scaleY * 11.0f + top;
	quad.m_right = scaleX * 640.0f;
	quad.m_bottom = scaleY * 32.0f + quad.m_top;
	quad.m_sourceLeft = 0.55f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 0.9f;
	quad.m_sourceBottom = 1.0f;
	quad.m_color.m_value = 0xFFFFFFFF;
	device->SetMaterial(m_resultBarMaterial);
	device->DrawQuad(quad);
	const wchar_t *title = GetPhrase(0x312);
	float x = scaleX * 48.0f;
	font->DrawFormatted(scaleX * 41.0f + x, scaleY * 11.0f + top, title);
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;

	font = g_fontManager->GetFont("Ingame10");
	oldScaleX = font->m_scaleX;
	oldScaleY = font->m_scaleY;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[11];
	font->DrawFormatted(scaleX * 45.0f + x, scaleY * 72.0f + top, GetPhrase(0x313));
	font->DrawFormatted(scaleX * 276.0f + x, scaleY * 72.0f + top, GetPhrase(0x314));
	font->DrawFormatted(scaleX * 396.0f + x, scaleY * 72.0f + top, g_game->m_eventType == EVENTTYPE_DERBY ? GetPhrase(0x315) : GetPhrase(0x316));
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;

	if (g_game->IsNetworkGame())
	{
		Session *session = g_session;
		const wchar_t *text = L"";
		if (!g_scoringManager->IsEveryoneFinished())
			text = GetPhrase(0x338);
		else if (session->m_raceStarted)
		{
			if (session->Unk451ab0())
			{
				if (session->GetSessionInfo().m_ratedGame)
					text = GetPhrase(0x33D);
				else
					text = GetPhrase(0x338);
			}
			else
				session->Unk8(0);
		}
		else
		{
			text = GetPhrase(0x336);
			if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
			{
				session->DeleteLeftPlayers();
				state = INGAMEMENU_QUIT;
			}
		}
		font = g_fontManager->GetFont("Ingame12");
		float center = g_displayAdapter->m_width * 0.5f;
		center -= GetSymbolTextWidth(font, text, -1, L"") * 0.5f;
		DrawSymbolText(center, scaleY * 389.0f, font, text, -1, L"");
		font = g_fontManager->GetFont("Ingame24");
	}
	else
	{
		font = g_fontManager->GetFont("Ingame10");
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
		font->m_color.m_value = g_palette[5];
		DrawSymbolText(scaleX * 441.0f, scaleY * 412.0f, font, NULL, SYMBOL_XBOX_A, GetPhrase(0x36A));
		if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
			state = INGAMEMENU_START_REPLAY;
	}
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	device->Unk44();
	return state;
}

// FUNCTION: FLATOUT 0x0045c060
// name: inferred - time of every lap and the best one
int IngameMenu::UpdateTimeTrialResults()
{
	int state = INGAMEMENU_RESULTS;
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	Quad quad;
	quad.m_color.m_value = 0x7F000000;
	quad.m_sourceLeft = 0.0f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 1.0f;
	quad.m_sourceBottom = 1.0f;
	quad.m_left = 0.0f;
	quad.m_top = 0.0f;
	quad.m_right = (float)device->m_width;
	quad.m_bottom = (float)device->m_height;
	device->SetMaterial(m_emptyMaterial);
	device->DrawQuad(quad);

	Font *font = g_ingameFont14;
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->SetAlignment(0);
	font->m_color.m_value = 0xFFFFFFFF;
	font->m_scaleX = 2.0f * g_screenScaleX;
	font->m_scaleY = 2.0f * g_screenScaleY;
	const wchar_t *title = GetPhrase(0x317);
	float x = scaleX * 48.0f;
	float top = scaleY * 36.0f;
	font->DrawFormatted(scaleX * 50.0f + x, scaleY * 17.0f + top, title);
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;

	font = g_fontManager->GetFont("Ingame10");
	unsigned int oldColor = font->m_color.m_value;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[11];
	device->SetMaterial(m_resultBarMaterial);
	quad.m_color.m_value = 0xFFFFFFFF;
	quad.m_sourceLeft = 0.1f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 0.45f;
	quad.m_sourceBottom = 1.0f;
	quad.m_left = 0.0f;
	quad.m_top = scaleY * 151.0f;
	float right = scaleX * 283.0f;
	quad.m_right = right;
	float height = scaleY * 32.0f;
	quad.m_bottom = height + quad.m_top;
	device->DrawQuad(quad);
	quad.m_top = scaleY * 209.0f;
	quad.m_bottom = height + quad.m_top;
	device->DrawQuad(quad);
	quad.m_sourceLeft = 0.0f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 1.0f;
	quad.m_sourceBottom = 1.0f;
	quad.m_left = right;
	quad.m_top = scaleY * 146.0f;
	quad.m_right = scaleX * 256.0f + quad.m_left;
	quad.m_bottom = scaleY * 256.0f + quad.m_top;
	device->SetMaterial(m_resultWindowMaterial);
	device->DrawQuad(quad);

	font->SetAlignment(0);
	font->Draw(scaleX * 72.0f, scaleY * 158.0f, 0, 0, GetPhrase(0x316));
	font->Draw(scaleX * 72.0f, scaleY * 216.0f, 0, 0, GetPhrase(0x318));
	font->Draw(scaleX * 337.0f, scaleY * 161.0f, 0, 0, GetPhrase(0x319));
	font->m_color.m_value = oldColor;

	font = g_fontManager->GetFont("Ingame12");
	oldColor = font->m_color.m_value;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = 0xFFFFFFFF;
	LocalDriverResult *result = (LocalDriverResult *)g_scoringManager->m_scoring->GetResult(g_race->GetLocalPlayer(0)->m_index);
	int time = result->GetEndTime() / 10;
	font->DrawFormatted(scaleX * 191.0f, scaleY * 159.0f, L"%02d'%02d''%02d", time / 6000, time / 100 % 60, time % 100);

	int numLaps = g_scoringManager->m_scoring->m_numRounds;
	float y = scaleY * 192.0f;
	int best = 0x7FFFFFFF;
	int previous = 0;
	for (int i = 0; i < numLaps; i++)
	{
		int lapEnd = result->m_lapTimes[i] / 10;
		int lap = lapEnd - previous;
		if (best > lap)
			best = lap;
		font->m_color.m_value = g_palette[11];
		wchar_t text[16];
		swprintf(text, L"%d. ", i + 1);
		float width = font->GetTextWidth(text);
		font->Draw(scaleX * 338.0f, y, 0, 0, text);
		font->m_color.m_value = 0xFFFFFFFF;
		font->DrawFormatted(scaleX * 363.0f + width, y, L"%02d'%02d''%02d", lap / 6000, lap / 100 % 60, lap % 100);
		y += font->m_lineHeight * font->m_scaleY;
		previous = lapEnd;
	}
	font->m_color.m_value = 0xFFFFFFFF;
	font->DrawFormatted(scaleX * 191.0f, scaleY * 216.0f, L"%02d'%02d''%02d", best / 6000, best / 100 % 60, best % 100);

	font = g_fontManager->GetFont("Ingame10");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[5];
	DrawSymbolText(scaleX * 441.0f, scaleY * 412.0f, font, NULL, SYMBOL_XBOX_A, GetPhrase(0x36A));
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
		state = INGAMEMENU_START_REPLAY;
	font->m_color.m_value = oldColor;
	return state;
}

// FUNCTION: FLATOUT 0x0045c710
// name: inferred - players of a stunt event in the order of their points, the winner follows
int IngameMenu::UpdateStuntResults()
{
	int state = INGAMEMENU_RESULTS;
	if (m_stateChanged)
	{
		g_scoringManager->m_scoring->m_unk18 = 1;
		m_unk54 = 0;
		m_stateChanged = 0;
	}
	if (m_unk54)
		return UpdateStuntWinner();

	RenderDevice *device = g_renderDevice;
	device->Unk40();
	Font *font = g_fontManager->GetFont("Ingame12");
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	DrawWindow();
	font->m_color.m_value = g_palette[10];
	DrawTitle(GetPhrase(0x31A));
	float y = scaleY * 231.0f;
	LocalDriverResult **results = (LocalDriverResult **)g_scoringManager->m_scoring->GetResults();
	for (int i = 0; i < g_scoringManager->m_scoring->m_numResults; i++)
	{
		LocalDriverResult *result = results[i];
		font->SetAlignment(0);
		font->m_color.m_value = g_palette[2];
		font->DrawFormatted(scaleX * 198.0f, y, L"%d. %s", i + 1, g_game->m_stuntModePlayerNames[result->m_index]);
		font->SetAlignment(0);
		font->m_color.m_value = g_palette[3];
		switch (g_game->m_subEventType)
		{
		case SUBEVENTTYPE_STUNT_LONGJUMP:
		case SUBEVENTTYPE_STUNT_HIGHJUMP:
			{
				int length = result->GetUnk38Sum();
				font->DrawFormatted(scaleX * 343.0f, y, L"%d.%d%d %s", length / 100, length / 10 % 10, length % 10, GetPhrase(PHRASE_METERS));
			}
			break;
		case SUBEVENTTYPE_STUNT_DARTS:
		case SUBEVENTTYPE_STUNT_CURLING:
		case SUBEVENTTYPE_STUNT_BOWLING:
			font->DrawFormatted(scaleX * 343.0f, y, L"%d %s", result->GetUnk4CSum(), GetPhrase(PHRASE_POINTS));
			break;
		case SUBEVENTTYPE_STUNT_CLOWN:
			font->DrawFormatted(scaleX * 343.0f, y, L"$%d", result->GetUnk4CSum());
			break;
		}
		y += scaleY * 30.0f;
	}
	device->Unk44();
	font->SetAlignment(0);
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;

	font = g_fontManager->GetFont("Ingame10");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[5];
	DrawSymbolText(scaleX * 441.0f, scaleY * 412.0f, font, NULL, SYMBOL_XBOX_A, GetPhrase(0x36A));
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
	{
		if (g_scoringManager->m_scoring->IsHighScore() && !m_unk54)
			m_unk54 = 1;
		else
			state = INGAMEMENU_AFTER_SAVE;
	}
	return state;
}

// FUNCTION: FLATOUT 0x0045cad0
// name: inferred - score and name of the best player of a stunt event
int IngameMenu::UpdateStuntWinner()
{
	int state = INGAMEMENU_RESULTS;
	RenderDevice *device = g_renderDevice;
	device->Unk40();
	Font *font = g_fontManager->GetFont("Ingame12");
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	DrawWindow();
	font->m_color.m_value = g_palette[10];
	LocalDriverResult *result = (LocalDriverResult *)g_scoringManager->m_scoring->GetResults()[0];
	wchar_t text[128];
	switch (g_game->m_subEventType)
	{
	case SUBEVENTTYPE_STUNT_LONGJUMP:
	case SUBEVENTTYPE_STUNT_HIGHJUMP:
		{
			int length = result->GetUnk38Sum();
			swprintf(text, L"%d.%d%d %s", length / 100, length / 10 % 10, length % 10, GetPhrase(PHRASE_METERS));
		}
		break;
	case SUBEVENTTYPE_STUNT_DARTS:
	case SUBEVENTTYPE_STUNT_CURLING:
	case SUBEVENTTYPE_STUNT_BOWLING:
		swprintf(text, L"%d %s", result->GetUnk4CSum(), GetPhrase(PHRASE_POINTS));
		break;
	case SUBEVENTTYPE_STUNT_CLOWN:
		swprintf(text, L"$%d", result->GetUnk4CSum());
		break;
	}
	float halfWidth = font->GetTextWidth(text) * 0.5f;
	float center = scaleX * 309.0f;
	font->Draw(center - halfWidth, scaleY * 234.0f, 0, 0, text);
	DrawTitle(GetPhrase(0x31B));
	const wchar_t *name = g_game->m_stuntModePlayerNames[result->m_index];
	halfWidth = font->GetTextWidth(name) * 0.5f;
	font->Draw(center - halfWidth, scaleY * 267.0f, 0, 0, name);
	device->Unk44();
	font->SetAlignment(0);
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;

	font = g_fontManager->GetFont("Ingame10");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[5];
	DrawSymbolText(scaleX * 441.0f, scaleY * 412.0f, font, NULL, SYMBOL_XBOX_A, GetPhrase(0x36A));
	if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
		state = g_game->m_careerMode ? INGAMEMENU_AFTER_SAVE : INGAMEMENU_SAVE;
	return state;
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
		m_selectedItem = 0;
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
	unsigned int oldColor = font->m_color.m_value;
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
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
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	font->SetAlignment(alignment);
	font->m_color.m_value = oldColor;

	if (g_controllerManager->IsMenuActionPressed(MENUACTION_OK) || g_controllerManager->IsMenuActionPressed(MENUACTION_START))
	{
		if (m_selectedItem == 0)
		{
			if (g_game->m_eventType == EVENTTYPE_STUNT)
			{
				if (g_scoringManager->GetResult(g_game->m_unk30 + 1)->IsOut()
					|| g_scoringManager->GetResult(g_game->m_unk30 + 1)->IsFinished())
					state = INGAMEMENU_STUNT_FINISH;
				else
					state = INGAMEMENU_PAUSE;
			}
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
		m_selectedItem = 0;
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
	quad.m_sourceLeft = m_barArea.x / m_itemsSize.x;
	quad.m_sourceTop = m_barArea.y / m_itemsSize.y;
	quad.m_sourceRight = m_barArea.z / m_itemsSize.x + quad.m_sourceLeft;
	quad.m_sourceBottom = m_barArea.w / m_itemsSize.y + quad.m_sourceTop;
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
	SetButtonSource(quad, sourceX, sourceY);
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
	SetButtonSource(quad, sourceX, sourceY);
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
	SetButtonSource(quad, sourceX, sourceY);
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
	SetButtonSource(quad, sourceX, sourceY);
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
	SetButtonSource(quad, sourceX, sourceY);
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
		m_selectedItem = 0;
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
	quad.m_sourceLeft = m_soundBarArea.x / m_itemsSize.x;
	quad.m_sourceTop = m_soundBarArea.y / m_itemsSize.y;
	quad.m_sourceRight = (m_soundBarArea.z + m_soundBarArea.x) / m_itemsSize.x * value;
	quad.m_sourceBottom = (m_soundBarArea.w + m_soundBarArea.y) / m_itemsSize.y;
	float borderX = (m_soundFrameArea.z - m_soundBarArea.z) * 0.5f;
	float borderY = (m_soundFrameArea.w - m_soundBarArea.w) * 0.5f;
	quad.m_left = borderX * scaleX + x;
	quad.m_top = borderY * scaleY + y;
	quad.m_right = scaleX * m_soundBarArea.z * value + quad.m_left;
	quad.m_bottom = scaleY * m_soundBarArea.w + quad.m_top;
	device->SetMaterial(m_itemsMaterial);
	device->DrawQuad(quad);

	quad.m_sourceLeft = m_soundFrameArea.x / m_itemsSize.x;
	quad.m_sourceTop = m_soundFrameArea.y / m_itemsSize.y;
	quad.m_sourceRight = m_soundFrameArea.z / m_itemsSize.x + quad.m_sourceLeft;
	quad.m_sourceBottom = m_soundFrameArea.w / m_itemsSize.y + quad.m_sourceTop;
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
	quad.m_sourceLeft = m_windowArea.x / m_itemsSize.x;
	quad.m_sourceTop = m_windowArea.y / m_itemsSize.y;
	quad.m_sourceRight = m_windowArea.z / m_itemsSize.x;
	quad.m_sourceBottom = m_windowArea.w / m_itemsSize.y;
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
	Color color(red, green, blue, from >> 24);
	int numItems = m_numItems;
	for (int i = 0; i < numItems; i++)
	{
		Font *itemFont = g_fontManager->GetFont("Ingame10");
		itemFont->m_scaleX = g_renderDevice->m_width * (1.0f / 640.0f);
		itemFont->m_scaleY = g_renderDevice->m_height * (1.0f / 480.0f);
		float width = 0.0f;
		float height = 0.0f;
		itemFont->GetTextSize(m_items[i], &width, &height, 0);
		font->m_color.m_value = i == selected ? color.m_value : to;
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
		quad.m_color.m_value = 0xFFFFFFFF;
		quad.m_left = scaleX * m_stuntImagePosition.x;
		quad.m_top = scaleY * m_stuntImagePosition.y;
		quad.m_right = scaleX * m_stuntImageSize.x + quad.m_left;
		quad.m_bottom = scaleY * m_stuntImageSize.y + quad.m_top;
		quad.m_sourceLeft = 0.0f;
		quad.m_sourceTop = 0.0f;
		quad.m_sourceRight = 1.0f;
		quad.m_sourceBottom = 1.0f;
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
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	oldColor = font->m_color.m_value;
	const EventInfo &info = g_game->m_eventInfo;
	if (g_game->m_subEventType != SUBEVENTTYPE_STUNT_CLOWN)
	{
		for (int i = 0; i < 7; i++)
		{
			wchar_t score[128];
			wchar_t money[128];
			swprintf(score, L"");
			swprintf(money, L"");
			int value = info.m_unk464[i];
			if (value > 0)
			{
				if (g_game->m_eventType == EVENTTYPE_DERBY)
				{
					swprintf(score, L"%d. %02d'%02d''%02d", i + 1, value / 60, value % 60, 0);
					swprintf(money, L"$%d", info.m_unk480[i]);
				}
				else
				{
					switch (g_game->m_subEventType)
					{
					case SUBEVENTTYPE_STUNT_LONGJUMP:
					case SUBEVENTTYPE_STUNT_HIGHJUMP:
						swprintf(score, L"%d %s", value, GetPhrase(PHRASE_METERS));
						swprintf(money, L"$%d", info.m_unk480[i]);
						break;
					case SUBEVENTTYPE_STUNT_DARTS:
					case SUBEVENTTYPE_STUNT_CURLING:
					case SUBEVENTTYPE_STUNT_BOWLING:
						swprintf(score, L"%d %s", value, GetPhrase(PHRASE_POINTS));
						swprintf(money, L"$%d", info.m_unk480[i]);
						break;
					case SUBEVENTTYPE_STUNT_CLOWN:
						swprintf(score, L"");
						swprintf(money, L"$%d", info.m_unk480[i]);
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
	if (g_game->m_eventType == EVENTTYPE_DERBY)
		font->Draw(scaleX * m_infoMeterTextPosition.x, scaleY * m_infoMeterTextPosition.y, 0, 0, GetPhrase(0x36F));
	else
		font->Draw(scaleX * m_infoMeterTextPosition.x, scaleY * m_infoMeterTextPosition.y, 0, 0, GetPhrase(0x376));
	Quad quad;
	quad.m_color.m_value = 0xFFFFFFFF;
	quad.m_left = scaleX * m_infoMeterArea.x;
	quad.m_top = scaleY * m_infoMeterArea.y;
	quad.m_right = scaleX * m_infoMeterArea.z + quad.m_left;
	quad.m_bottom = scaleY * m_infoMeterArea.w + quad.m_top;
	quad.m_sourceLeft = 0.0f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 1.0f;
	quad.m_sourceBottom = 1.0f;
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
		m_selectedItem = 0;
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
	unsigned int oldColor = font->m_color.m_value;
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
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
