// Script functions of the GUI object.
// File name: string - class name "GUI" 0x66195c.
#include "LuaScript.h"
#include "GUI.h"
#include "Application.h"
#include "Bfs.h"
#include "Color.h"
#include "Controller.h"
#include "Font.h"
#include "FontManager.h"
#include "Game.h"
#include "LoadingScreen.h"
#include "LuaTable.h"
#include "Menu.h"
#include "ScriptHost.h"
#include "MenuScene.h"
#include "NetworkScript.h"
#include "Phrases.h"
#include "Race.h"
#include "RenderDevice.h"
#include "Settings.h"
#include "Sound.h"
#include "StateMachine.h"
#include "Texture.h"
#include "VideoPlayer.h"
#include "Window.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

unsigned int GUI::s_restTime;
RenderDevice *GUI::s_lostDevice;
const char *GUI::s_className;

// FUNCTION: FLATOUT 0x0045fba0
// name: inferred - constructor, called by the constructor of the GUI
Background::Background()
{
	m_state = BACKGROUND_NONE;
	m_fileState = BACKGROUND_NONE;
	for (int i = 0; i < NUM_BACKGROUND_IMAGES; i++)
		m_order.Add(i);
	m_buffer = NULL;
}

// FUNCTION: FLATOUT 0x0045fc50
// name: inferred - destructor, called by the destructor of the GUI
Background::~Background()
{
	Release();
}

// FUNCTION: FLATOUT 0x0045fda0
// name: inferred - memory for the pictures and for the file that is being read, called by 0x462150
void Background::Init()
{
	for (int i = 0; i < NUM_BACKGROUND_IMAGES; i++)
		m_images[i].m_image = new FullScreenImage;
	m_buffer = malloc(BACKGROUND_BUFFER_SIZE);
}

// FUNCTION: FLATOUT 0x0045fdf0
// name: inferred - the opposite of Init
void Background::Release()
{
	for (int i = 0; i < NUM_BACKGROUND_IMAGES; i++)
	{
		delete m_images[i].m_image;
		m_images[i].m_image = NULL;
	}
	free(m_buffer);
	m_buffer = NULL;
}

// FUNCTION: FLATOUT 0x0045fe40
// name: inferred - returns the number of a picture in memory or -1
int Background::FindImage(const char *name) const
{
	int found = -1;
	for (int i = 0; i < NUM_BACKGROUND_IMAGES; i++)
	{
		if (stricmp(name, m_images[i].m_name.c_str()) == 0)
		{
			found = i;
			break;
		}
	}
	return found;
}

// FUNCTION: FLATOUT 0x0045fe80
// name: inferred - body of the script function LoadBackground 0x463ce0, the file is read while the menu runs
void Background::Load(const char *name)
{
	Clear();
	int image = FindImage(name);
	if (image != -1)
	{
		m_order.Remove(m_order.Find(image));
		m_order.Add(image);
		m_current = image;
		m_state = BACKGROUND_LOADED;
		return;
	}
	m_state = BACKGROUND_LOADING;
	m_fileName = name;
	m_file.Open(m_fileName.c_str(), 9);
	m_file.ReadAll(m_buffer);
	m_unk24 = 1;
	m_fileState = BACKGROUND_LOADING;
}

// FUNCTION: FLATOUT 0x0045ffb0
// name: inferred - returns the picture that Load asked for, a new one replaces the picture not used for the longest time
FullScreenImage *Background::TakeImage()
{
	if (m_state != BACKGROUND_LOADED)
		return NULL;
	if (m_fileState == BACKGROUND_LOADED)
	{
		int image = m_order.m_next->m_item;
		m_order.Remove(m_order.m_next);
		m_order.Add(image);
		m_current = image;
		m_images[image].m_name = m_fileName;
		m_images[m_current].m_image->Load(m_buffer);
	}
	m_fileState = BACKGROUND_NONE;
	m_state = BACKGROUND_NONE;
	return m_images[m_current].m_image;
}

// FUNCTION: FLATOUT 0x00461690
// name: inferred - registers the class "GUI" 0x66195c
void GUI::Register()
{
	LuaStackGuard guard(g_scriptHost->m_lua->m_state);
	RegisterObject(g_scriptHost->m_lua->m_state, "GUI");
	AddClassFunctions(g_scriptHost->m_lua->m_state, s_className, g_guiFunctions);
	m_backgroundImage = NULL;
}

