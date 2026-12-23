// The car shown in the menu, its model and its skin are loaded while the menu runs.
// File name: inferred ("data/menu/cars/menucar_%i.bgm" 0x6614a4 is the model).
#ifndef MENUCAR_H
#define MENUCAR_H

#include "File.h"
#include "IndexList.h"

// name: inferred - a file that is on its way into memory
enum LoadState
{
	LOAD_NONE = 0,
	LOAD_STARTED = 1,
	LOAD_DONE = 2
};

struct LoadBuffer
{
	void Clear()
	{
		m_state = LOAD_NONE;
		m_size = 0;
	}

	int m_number;			// +0x00, of the car or of the skin
	int m_state;			// +0x04
	int m_size;				// +0x08
	void *m_data;			// +0x0C
	int m_unk10;			// +0x10
};

enum
{
	MAX_MENU_MODELS = 2,
	MAX_MENU_SKINS = 3
};

// name: inferred - what MenuCar::Update waits for
enum MenuCarState
{
	MENUCAR_READY = 0,
	MENUCAR_LOADING_CAR = 1,
	MENUCAR_LOADING_SKIN = 2,
	MENUCAR_LOADED = 3
};

// name: inferred - a texture that counts its users
class RefTexture
{
public:
	virtual ~RefTexture();

	int m_numUsers;			// +0x04
};

// name: inferred - 0x460be0 gives it two textures
struct MenuMaterial
{
	RefTexture *m_texture;	// +0x00
	int m_unk4;				// +0x04
	RefTexture *m_texture2;	// +0x08
	int m_unkC[37];			// +0x0C
};

// name: inferred - a loaded model, the last two are kept
struct MenuModel
{
	int m_car;				// +0x000
	int m_unk4;				// +0x004
	int m_unk8;				// +0x008
	int m_skinMaterial;		// +0x00C, number of the material that gets the skin
	int m_unk10[4];			// +0x010
	MenuMaterial m_materials[16];	// +0x020
	int m_unkA20[300];		// +0xA20
};

// name: inferred - a loaded skin, the last three are kept
struct MenuSkin
{
	int m_car;				// +0x00
	int m_skin;				// +0x04
	int m_unk8[7];			// +0x08
	RefTexture *m_texture;	// +0x24
};

// name: inferred
class MenuCar
{
public:
	void Load(int car, int skin);			// 0x004606b0
	void SetSkin(int skin);					// 0x00460780
	void Update();							// 0x00460890

private:
	int FindCar(int car) const
	{
		int found = -1;
		for (int i = 0; i < MAX_MENU_MODELS; i++)
		{
			if (m_models[i].m_car == car)
			{
				found = i;
				break;
			}
		}
		return found;
	}
	int FindSkin(int car, int skin) const;	// 0x004605c0
	void StartLoadingCar(int car);			// 0x004605f0
	void StartLoadingSkin(int car, int skin);	// 0x00460650
	void CreateSkin();						// 0x00460af0
	void StopLoading()
	{
		m_file.Close();
		m_carBuffer.Clear();
		m_skinBuffer.m_state = LOAD_NONE;
		m_skinBuffer.m_number = 0;
		m_skinBuffer.m_size = 0;
	}

public:
	LoadBuffer m_carBuffer;		// +0x0000
	LoadBuffer m_skinBuffer;	// +0x0014
	int m_unk28[2];				// +0x0028
	MenuModel m_models[MAX_MENU_MODELS];	// +0x0030
	MenuSkin m_skins[MAX_MENU_SKINS];		// +0x1DD0
	int m_modelIndex;			// +0x1E48
	int m_skinIndex;			// +0x1E4C
	IndexList m_skinOrder;		// +0x1E50, the skin used last is at the end
	IndexList m_modelOrder;		// +0x1E60
	File m_file;				// +0x1E70
	int m_state;				// +0x1E98
	int m_loading;				// +0x1E9C, state that the open file belongs to
	int m_car;					// +0x1EA0
	int m_skin;					// +0x1EA4
	int m_unk1EA8[2];			// +0x1EA8
};

#endif
