// The menu that a race shows itself: start, pause, options, results and replay.
// File name: inferred (the constructor 0x458130 loads "ingame_menuitems.tga" and "race_start_items.tga").
#ifndef INGAMEMENU_H
#define INGAMEMENU_H

#include "Array.h"
#include "FixedArray.h"
#include "Font.h"
#include "Material.h"
#include "RenderDevice.h"
#include "VectorMath.h"

// name: inferred - actions of the controllers in menus, named after what the functions here do with them
enum MenuAction
{
	MENUACTION_START = 0,
	MENUACTION_OK = 8,
	MENUACTION_BACK = 9,
	MENUACTION_UP = 10,
	MENUACTION_DOWN = 11,
	MENUACTION_LEFT = 12,
	MENUACTION_RIGHT = 13
};

enum
{
	MAX_MENU_ITEMS = 8	// name: inferred - room for item states before +0x4C
};

// name: inferred - what the menu shows. 0x459f10 has one function for each number, the functions return the next one.
enum IngameMenuState
{
	INGAMEMENU_NONE,
	INGAMEMENU_PAUSE,
	INGAMEMENU_START,
	INGAMEMENU_START_REPLAY,
	INGAMEMENU_QUIT,
	INGAMEMENU_RESTART,
	INGAMEMENU_COUNTDOWN,
	INGAMEMENU_FINISH,
	INGAMEMENU_AFTER_SAVE,
	INGAMEMENU_SOUND_OPTIONS,
	INGAMEMENU_CONFIRM_QUIT,
	INGAMEMENU_RESULTS,
	INGAMEMENU_REPLAY,
	INGAMEMENU_STUNT_FINISH,
	INGAMEMENU_STUNT_PAUSE,
	INGAMEMENU_REPLAY_QUIT,
	INGAMEMENU_SAVE,
	INGAMEMENU_INFO,
	INGAMEMENU_CONNECTION_LOST,
	INGAMEMENU_CONFIRM_RESTART = 21,
	INGAMEMENU_STUNT_CONFIRM_QUIT
};

// name: inferred - pictures of buttons, in the order in which 0x458130 reads them from data/menu/common.bed
enum ButtonSymbol
{
	SYMBOL_XBOX_A = 4,
	NUM_SYMBOLS = 14
};

class GUI;
class Texture;

// name: inferred - the race draws one while it runs, 0x458130 fills it and 0x459970 frees it
class IngameMenu
{
public:
	IngameMenu(void *unk50);	// 0x00458130
	~IngameMenu();						// 0x00459970
	void DrawFinish(float x, float y, float width, float height, int time);	// 0x0045b2d0
	int Update(int state);				// 0x00459f10
	void DrawSymbol(int symbol, unsigned int color, float x, float y, float width, float height);	// 0x00459e70