// FUNCTION: FLATOUT 0x00461740
// name: inferred - only called by the script function InitMenuLoop 0x463990
void GUI::InitMenuLoop()
{
	g_race = NULL;
	m_unk118 = 0;
	m_unk11C = 0;
	m_checkDisconnect = 1;
	m_disconnected = 0;
	m_unk128 = 0;
	m_unk120 = 0;
	g_controllerManager->SetUnk14(0);

	lua_State *L = g_scriptHost->m_lua->m_state;
	WindowManager::Create();
	g_windowManager->Init(g_scriptHost->m_lua->m_state, 0);
	g_windowManager->SetSystemFont(g_ingameFont10);
	g_windowManager->AddFont("FontMenuSmall", g_ingameFont10);
	g_windowManager->AddFont("FontMenuLarge", g_ingameFont14);
	g_windowManager->AddFont("FontIngame", g_ingameFont18);
	g_windowManager->AddFont("Title14", g_fontManager->GetFont("Title14"));
	g_windowManager->AddFont("FontIngame10", g_fontManager->GetFont("Ingame10"));
	g_windowManager->AddFont("FontIngame12", g_fontManager->GetFont("Ingame12"));
	g_windowManager->AddFont("FontIngame14", g_fontManager->GetFont("Ingame14"));
	g_windowManager->AddFont("FontIngame18", g_fontManager->GetFont("Ingame18"));
	g_windowManager->AddFont("FontIngame20", g_fontManager->GetFont("Ingame20"));
	g_windowManager->AddFont("FontIngame24", g_fontManager->GetFont("Ingame24"));

	g_windowManager->SetScreenSize(g_renderDevice->m_width, g_renderDevice->m_height);
	SetNumber(L, LUA_GLOBALSINDEX, "TITLESAFE_X", 0);
	SetNumber(L, LUA_GLOBALSINDEX, "TITLESAFE_Y", 0);

	m_menu = new Menu;
	m_menu->m_font = g_fontManager->GetFont("Title14");
	m_timer.Reset();
	g_renderDevice->SetState(2, 1);
	g_renderDevice->SetState(3, 4);
	m_lastActiveController = -2;
	m_menuController = 0;
	m_videoPlaying = 0;
	m_renderScene = 0;
	m_menuScene = new MenuScene;
	m_menuScene->Register(g_scriptHost->m_lua->m_state);
	g_controllerManager->ClearInput();
	g_windowManager->m_unk24 = 0;
	m_backgroundImage = NULL;
	m_emptyMaterial = new Material("menuempty");
	m_emptyMaterial->m_unk14 = 1;
	m_emptyMaterial->m_flags = 2;

	lua_newtable(L);
	int table = lua_gettop(L);
	lua_pushstring(L, "Input");
	lua_pushvalue(L, table);
	lua_settable(L, LUA_GLOBALSINDEX);
	SetFunction(L, table, "GetControllerType", GetControllerType);
	SetFunction(L, table, "GetNumControllers", GetNumControllers);
	SetFunction(L, table, "GetControllerName", GetControllerName);
	SetFunction(L, table, "GetControllerGuid", GetControllerGuid);
	SetFunction(L, table, "GetButtonName", GetButtonName);
	SetFunction(L, table, "GetControllerFeedback", GetControllerFeedback);
	SetFunction(L, table, "RemapBegin", RemapBegin);
	SetFunction(L, table, "Remap", Remap);
	SetFunction(L, table, "RemapEnd", RemapEnd);
	SetFunction(L, table, "GetSensitivity", GetSensitivity);
	SetFunction(L, table, "SetSensitivity", SetSensitivity);
	SetFunction(L, table, "GetDeadZone", GetDeadZone);
	SetFunction(L, table, "SetDeadZone", SetDeadZone);
	SetFunction(L, table, "LoadActionMap", LoadActionMap);
	SetFunction(L, table, "SaveActionMap", SaveActionMap);
	SetFunction(L, table, "ResetActionMap", ResetActionMap);
	SetNumber(L, table, "CONTROLLER_TYPE_NONE", CONTROLLER_TYPE_NONE);
	SetNumber(L, table, "CONTROLLER_TYPE_GAMEPAD", CONTROLLER_TYPE_GAMEPAD);
	SetNumber(L, table, "CONTROLLER_TYPE_KEYBOARD", CONTROLLER_TYPE_KEYBOARD);
	SetNumber(L, table, "CONTROLLER_TYPE_WHEEL", CONTROLLER_TYPE_WHEEL);
	SetNumber(L, table, "CONTROLLER_TYPE_JOYSTICK", CONTROLLER_TYPE_JOYSTICK);
	SetNumber(L, table, "CONTROLLER_BUTTON_A", CONTROLLER_BUTTON_A);
	SetNumber(L, table, "CONTROLLER_BUTTON_B", CONTROLLER_BUTTON_B);
	SetNumber(L, table, "CONTROLLER_BUTTON_X", CONTROLLER_BUTTON_X);
	SetNumber(L, table, "CONTROLLER_BUTTON_Y", CONTROLLER_BUTTON_Y);
	SetNumber(L, table, "CONTROLLER_BUTTON_EXTRA1", CONTROLLER_BUTTON_EXTRA1);
	SetNumber(L, table, "CONTROLLER_BUTTON_EXTRA2", CONTROLLER_BUTTON_EXTRA2);
	SetNumber(L, table, "CONTROLLER_BUTTON_EXTRA3", CONTROLLER_BUTTON_EXTRA3);
	SetNumber(L, table, "CONTROLLER_BUTTON_EXTRA4", CONTROLLER_BUTTON_EXTRA4);
	SetNumber(L, table, "CONTROLLER_BUTTON_UP", CONTROLLER_BUTTON_UP);
	SetNumber(L, table, "CONTROLLER_BUTTON_DOWN", CONTROLLER_BUTTON_DOWN);
	SetNumber(L, table, "CONTROLLER_BUTTON_LEFT", CONTROLLER_BUTTON_LEFT);
	SetNumber(L, table, "CONTROLLER_BUTTON_RIGHT", CONTROLLER_BUTTON_RIGHT);
	SetNumber(L, table, "CONTROLLER_BUTTON_START", CONTROLLER_BUTTON_START);
	SetNumber(L, table, "CONTROLLER_BUTTON_SELECT", CONTROLLER_BUTTON_SELECT);
	SetNumber(L, table, "CONTROLLER_BUTTON_LEFT_TRIGGER", CONTROLLER_BUTTON_LEFT_TRIGGER);
	SetNumber(L, table, "CONTROLLER_BUTTON_RIGHT_TRIGGER", CONTROLLER_BUTTON_RIGHT_TRIGGER);
	SetNumber(L, table, "CONTROLLER_REMAP_DONE", CONTROLLER_REMAP_DONE);
	SetNumber(L, table, "CONTROLLER_REMAP_ERROR", CONTROLLER_REMAP_ERROR);
	SetNumber(L, table, "CONTROLLER_REMAP_PENDING", CONTROLLER_REMAP_PENDING);
	m_unk114 = 0;
	m_inMessageDialog = 0;
	m_unk230 = 0;
	m_showMusicInfo = 0;
	m_unk18 = 0.0f;
	m_unk100 = 0;
	m_unk0 = 0;
	m_unk104[0] = 0;
}

// FUNCTION: FLATOUT 0x00462010
// name: inferred - only called by the script function of this name
void GUI::DeinitMenuLoop()
{
	m_menuScene->Unload();
	delete m_menuScene;
	m_background.Release();
	if (m_emptyMaterial)
	{
		delete m_emptyMaterial;
		m_emptyMaterial = NULL;
	}
	m_backgroundImage = NULL;
	g_windowManager->m_unk24 = 1;
	g_controllerManager->StopTextInput();
	delete m_menu;
	WindowManager::Destroy();
}

