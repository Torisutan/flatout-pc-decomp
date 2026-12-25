// The car shown in the menu, its model and its skin are loaded while the menu runs.
// File name: inferred ("data/menu/cars/menucar_%i.bgm" 0x6614a4 is the model).
#ifndef MENUCAR_H
#define MENUCAR_H

#include "File.h"
#include "GameString.h"
#include "IndexList.h"
#include "DynamicObject.h"
#include "Material.h"
#include "ModelFile.h"
#include "Model.h"

// name: inferred - a file that is on its way into memory
enum LoadState
{
	LOAD_NONE = 0,
	LOAD_STARTED = 1,
	LOAD_DONE = 2
};

struct LoadBuffer
{
	LoadBuffer() : m_number(0), m_state(LOAD_NONE), m_size(0), m_data(NULL), m_capacity(0) {}
	~LoadBuffer() { Free(); }

	// name: inferred - expanded in 0x460520 and 0x4603e0
	void Free()
	{
		free(m_data);
		m_capacity = 0;
		m_size = 0;
		m_data = NULL;
		m_number = 0;
	}
	void Clear()
	{
		m_state = LOAD_NONE;
		m_number = 0;
		m_size = 0;
	}

	void Allocate(int capacity)	// expanded in 0x465320
	{
		m_capacity = capacity;
		m_data = malloc(capacity);
	}

	int m_number;			// +0x00, of the car or of the skin
	int m_state;			// +0x04
	int m_size;				// +0x08
	void *m_data;			// +0x0C
	int m_capacity;			// +0x10
};

enum
{
	MAX_MENU_MODELS = 2,
	MAX_MENU_SKINS = 3,
	MAX_MENU_MATERIALS = 16,
	MAX_MENU_PARTS = 16
};

// name: inferred - what MenuCar::Update waits for
enum MenuCarState
{
	MENUCAR_READY = 0,
	MENUCAR_LOADING_CAR = 1,
	MENUCAR_LOADING_SKIN = 2,
	MENUCAR_LOADED = 3
};

// name: inferred - two of these stand in each material of a model file, 0x460be0 copies them whole and uses the first number of each
struct MaterialNumbers
{
	float m_unk0[3];	// +0x00
};

// name: inferred - copies a part of the file byte by byte, expanded twice in 0x460be0 (0x460d85, 0x460da1)
inline void CopyBytes(void *destination, const char *data, int size)
{
	char *bytes = (char *)destination;
	for (int i = 0; i < size; i++)
		*bytes++ = *data++;
}

// name: inferred - goes behind a string in a file, expanded eight times in 0x460be0
inline const char *SkipString(const char *text)
{
	while (*text)
		text++;
	return text + 1;
}

// name: inferred - a loaded model, the last two are kept
struct MenuModel
{
	MenuModel();	// 0x00460060
	~MenuModel();	// 0x00460170

	// name: inferred - expanded in 0x460be0, 0x460170 and 0x460520
	void Release()
	{
		m_car = 0;
		m_skinMaterial = 0;
		delete[] m_buffers;
		m_buffers = NULL;
	}
	void Clear()
	{
		Release();
		m_unk4 = 0;
	}
	int m_car;				// +0x000
	int m_unk4;				// +0x004
	int m_numMaterials;		// +0x008
	int m_skinMaterial;		// +0x00C, number of the material that gets the skin
	int m_unk10[4];			// +0x010
	Material m_materials[MAX_MENU_MATERIALS];	// +0x020
	DrawCall m_parts[MAX_MENU_PARTS];			// +0xA20
	Model m_model;			// +0xD60
	ObjectNode m_node;		// +0xDA0
	ModelBuffer *m_buffers;	// +0xEC0
};

// name: inferred - a loaded skin, the last three are kept
struct MenuSkin
{
	MenuSkin() : m_texture(NULL)
	{
		m_car = 0;
		m_skin = 0;
	}
	~MenuSkin() { Release(); }

	void Release()
	{
		if (m_texture)
		{
			m_texture->Release();
			m_texture = NULL;
		}
	}

	int m_car;				// +0x00
	int m_skin;				// +0x04
	String m_unk8;			// +0x08
	Texture *m_texture;		// +0x24
};

// name: inferred
class MenuCar
{
public:
	MenuCar();								// 0x00460260
	~MenuCar();								// 0x004603e0
	void Clear();							// 0x00460520
	// name: inferred - memory for the files, expanded in 0x465320
	void Init()
	{
		m_carBuffer.Allocate(0x80000);
		m_skinBuffer.Allocate(0x200000);
		for (int i = 0; i < MAX_MENU_MODELS; i++)
			m_models[i].m_unk4 = 1;
	}
	ObjectNode *GetNode();					// 0x00460980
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
	void CreateModel();						// 0x00460be0
	void StopLoading()
	{
		m_file.Close();
		m_carBuffer.Clear();
		m_skinBuffer.Clear();
	}

public:
	LoadBuffer m_carBuffer;		// +0x0000
	LoadBuffer m_skinBuffer;	// +0x0014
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
};

#endif