	Controller *m_unk0[4];				// +0x000, Player::m_unk2B0 of the players
	int m_numItems;						// +0x010
	Array<const wchar_t *> m_items;		// +0x014
	FixedArray<int, MAX_MENU_ITEMS> m_itemStates;	// +0x020, IngameMenuState that an item leads to
	GUI *m_gui;							// +0x04C
	void *m_unk50;						// +0x050, first argument of 0x451ba0, type not known
	int m_unk54;						// +0x054, 1: the winner of a stunt event is shown, see 0x45c710
	int m_unk58;						// +0x058
	int m_state;						// +0x05C, IngameMenuState
	int m_selectedItem;					// +0x060
	int m_unk64;						// +0x064
	int m_unk68;						// +0x068, 1 while a replay stands still
	int m_savedRaceSpeed;				// +0x06C
	int m_savedMusicVolume;				// +0x070
	int m_savedSfxVolume;				// +0x074
	int m_replayButton;					// +0x078
	int m_infoShown;					// +0x07C
	int m_countdownRunning;				// +0x080
	int m_unk84[4];						// +0x084
	int m_stateChanged;					// +0x094
	unsigned int m_stateTime;			// +0x098
	unsigned int m_unk9C;				// +0x09C, colours of the palette
	unsigned int m_unkA0;				// +0x0A0
	unsigned int m_unkA4;				// +0x0A4
	Material *m_emptyMaterial;			// +0x0A8, "ingameempty"
	Material *m_infoMeterMaterial;		// +0x0AC, "infometer"
	Vector4 m_infoMeterArea;			// +0x0B0
	Vector2 m_infoMeterTextPosition;	// +0x0C0
	Vector2 m_infoTitlePosition;		// +0x0C8
	Vector2 m_unkD0;					// +0x0D0
	Vector2 m_infoTextPosition;			// +0x0D8
	Vector2 m_unkE0;					// +0x0E0
	Vector2 m_unkE8;					// +0x0E8
	Vector2 m_scoreTitlePosition;		// +0x0F0
	Vector2 m_unkF8[3];					// +0x0F8
	Vector4 m_stuntImageArea;			// +0x110
	Material *m_stuntImageMaterial;		// +0x120, "StuntImage"
	Material *m_boxMaterial;			// +0x124, "stuntbox"
	Material *m_resultBarMaterial;		// +0x128, "resultbalk"
	Material *m_resultWindowMaterial;	// +0x12C, "resultwindow"
	Material *m_unk130;					// +0x130
	int m_unk134[27];					// +0x134
	Material *m_itemsMaterial;			// +0x1A0, "ingameitems"
	int m_unk1A4[3];					// +0x1A4
	Vector2 m_itemsSize;				// +0x1B0, of the texture. From here on named after the entries of ingame_menuitems.bed
	Vector4 m_windowArea;				// +0x1C0, position and size in the texture
	Vector4 m_soundBarArea;				// +0x1D0
	Vector4 m_soundFrameArea;			// +0x1E0
	Texture *m_unk1F0;					// +0x1F0
	Texture *m_unk1F4;					// +0x1F4
	Vector2 m_buttonSize;				// +0x1F8, size of "rewind_off"
	Vector2 m_stopOff;					// +0x200
	Vector2 m_stopOn;					// +0x208
	Vector2 m_playOff;					// +0x210
	Vector2 m_playOn;					// +0x218
	Vector2 m_pauseOff;					// +0x220
	Vector2 m_pauseOn;					// +0x228
	Vector2 m_rewindOff;				// +0x230
	Vector2 m_rewindOn;					// +0x238
	Vector2 m_slowMotionOff;			// +0x240
	Vector2 m_slowMotionOn;				// +0x248
	Vector2 m_ejectOff;					// +0x250
	Vector2 m_ejectOn;					// +0x258
	Vector2 m_fastForwardOff;			// +0x260
	Vector2 m_fastForwardOn;			// +0x268
	Vector4 m_barArea;					// +0x270, "balk"
	Material m_startItemsMaterial;		// +0x280
	Vector4 m_startItems[4];			// +0x320, "start_three", "start_two", "start_one" and "go" as texture coordinates
	Vector2 m_startItemSizes[4];		// +0x360
	Vector4 m_finishItems[2];			// +0x380, "finish" and "finish_blur"
	Vector2 m_finishItemSizes[2];		// +0x3A0
	Material m_commonMaterial;			// +0x3B0
	Vector4 m_symbols[NUM_SYMBOLS];		// +0x450
	Vector2 m_symbolSizes[NUM_SYMBOLS];	// +0x530

private:
	int UpdatePause();					// 0x0045a0c0
	int UpdateReplayQuit();				// 0x0045a300
	int UpdateAfterSave();				// 0x0045a5e0
	int UpdateStuntPause();				// 0x0045a770
	int UpdateStuntFinish();			// 0x0045a940
	int UpdateStart();					// 0x0045ac50
	int UpdateInfo();					// 0x0045b060
	int UpdateCountdown();				// 0x0045b150
	int UpdateFinish();					// 0x0045b430
	int UpdateResults();				// 0x0045b670
	int UpdateTimeTrialResults();		// 0x0045c060
	int UpdateStuntResults();			// 0x0045c710
	int UpdateStuntWinner();			// 0x0045cad0
	int UpdateSave();					// 0x0045ce10
	int UpdateConfirmQuit();			// 0x0045cf00
	int UpdateConfirmRestart();			// 0x0045d280
	int UpdateReplay();					// 0x0045d590
	int UpdateSoundOptions();			// 0x0045db60
	int UpdateStuntConfirmQuit();		// 0x0045f740
	int UpdateConnectionLost();			// 0x0045fa50

	int FinishRace();					// 0x0045b650
	int QuitRace();						// 0x0045d240

	int AddItem(const wchar_t *text);	// 0x0045e240
	// name: inferred - expanded at the start of every state with items
	void ClearItems()
	{
		m_selectedItem = 0;
		m_items.Clear();
		m_itemStates.Clear();
		m_numItems = 0;
	}

	// name: inferred - expanded for each button of the replay in 0x45d590
	void SetButtonSource(Quad &quad, float texelWidth, float texelHeight, float x, float y) const
	{
		quad.m_sourceLeft = texelWidth * x;
		quad.m_sourceTop = texelHeight * y;
		quad.m_sourceRight = texelWidth * m_buttonSize.x + quad.m_sourceLeft;
		quad.m_sourceBottom = texelHeight * m_buttonSize.y + quad.m_sourceTop;
	}

	void DrawSymbolText(float x, float y, Font *font, const wchar_t *before, int symbol, const wchar_t *after);	// 0x00459c80
	float GetSymbolTextWidth(Font *font, const wchar_t *before, int symbol, const wchar_t *after);	// 0x00459da0
	void DrawSoundBar(float x, float y, float value);	// 0x0045de50
	void DrawBackground(float x, float y, float width, float height);	// 0x0045e000
	void DrawTitle(const wchar_t *text);	// 0x0045e0c0
	void DrawWindow();						// 0x0045e160
	void DrawItems(int selected, float x, float y, float spacing);	// 0x0045e280
	void DrawScoreTable();					// 0x0045e510
	void DrawDerbyInfo();					// 0x0045e890
	void DrawLongJumpInfo();				// 0x0045ea70
	void DrawDartsInfo();					// 0x0045ec60
	void DrawBowlingInfo();					// 0x0045ee20
	void DrawHighJumpInfo();				// 0x0045efe0
	void DrawClownInfo();					// 0x0045f1a0
	void DrawCurlingInfo();					// 0x0045f360
	void DrawResultBar(float y);			// 0x0045f520
	void DrawInfoMeter();					// 0x0045f5f0
};

extern int g_countdownNumber;	// 0x0068bcdc, name: inferred - number that the countdown before a race showed last
extern IngameMenu *g_ingameMenu;	// 0x006bfffc

#endif