// FUNCTION: FLATOUT 0x004620f0
// name: inferred - only called by the script function of this name
void GUI::ResetMenuTimer()
{
	m_timer.Reset();
}

// FUNCTION: FLATOUT 0x00462150
// name: inferred - only called by the script function of this name
void GUI::LoadResources()
{
	if (g_networkScript)
		g_networkScript->StartUpdateThread();
	LoadingScreen *loadingScreen = g_loadingScreen;
	if (!loadingScreen)
	{
		loadingScreen = new LoadingScreen;
		loadingScreen->Start(2, g_fontManager->GetFont("Ingame12"), GetPhrase(776), UpdateSound);
		loadingScreen->AddProgress(0.0f);
	}
	m_musicBar.m_texture = g_textureManager->Load("data/global/overlay/musicbar.tga", 1, 4);
	m_musicBar.m_unk14 = 1;
	m_musicBar.m_unk18 = 0;
	m_musicBar.m_flags = 14;
	g_windowManager->LoadResources(0);
	m_menuScene->Load(this, loadingScreen);

	TextureManager *textures = g_textureManager;
	int numTextures = textures->m_groups[0].m_textures.m_count + textures->m_groups[1].m_textures.m_count + textures->m_groups[2].m_textures.m_count;
	for (int group = 0; group < NUM_TEXTURE_GROUPS; group++)
	{
		for (int i = 0; i < textures->m_groups[group].m_textures.m_count; i++)
		{
			textures->UploadNext(group);
			loadingScreen->AddProgress(1.0f / numTextures);
		}
	}
	m_menu->Reset();
	m_timer.Reset();
	m_fade = 1.0f;
	m_background.Init();
	ResetAllowedControllers();
	LoadMenuSounds();
	FSOUND_SetSFXMasterVolume(0);
	g_sfxMuted = true;
	loadingScreen->EndPart();
	loadingScreen->End();
	delete loadingScreen;
	LoadCredits();
}

// FUNCTION: FLATOUT 0x00462460
// name: inferred - only called by the script function of this name
void GUI::FreeResources()
{
	m_background.Clear();
	while (HasBfsRequests())
		g_bfsManager->UpdateRequests();
	free(m_creditsText);
	m_creditsText = NULL;
	free(m_creditsLines);
	m_creditsLines = NULL;
	delete[] m_creditsPictures;
	m_creditsPictures = NULL;
	g_textureManager->ReleaseGroup(0);
	m_menu->Reset();
}

// FUNCTION: FLATOUT 0x00462500
// name: inferred - script function "CheckControllerDisconnect" sets the first condition
void GUI::CheckDisconnect()
{
	if (m_checkDisconnect && !m_unk118)
	{
		if (m_menuController == 0)
			m_disconnected = g_controllerManager->m_unk8 == 0;
		else
			m_disconnected = !g_controllerManager->m_controllers[m_menuController - 1]->IsActive();
	}
	else
		m_disconnected = 0;
}

// FUNCTION: FLATOUT 0x00462560
// name: inferred - gives the buttons of the controllers to the windows, only the first button counts in one frame
int GUI::HandleInput()
{
	int active = 1;
	if (m_fading || m_background.m_state || m_menuScene->m_car.m_state || m_menuScene->m_fading)
		active = 0;
	if (!m_unk104[1] && IsMenuActionPressed(8))
	{
		m_unk104[1] = 1;
		m_lastActiveController = g_controllerManager->m_lastController + 1;
		if (active)
			g_windowManager->PostKeyEvent(0, 8, 0);
	}
	if (!m_unk104[1] && IsMenuActionPressed(0))
	{
		m_unk104[1] = 1;
		m_lastActiveController = g_controllerManager->m_lastController + 1;
		if (active)
			g_windowManager->PostKeyEvent(0, 8, 0);
	}
	if (!m_unk104[1] && IsMenuActionPressed(9))
	{
		m_unk104[1] = 1;
		m_lastActiveController = g_controllerManager->m_lastController + 1;
		if (active)
			g_windowManager->PostKeyEvent(0, 9, 0);
	}
	if (!m_unk104[1] && IsMenuActionPressed(1))
	{
		m_unk104[1] = 1;
		m_lastActiveController = g_controllerManager->m_lastController + 1;
		if (active)
			g_windowManager->PostKeyEvent(0, 9, 0);
	}
	if (!m_unk104[1] && IsMenuActionPressed(2))
	{
		m_unk104[1] = 1;
		m_lastActiveController = g_controllerManager->m_lastController + 1;
		if (active)
			g_windowManager->PostKeyEvent(0, 2, 0);
	}
	if (KeyboardController::IsKeyPressed(VK_DELETE) && active)
		g_windowManager->PostKeyEvent(0, 3, 0);
	if (IsMenuActionPressed(10))
	{
		m_lastActiveController = g_controllerManager->m_lastController + 1;
		g_windowManager->PostKeyEvent(0, 10, 0);
	}
	if (IsMenuActionPressed(11))
	{
		m_lastActiveController = g_controllerManager->m_lastController + 1;
		g_windowManager->PostKeyEvent(0, 11, 0);
	}
	if (IsMenuActionPressed(12))
	{
		m_lastActiveController = g_controllerManager->m_lastController + 1;
		g_windowManager->PostKeyEvent(0, 12, 0);
	}
	if (IsMenuActionPressed(13))
	{
		m_lastActiveController = g_controllerManager->m_lastController + 1;
		g_windowManager->PostKeyEvent(0, 13, 0);
	}
	return 1;
}

// FUNCTION: FLATOUT 0x00462900
// name: inferred - lets the window manager handle its events
int UpdateWindows()
{
	g_windowManager->Update();
	return 1;
}

