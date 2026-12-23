// The car shown in the menu, its model and its skin are loaded while the menu runs.
// File name: inferred (see MenuCar.h).
#include "MenuCar.h"
#include <stdio.h>

// FUNCTION: FLATOUT 0x004605c0
// name: inferred - number of a skin that is still in memory, or -1
int MenuCar::FindSkin(int car, int skin) const
{
	int found = -1;
	for (int i = 0; i < MAX_MENU_SKINS; i++)
	{
		if (m_skins[i].m_car == car && m_skins[i].m_skin == skin)
		{
			found = i;
			break;
		}
	}
	return found;
}

// FUNCTION: FLATOUT 0x004605f0
// name: inferred - "data/menu/cars/menucar_%i.bgm" 0x6614a4
void MenuCar::StartLoadingCar(int car)
{
	char fileName[512];
	sprintf(fileName, "data/menu/cars/menucar_%i.bgm", car);
	m_file.Open(fileName, 9);
	m_carBuffer.m_size = m_file.GetSize();
	m_carBuffer.m_state = LOAD_STARTED;
	m_carBuffer.m_number = car;
	m_file.ReadAll(m_carBuffer.m_data);
}

// FUNCTION: FLATOUT 0x00460650
// name: inferred - "data/cars/car_%i/skin%i.dds" 0x661488
void MenuCar::StartLoadingSkin(int car, int skin)
{
	char fileName[512];
	sprintf(fileName, "data/cars/car_%i/skin%i.dds", car, skin);
	m_file.Open(fileName, 9);
	m_skinBuffer.m_size = m_file.GetSize();
	m_skinBuffer.m_state = LOAD_STARTED;
	m_skinBuffer.m_number = skin;
	m_file.ReadAll(m_skinBuffer.m_data);
}

// FUNCTION: FLATOUT 0x004606b0
// name: inferred - the script function LoadCar 0x4671d0 leads here, takes the car and its skin from memory or starts to load them
void MenuCar::Load(int car, int skin)
{
	StopLoading();
	m_state = MENUCAR_LOADING_CAR;
	m_carBuffer.m_number = car;
	m_skinBuffer.m_number = skin;
	int model = FindCar(car);
	if (model == -1)
	{
		StartLoadingCar(car);
		m_loading = MENUCAR_LOADING_CAR;
		return;
	}
	m_modelIndex = model;
	int index = FindSkin(car, skin);
	if (index == -1)
	{
		m_loading = MENUCAR_LOADING_SKIN;
		StartLoadingSkin(car, skin);
		return;
	}
	m_skinIndex = index;
	m_state = MENUCAR_LOADED;
	m_loading = MENUCAR_READY;
}

// FUNCTION: FLATOUT 0x00460780
// name: inferred - the script function SetCarSkin 0x467580 calls it, same as Load for the car that is shown already
void MenuCar::SetSkin(int skin)
{
	StopLoading();
	m_state = MENUCAR_LOADING_SKIN;
	m_carBuffer.m_number = m_car;
	m_skinBuffer.m_number = skin;
	int index = FindSkin(m_car, skin);
	if (index == -1)
	{
		StartLoadingSkin(m_car, skin);
		return;
	}
	m_skinIndex = index;
	m_skin = skin;
	MenuModel &model = m_models[m_modelIndex];
	model.m_materials[model.m_skinMaterial].m_texture = m_skins[index].m_texture;
	model.m_materials[model.m_skinMaterial].m_texture2 = m_skins[index].m_texture;
	m_state = MENUCAR_READY;
	m_skinOrder.Remove(m_skinOrder.Find(index));
	m_skinOrder.Add(index);
}

// FUNCTION: FLATOUT 0x00460890
// name: inferred - starts the skin after the model, called in every frame of the menu
void MenuCar::Update()
{
	if (m_state == MENUCAR_LOADING_CAR)
	{
		if (!m_file.IsReadAllDone())
			return;
		m_file.Close();
		if (m_loading == MENUCAR_LOADING_CAR)
		{
			int skin = m_skinBuffer.m_number;
			int car = m_carBuffer.m_number;
			m_carBuffer.m_state = LOAD_DONE;
			int index = FindSkin(car, skin);
			if (index != -1)
			{
				m_skinIndex = index;
				m_state = MENUCAR_LOADED;
				m_loading = MENUCAR_READY;
				return;
			}
			m_loading = MENUCAR_LOADING_SKIN;
			StartLoadingSkin(car, skin);
			return;
		}
		m_skinBuffer.m_state = LOAD_DONE;
		m_state = MENUCAR_LOADED;
		m_loading = MENUCAR_READY;
	}
	else if (m_state == MENUCAR_LOADING_SKIN)
	{
		if (!m_file.IsReadAllDone())
			return;
		m_file.Close();
		m_skinBuffer.m_state = LOAD_DONE;
		m_state = MENUCAR_READY;
		m_loading = MENUCAR_READY;
		CreateSkin();
	}
}