// FUNCTION: FLATOUT 0x00462930
// name: inferred - only called by the script function of this name, one frame of the menu. Returns 0 when the menu ends.
int GUI::MenuLoop()
{
	RenderDevice *device = g_renderDevice;
	m_unk104[1] = 0;
	if (g_networkScript)
		g_networkScript->m_unk11 = false;
	if (g_windowManager->m_menuActive && !g_application->m_unk2C)
	{
		g_application->PumpMessages(s_lostDevice != NULL);
		if (!device->m_unk10[3])
		{
			s_lostDevice = device;
			return 1;
		}
		if (s_lostDevice)
		{
			s_lostDevice = NULL;
			m_timer.Reset();
		}
		do
		{
			m_timer.Update();
			s_restTime += m_timer.m_frameTime;
		} while (s_restTime < 10);
		unsigned int time = s_restTime - s_restTime % 10;
		s_restTime %= 10;
		float frameTime = time * 0.001f;
		m_unk18 += frameTime;
		Fsm::UpdateAll(frameTime);
		if (m_fading)
			m_fadeTime += frameTime;
		if (m_fadeOnRequested)
		{
			m_unk164 += frameTime;
			if (!m_menu->m_unk24 && !m_menuScene->m_fading && !m_background.m_state)
			{
				StartFadeOn();
				m_fadeOnRequested = 0;
			}
		}
		if (m_fading)
		{
			float amount = m_fadeTime * (1.0f / 0.3f);
			if (amount >= 1.0f)
			{
				m_fading = 0;
				m_fade = m_fadeTarget;
				if (m_fade == 1.0f && m_backgroundName == "" && m_backgroundVisible)
				{
					m_renderScene = 1;
					m_backgroundVisible = 0;
				}
			}
			else
				m_fade = (m_fadeTarget - m_fadeStart) * amount + m_fadeStart;
		}
		m_background.Update();
		if (m_background.m_state == BACKGROUND_LOADED && !m_fading && !m_menuScene->m_fading)
		{
			m_backgroundImage = m_background.TakeImage();
			if (m_backgroundName != "")
			{
				m_backgroundVisible = 1;
				m_renderScene = 0;
				m_fadeOnRequested = 1;
				m_unk164 = 0.0f;
			}
			else
			{
				m_renderScene = 1;
				m_backgroundVisible = 0;
			}
		}
		if (m_unk100 && !m_fading)
		{
			m_backgroundVisible = 0;
			m_renderScene = 1;
			m_fadeOnRequested = 0;
			m_unk100 = 0;
		}
		g_controllerManager->Poll();
		m_unk11C = 0;
		m_unk118 = 0;
		CheckDisconnect();
		if (g_game->m_saveFlowState)
			g_game->AdvanceSaveFlow();
		if (!m_unk104[0] && !m_unk11C)
			HandleInput();
		UpdateWindows();
		if (g_networkScript)
			g_networkScript->Update();
		g_game->UpdateSaveState();
		m_menu->Update(m_unk18, frameTime);
		m_menuScene->m_unk10 = m_menu->m_unk24;
		m_menuScene->Update(frameTime);
		UpdateWindows();

		if (device->BeginFrame(0.0f))
		{
			device->Clear(Color(0, 0, 0, 0), 1.0f, CLEAR_COLOR | CLEAR_DEPTH);
			if (m_backgroundImage && m_backgroundVisible)
			{
				if (m_fade < 1.0f)
					m_backgroundImage->Draw(1.0f - m_fade);
			}
			else if (m_renderScene && !m_videoPlaying)
			{
				device->SetState(2, 1);
				device->SetState(3, 4);
				m_menuScene->Draw();
			}
			else
				device->Clear(Color(0, 0, 0, 0), 1.0f, CLEAR_COLOR | CLEAR_DEPTH);
			device->SetState(2, 0);
			device->SetState(3, 8);
			device->SetState(8, 0);
			device->Unk40();
			device->Unk84(0);
			if (!m_videoPlaying)
			{
				m_menu->DrawItems();
				g_windowManager->DrawLayer(0);
				g_windowManager->DrawLayer(1);
				g_windowManager->DrawLayer(2);
				m_menu->DrawResources();
				g_windowManager->DrawLayer(3);
				g_windowManager->DrawLayer(4);
				m_menu->DrawTitle();
				g_windowManager->DrawLayer(5);
				g_windowManager->DrawLayer(6);
				if (m_showMusicInfo)
				{
					int musicTime = (unsigned int)(m_unk18 * 1000.0f);
					DrawMusicInfo(musicTime - m_musicInfoTime, MUSIC_INFO_DURATION);
					if ((int)(musicTime - m_musicInfoTime) >= MUSIC_INFO_DURATION)
					{
						m_unk230 = 1;
						m_showMusicInfo = 0;
					}
				}
				if (m_unk114)
					DrawMessage();
			}
			else
			{
				m_videoPlaying = m_video.m_player->Update();
				if (!m_videoPlaying)
					m_video.CloseFile();
			}
			if (!m_videoPlaying && (m_disconnected || m_unk11C))
				DrawDisconnected(m_unk11C ? m_unk120 : m_menuController);
			device->Unk44();
			device->EndFrame();
			device->Present();
		}
		g_controllerManager->ClearPressed();
	}
	UpdateSound();
	if (g_networkScript)
		g_networkScript->m_unk11 = true;
	return !g_application->m_unk2C && g_windowManager->m_menuActive;
}

// FUNCTION: FLATOUT 0x00462f30
// name: inferred - same fade as MenuScene::StartFadeOff 0x4666f0, here for the background picture
void GUI::StartFadeOff()
{
	m_fadeOnRequested = 0;
	m_fadeStart = m_fade;
	m_fadeTarget = 1.0f;
	m_fadeTime = m_fade * 0.3f;
	m_fading = 1;
}

// FUNCTION: FLATOUT 0x00462f70
// name: inferred - same fade as MenuScene::StartFadeOn 0x466730
void GUI::StartFadeOn()
{
	m_fadeStart = m_fade;
	m_fadeTarget = 0.0f;
	m_fadeTime = (1.0f - m_fade) * 0.3f;
	m_fading = 1;
}

// FUNCTION: FLATOUT 0x00462fb0
// name: inferred - message in the middle of the screen, 0x462930 calls it when the controller of the menu is gone
void GUI::DrawDisconnected(int controller)
{
	RenderDevice *device = g_renderDevice;
	Font *font = g_fontManager->GetFont("Ingame12");
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_color.m_value = 0xFFFFFFFF;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	device->Unk40();

	Quad quad;
	quad.m_left = scaleX * 0.0f;
	quad.m_top = scaleY * 120.0f;
	quad.m_right = scaleX * 640.0f;
	quad.m_bottom = scaleY * 360.0f;
	quad.m_color.m_value = 0x7F000000;
	quad.m_sourceLeft = 0.0f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 1.0f;
	quad.m_sourceBottom = 1.0f;
	device->SetMaterial(m_emptyMaterial);
	device->DrawQuad(quad);

	wchar_t text[256];
	if (controller)
		swprintf(text, GetPhrase(254), controller);
	else
		swprintf(text, GetPhrase(256));
	unsigned int alignment = font->GetAlignment();
	font->SetAlignment(1);
	font->DrawWrapped(scaleX * 320.0f, scaleY * 160.0f, scaleX * 404.0f, text);
	font->SetAlignment(alignment);
	device->Unk44();
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
}

// FUNCTION: FLATOUT 0x00463180
// name: inferred - only called by the script function of this name, the menu over a running race
int GUI::MenuLoopIngame()
{
	RenderDevice *device = g_renderDevice;
	if (g_windowManager->m_menuActive && !g_application->m_unk2C)
	{
		m_timer.Update();
		float frameTime = m_timer.m_frameTime * 0.001f;
		m_unk18 += frameTime;
		HandleInput();
		UpdateWindows();
		m_menu->Update(m_unk18, frameTime);
		m_menu->DrawItems();
		g_windowManager->Draw();
		m_menu->DrawTitle();
		device->Unk44();
	}
	return g_windowManager->m_menuActive != 0;
}

// FUNCTION: FLATOUT 0x00463250
// name: inferred - only called by the script function of this name, waits for an answer and returns 1 for yes
int GUI::ConfirmationDialog(const wchar_t *text)
{
	RenderDevice *device = g_renderDevice;
	Controller *controller = g_controllerManager->m_controllers[m_menuController];
	int result = 0;
	int answered = 0;
	Font *font = g_fontManager->GetFont("Ingame12");
	int width = device->m_width;
	int height = device->m_height;
	float scaleX = width * (1.0f / 640.0f);
	float scaleY = height * (1.0f / 480.0f);
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_color.m_value = 0xFFFFFFFF;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	while (!g_application->m_unk2C && !answered)
	{
		g_application->PumpMessages(0);
		if (!device->m_unk10[3])
			continue;
		do
		{
			m_timer.Update();
			s_restTime += m_timer.m_frameTime;
		} while (s_restTime < 10);
		unsigned int time = s_restTime - s_restTime % 10;
		s_restTime %= 10;
		float frameTime = time * 0.001f;
		m_unk18 += frameTime;
		Fsm::UpdateAll(frameTime);
		UpdateWindows();
		g_controllerManager->Poll();
		if (controller->IsActionPressed(8))
		{
			result = 1;
			answered = 1;
		}
		if (controller->IsActionPressed(9))
		{
			result = 0;
			answered = 1;
		}
		g_controllerManager->ClearPressed();
		if (device->BeginFrame(0.0f))
		{
			if (m_backgroundImage && !m_renderScene)
				m_backgroundImage->Draw(1.0f - m_fade);
			else
				device->Clear(Color(0, 0, 0, 0), 1.0f, CLEAR_COLOR | CLEAR_DEPTH);
			if (m_renderScene)
				m_menuScene->Update(frameTime);
			device->Unk40();
			device->Unk84(0);
			m_menu->DrawItems();
			g_windowManager->DrawLayer(0);
			g_windowManager->DrawLayer(1);
			g_windowManager->DrawLayer(2);
			g_windowManager->DrawLayer(3);
			g_windowManager->DrawLayer(4);
			m_menu->DrawTitle();
			g_windowManager->DrawLayer(5);
			g_windowManager->DrawLayer(6);

			Quad quad;
			quad.m_left = scaleX * 0.0f;
			quad.m_top = scaleY * 120.0f;
			quad.m_right = scaleX * 640.0f;
			quad.m_bottom = scaleY * 360.0f;
			quad.m_color.m_value = 0x7F000000;
			quad.m_sourceLeft = 0.0f;
			quad.m_sourceTop = 0.0f;
			quad.m_sourceRight = 1.0f;
			quad.m_sourceBottom = 1.0f;
			device->SetMaterial(m_emptyMaterial);
			device->DrawQuad(quad);

			int lines = CountLines(text);
			float y = (scaleY * 200.0f - lines * font->m_scaleY * font->m_lineHeight) * 0.5f + scaleY * 120.0f;
			float x = scaleX * 320.0f;
			const wchar_t *rest = text;
			while (*rest)
			{
				wchar_t line[128];
				int length = 0;
				while (rest[length] != L'\n' && rest[length])
				{
					line[length] = rest[length];
					length++;
				}
				line[length] = 0;
				float lineWidth = font->GetTextWidth(line);
				font->Draw(x - lineWidth * 0.5f, y, 0, 0.0f, line);
				y += font->m_scaleY * font->m_lineHeight;
				if (!rest[length])
					break;
				rest += length + 1;
			}
			device->Unk44();
			device->EndFrame();
			device->Present();
		}
	}
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	g_controllerManager->Poll();
	g_controllerManager->ClearPressed();
	return result;
}

// FUNCTION: FLATOUT 0x004637e0
// name: inferred - half transparent black over the whole screen
void GUI::DrawDarkScreen()
{
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();

	Quad quad;
	quad.m_left = scaleX * 0.0f;
	quad.m_top = scaleY * 0.0f;
	quad.m_right = scaleX * 640.0f;
	quad.m_bottom = scaleY * 480.0f;
	quad.m_color.m_value = 0x7F000000;
	quad.m_sourceLeft = 0.0f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 1.0f;
	quad.m_sourceBottom = 1.0f;
	device->SetMaterial(m_emptyMaterial);
	device->DrawQuad(quad);
	device->Unk44();
}

// FUNCTION: FLATOUT 0x004638a0
// name: inferred - the text of the script function MessageDialog 0x464040, until its time is over
void GUI::DrawMessage()
{
	RenderDevice *device = g_renderDevice;
	Font *font = g_fontManager->GetFont("Ingame12");
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	font->m_color.m_value = 0xFFFFFFFF;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	device->Unk40();
	DrawDarkScreen();
	font->SetAlignment(1);
	font->DrawWrapped(scaleX * 320.0f, scaleY * 120.0f, scaleX * 640.0f, m_message.c_str());
	font->SetAlignment(0);
	device->Unk44();
	if (m_unk18 >= m_messageEndTime)
	{
		m_inMessageDialog = 0;
		if (g_game->m_saveState == 0)
			m_unk114 = 0;
	}
}

// FUNCTION: FLATOUT 0x00463990
// name: script - registered in table 0x659a80
static int InitMenuLoop(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->InitMenuLoop();
	return 0;
}

// FUNCTION: FLATOUT 0x004639e0
// name: script - registered in table 0x659a80
static int DeinitMenuLoop(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->DeinitMenuLoop();
	return 0;
}

// FUNCTION: FLATOUT 0x00463a30
// name: script - registered in table 0x659a80
static int ResetMenuTimer(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->ResetMenuTimer();
	return 0;
}

// FUNCTION: FLATOUT 0x00463a80
// name: script - registered in table 0x659a80
static int MenuLoop(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	if (!(*gui)->MenuLoop())
	{
		lua_pushnil(L);
		return 1;
	}
	lua_pushnumber(L, 1);
	return 1;
}

// FUNCTION: FLATOUT 0x00463af0
// name: script - registered in table 0x659a80
static int MenuLoopIngame(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	if (!(*gui)->MenuLoopIngame())
	{
		lua_pushnil(L);
		return 1;
	}
	lua_pushnumber(L, 1);
	return 1;
}

// FUNCTION: FLATOUT 0x00463b60
// name: script - registered in table 0x659a80
static int LoadResources(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->LoadResources();
	return 0;
}

// FUNCTION: FLATOUT 0x00463bb0
// name: script - registered in table 0x659a80
static int FreeResources(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->FreeResources();
	return 0;
}

// FUNCTION: FLATOUT 0x00463c00
// name: script - registered in table 0x659a80
static int GetTime(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	lua_pushnumber(L, (lua_Number)(*gui)->m_timer.m_time);
	return 1;
}

// FUNCTION: FLATOUT 0x00463c70
// name: script - registered in table 0x659a80
static int SetRenderScene(lua_State *L)
{
	GUI *gui = *CheckObject<GUI>(L, 1);
	gui->SetRenderScene((unsigned int)luaL_checknumber(L, 2));
	return 0;
}

// FUNCTION: FLATOUT 0x00463ce0
// name: script - registered in table 0x659a80
static int LoadBackground(lua_State *L)
{
	GUI *gui = *CheckObject<GUI>(L, 1);
	if (!lua_isstring(L, 2))
	{
		gui->m_background.Clear();
		gui->m_backgroundName = "";
		gui->StartFadeOff();
		gui->m_unk100 = 1;
		return 0;
	}
	const char *name = luaL_checkstring(L, 2);
	if (gui->m_backgroundName != name)
	{
		gui->m_backgroundName = name;
		gui->m_background.Load(gui->m_backgroundName.c_str());
		if (gui->m_renderScene)
			gui->m_menuScene->StartFadeOff();
		else
			gui->StartFadeOff();
		gui->m_fadeOnRequested = 0;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00463e40
// name: script - registered in table 0x659a80
static int GetMenuController(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	lua_pushnumber(L, (lua_Number)(*gui)->m_menuController);
	return 1;
}

// FUNCTION: FLATOUT 0x00463ea0
// name: script - registered in table 0x659a80
static int UploadTextures(lua_State *L)
{
	CheckObject<GUI>(L, 1);
	if (g_windowManager->m_unk30)
	{
		TextureManager *textures = g_textureManager;
		int count = textures->m_groups[0].m_textures.m_count;
		for (int i = 0; i < count; i++)
			textures->UploadNext(0);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00463f10
// name: script - registered in table 0x659a80
static int BackgroundVisible(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	lua_pushboolean(L, (*gui)->m_backgroundVisible);
	return 1;
}

// FUNCTION: FLATOUT 0x00463f70
// name: script - registered in table 0x659a80
static int SetRaceController(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->m_raceController = (unsigned int)luaL_checknumber(L, 2);
	return 0;
}

// FUNCTION: FLATOUT 0x00463fd0
// name: script - registered in table 0x659a80
static int ConfirmationDialog(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	size_t length;
	const char *text = luaL_checklstring(L, 2, &length);
	lua_pushboolean(L, (*gui)->ConfirmationDialog((const wchar_t *)text));
	return 1;
}

// FUNCTION: FLATOUT 0x00464040
// name: script - registered in table 0x659a80
static int MessageDialog(lua_State *L)
{
	GUI *gui = *CheckObject<GUI>(L, 1);
	size_t length;
	const wchar_t *text = (const wchar_t *)luaL_checklstring(L, 2, &length);
	float time = 3.0f;
	if (lua_isnumber(L, 3))
		time = lua_tonumber(L, 3);
	gui->ShowMessage(text, time);
	return 0;
}

// FUNCTION: FLATOUT 0x00464100
// name: script - registered in table 0x659a80
static int InMessageDialog(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	lua_pushboolean(L, (*gui)->m_inMessageDialog);
	return 1;
}

// FUNCTION: FLATOUT 0x00464160
// name: script - registered in table 0x659a80
static int GetActiveControllers(lua_State *L)
{
	CheckObject<GUI>(L, 1);
	lua_newtable(L);
	int table = lua_gettop(L);
	lua_pushboolean(L, true);
	lua_rawseti(L, table, 1);
	return 1;
}

// FUNCTION: FLATOUT 0x004641d0
// name: script - registered in table 0x659a80
static int ResetAllowedControllers(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->ResetAllowedControllers();
	return 0;
}

// FUNCTION: FLATOUT 0x00464230
// name: script - registered in table 0x659a80
static int SetControllerAllowed(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	unsigned int controller = (unsigned int)luaL_checknumber(L, 2);
	unsigned int allowed = (unsigned int)luaL_checknumber(L, 3);
	(*gui)->SetControllerAllowed(controller, allowed != 0);
	return 0;
}

// FUNCTION: FLATOUT 0x004642b0
// name: script - registered in table 0x659a80
static int GetLastActiveController(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	lua_pushnumber(L, (lua_Number)(*gui)->m_lastActiveController);
	return 1;
}

// FUNCTION: FLATOUT 0x00464310
// name: script - registered in table 0x659a80
static int PlayVideo(lua_State *L)
{
	GUI *gui = *CheckObject<GUI>(L, 1);
	char fileName[128];
	sprintf(fileName, "%s.avi", luaL_checkstring(L, 2));
	gui->m_videoPlaying = gui->m_video.Open(fileName, 0);
	if (gui->m_videoPlaying)
	{
		g_controllerManager->Poll();
		g_controllerManager->ClearPressed();
		if (gui->m_video.m_player->m_file)
			gui->m_videoPlaying = gui->m_video.m_player->Play();
		else
			gui->m_videoPlaying = 1;
		VideoPlayer *player = gui->m_video.m_player;
		if (player->m_file)
		{
			delete player->m_file;
			player->m_file = NULL;
		}
		gui->m_videoPlaying = 0;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00464430
// name: script - registered in table 0x659a80
static int PlayCredits(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->PlayCredits();
	return 0;
}

// FUNCTION: FLATOUT 0x00464480
// name: script - registered in table 0x659a80
static int IsVideoPlaying(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	lua_pushboolean(L, (*gui)->m_videoPlaying);
	return 1;
}

// FUNCTION: FLATOUT 0x004644d0
// name: script - registered in table "Input" by 0x461690
int GetControllerType(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_controllerManager->m_controllers[LuaValue(L, 1).ToInt()]->m_type);
	return 1;
}

// FUNCTION: FLATOUT 0x00464520
// name: string - "GetNumControllers" 0x661868 is passed to Lua together with this function in 0x461690
int GetNumControllers(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_controllerManager->m_numControllers);
	return 1;
}

// FUNCTION: FLATOUT 0x00464550
// name: script - registered in the table "Input" by 0x461740
int GetControllerName(lua_State *L)
{
	const char *name = g_controllerManager->m_controllers[LuaValue(L, 1).ToInt()]->m_name;
	wchar_t text[256];
	if (strcmp(name, "Keyboard") == 0)
		wcscpy(text, GetPhrase(901));
	else
	{
		char buffer[256];
		strcpy(buffer, name);
		if (strlen(buffer) > 15)
		{
			buffer[12] = 0;
			swprintf(text, L"%S...", buffer);
		}
		else
			swprintf(text, L"%S", buffer);
	}
	lua_pushlstring(L, (const char *)text, (wcslen(text) + 1) * sizeof(wchar_t));
	return 1;
}

// FUNCTION: FLATOUT 0x00464670
// name: script - registered in the table "Input" by 0x461740
int GetControllerGuid(lua_State *L)
{
	Controller *controller = g_controllerManager->m_controllers[LuaValue(L, 1).ToInt()];
	lua_pushstring(L, GuidToString((const unsigned char *)&controller->m_guid));
	return 1;
}

// FUNCTION: FLATOUT 0x004646c0
// name: script - registered in table "Input" by 0x461690
int GetControllerFeedback(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	bool hasForces = g_controllerManager->m_controllers[controller]->HasForces();
	lua_pushboolean(L, hasForces);
	return 1;
}

// FUNCTION: FLATOUT 0x00464710
// name: script - registered in table "Input" by 0x461690
int GetButtonName(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	int action = LuaValue(L, 2).ToInt();
	wchar_t name[256];
	swprintf(name, L"%S", g_controllerManager->m_controllers[controller]->m_bindingNames[action]);
	lua_pushlstring(L, (const char *)name, (wcslen(name) + 1) * sizeof(wchar_t));
	return 1;
}

// FUNCTION: FLATOUT 0x004647a0
// name: script - registered in table "Input" by 0x461690
int RemapBegin(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	int action = LuaValue(L, 2).ToInt();
	g_controllerManager->m_controllers[controller]->RemapBegin(action);
	return 0;
}

// FUNCTION: FLATOUT 0x004647f0
// name: script - registered in table "Input" by 0x461690
int Remap(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	int action = LuaValue(L, 2).ToInt();	// read by the original too, Controller::Remap has no parameter for it
	lua_Number result = (lua_Number)g_controllerManager->m_controllers[controller]->Remap();
	lua_pushnumber(L, result);
	return 1;
}

// FUNCTION: FLATOUT 0x00464860
// name: string - "RemapEnd" 0x6617f8 is passed to Lua together with this function in 0x461690
int RemapEnd(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	g_controllerManager->m_controllers[controller]->RemapEnd();
	return 0;
}

// FUNCTION: FLATOUT 0x00464890
// name: script - registered in table "Input" by 0x461690
int GetSensitivity(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	lua_Number sensitivity = (lua_Number)g_controllerManager->m_controllers[controller]->GetSensitivity();
	lua_pushnumber(L, sensitivity);
	return 1;
}

// FUNCTION: FLATOUT 0x004648e0
// name: script - registered in table "Input" by 0x461690
int SetSensitivity(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	int sensitivity = LuaValue(L, 2).ToInt();
	g_controllerManager->m_controllers[controller]->SetSensitivity(sensitivity);
	return 0;
}

// FUNCTION: FLATOUT 0x00464930
// name: script - registered in table "Input" by 0x461690
int GetDeadZone(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	lua_Number deadZone = (lua_Number)g_controllerManager->m_controllers[controller]->GetDeadZone();
	lua_pushnumber(L, deadZone);
	return 1;
}

// FUNCTION: FLATOUT 0x00464980
// name: script - registered in table "Input" by 0x461690
int SetDeadZone(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	int deadZone = LuaValue(L, 2).ToInt();
	g_controllerManager->m_controllers[controller]->SetDeadZone(deadZone);
	return 0;
}

// FUNCTION: FLATOUT 0x004649d0
// name: script - registered in the table "Input" by 0x461740
int LoadActionMap(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	g_controllerManager->m_controllers[controller]->LoadActionMap();
	return 0;
}

// FUNCTION: FLATOUT 0x00464a10
// name: script - registered in the table "Input" by 0x461740
int SaveActionMap(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	g_controllerManager->m_controllers[controller]->SaveActionMap();
	return 0;
}

// FUNCTION: FLATOUT 0x00464a40
// name: string - "ResetActionMap" 0x661790 is passed to Lua together with this function in 0x461690
int ResetActionMap(lua_State *L)
{
	int controller = LuaValue(L, 1).ToInt();
	g_controllerManager->m_controllers[controller]->ResetActionMap();
	return 0;
}

// FUNCTION: FLATOUT 0x00464a70
// name: script - registered in table 0x659a80
static int SetVibration(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	if (lua_toboolean(L, 2))
		g_controllerManager->m_controllers[(*gui)->m_lastActiveController - 1]->SetVibration();
	return 0;
}

// FUNCTION: FLATOUT 0x00464ae0
// name: script - registered in table 0x659a80
static int SetControllerLayout(lua_State *L)
{
	CheckObject<GUI>(L, 1);
	int layout = (int)(unsigned int)luaL_checknumber(L, 2);
	g_settings.m_controller->m_layout = layout;
	for (unsigned int i = 0; i < g_controllerManager->m_numControllers; i++)
	{
		Controller *controller = g_controllerManager->m_controllers[i];
		if (controller)
			controller->SetLayout(layout);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00464b80
// name: script - registered in table 0x659a80
static int CheckControllerDisconnect(lua_State *L)
{
	GUI **gui = CheckObject<GUI>(L, 1);
	(*gui)->m_checkDisconnect = (unsigned int)luaL_checknumber(L, 2) != 0;
	return 0;
}

// FUNCTION: FLATOUT 0x00464bf0
// name: inferred - artist and title of the menu music, the bar slides in from the right and out again
void GUI::DrawMusicInfo(int time, int duration)
{
	RenderDevice *device = g_renderDevice;
	Quad quad;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	float amount = 1.0f;
	if ((float)time < 1000.0f)
		amount = cosf(time * (3.1415927f / 2000.0f) - 1.5707964f);
	else if (time > duration - 1000)
		amount = cosf((duration - time) * (3.1415927f / 2000.0f) - 1.5707964f);
	float x = 640.0f - amount * 308.0f;
	float y = scaleY * 2.0f;
	quad.m_color.m_value = 0xFFFFFFFF;
	quad.m_left = x * scaleX;
	quad.m_top = y * scaleY;
	quad.m_right = (x + 256.0f) * scaleX;
	quad.m_bottom = (y + 64.0f) * scaleY;
	quad.m_sourceLeft = 0.0f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 1.0f;
	quad.m_sourceBottom = 1.0f;
	device->SetMaterial(&m_musicBar);
	device->DrawQuad(quad);

	Font *font = g_fontManager->GetFont("Ingame10");
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	Color oldColor = font->m_color;
	font->m_color.m_value = 0xFFFFFFFF;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	float textX = (x + 12.0f) * scaleX;
	float textY = (y + 12.0f) * scaleY;
	font->Draw(textX, textY, 0, 0.0f, L"Central Supply Chain");
	font->m_color.m_value = g_palette[2];
	font->DrawFormatted(textX, textY + scaleY * 17.0f, L"Flatout");
	font->m_color = oldColor;
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
}

// FUNCTION: FLATOUT 0x00464dc0
// name: script - registered in table 0x659a80
static int ShowMusicInfo(lua_State *L)
{
	GUI *gui = *CheckObject<GUI>(L, 1);
	if (!gui->m_showMusicInfo && !gui->m_unk230)
	{
		gui->m_showMusicInfo = 1;
		gui->m_musicInfoTime = (unsigned int)(gui->m_unk18 * 1000.0f);
	}
	return 0;
}

// Incomplete: the retail table has 29 entries, the others are not written yet.
const luaL_reg g_guiFunctions[] =
{
	{ "InitMenuLoop", InitMenuLoop },
	{ "DeinitMenuLoop", DeinitMenuLoop },
	{ "ResetMenuTimer", ResetMenuTimer },
	{ "MenuLoop", MenuLoop },
	{ "MenuLoopIngame", MenuLoopIngame },
	{ "LoadResources", LoadResources },
	{ "FreeResources", FreeResources },
	{ "GetTime", GetTime },
	{ "SetRenderScene", SetRenderScene },
	{ "LoadBackground", LoadBackground },
	{ "GetMenuController", GetMenuController },
	{ "UploadTextures", UploadTextures },
	{ "BackgroundVisible", BackgroundVisible },
	{ "SetRaceController", SetRaceController },
	{ "ConfirmationDialog", ConfirmationDialog },
	{ "MessageDialog", MessageDialog },
	{ "InMessageDialog", InMessageDialog },
	{ "GetActiveControllers", GetActiveControllers },
	{ "GetLastActiveController", GetLastActiveController },
	{ "ResetAllowedControllers", ResetAllowedControllers },
	{ "SetControllerAllowed", SetControllerAllowed },
	{ "PlayCredits", PlayCredits },
	{ "PlayVideo", PlayVideo },
	{ "ShowMusicInfo", ShowMusicInfo },
	{ "IsVideoPlaying", IsVideoPlaying },
	{ "SetVibration", SetVibration },
	{ "SetControllerLayout", SetControllerLayout },
	{ "CheckControllerDisconnect", CheckControllerDisconnect },
	{ NULL, NULL }
};
