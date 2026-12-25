// The car shown in the menu, its model and its skin are loaded while the menu runs.
// File name: inferred (see MenuCar.h).
#include "MenuCar.h"
#include <stdio.h>
#include <string.h>
#include "DeviceTexture.h"
#include "Memory.h"
#include "RenderDevice.h"
#include "Texture.h"

// FUNCTION: FLATOUT 0x00460060
// name: inferred - constructor, 0x460260 calls it for both models
MenuModel::MenuModel()
{
	m_car = 0;
	m_unk4 = 0;
	m_buffers = NULL;
	m_node.m_unkC = 0xFFFF0001;
}

// FUNCTION: FLATOUT 0x00460170
// name: inferred - destructor, 0x4603e0 calls it for both models
MenuModel::~MenuModel()
{
	Clear();
}

// FUNCTION: FLATOUT 0x00460260
// name: inferred - no models and no skins, but their order is known already
MenuCar::MenuCar()
{
	m_modelIndex = 0;
	m_skinIndex = 0;
	m_car = 0;
	m_skin = 0;
	m_state = MENUCAR_READY;
	for (int i = 0; i < MAX_MENU_SKINS; i++)
		m_skinOrder.Add(i);
	for (int j = 0; j < MAX_MENU_MODELS; j++)
		m_modelOrder.Add(j);
}

// FUNCTION: FLATOUT 0x004603e0
// name: inferred - destructor, called by 0x465290
MenuCar::~MenuCar()
{
	Clear();
}

// FUNCTION: FLATOUT 0x00460520
// name: inferred - frees the buffers, the models and the textures of the skins
void MenuCar::Clear()
{
	m_carBuffer.Free();
	m_skinBuffer.Free();
	for (int i = 0; i < MAX_MENU_MODELS; i++)
		m_models[i].Clear();
	for (int j = 0; j < MAX_MENU_SKINS; j++)
		m_skins[j].Release();
}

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
	if (model != -1)
	{
		m_modelIndex = model;
		int index = FindSkin(car, skin);
		if (index != -1)
		{
			m_skinIndex = index;
			m_state = MENUCAR_LOADED;
			m_loading = MENUCAR_READY;
		}
		else
		{
			m_loading = MENUCAR_LOADING_SKIN;
			StartLoadingSkin(car, skin);
		}
	}
	else
	{
		StartLoadingCar(car);
		m_loading = MENUCAR_LOADING_CAR;
	}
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
	if (index != -1)
	{
		m_skinIndex = index;
		m_skin = skin;
		MenuModel &model = m_models[m_modelIndex];
		MenuSkin &menuSkin = m_skins[index];
		model.m_materials[model.m_skinMaterial].m_texture = menuSkin.m_texture;
		model.m_materials[model.m_skinMaterial].m_unk8 = menuSkin.m_texture;
		m_state = MENUCAR_READY;
		m_skinOrder.Remove(m_skinOrder.Find(index));
		m_skinOrder.Add(index);
	}
	else
		StartLoadingSkin(m_car, skin);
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

// FUNCTION: FLATOUT 0x00460980
// name: inferred - the node that the scene draws, makes the model and the skin from the files that have arrived
ObjectNode *MenuCar::GetNode()
{
	if (m_state != MENUCAR_LOADED)
		return &m_models[m_modelIndex].m_node;
	m_car = m_carBuffer.m_number;
	m_skin = m_skinBuffer.m_number;
	if (m_carBuffer.m_state == LOAD_DONE)
		CreateModel();
	if (m_skinBuffer.m_state == LOAD_DONE)
		CreateSkin();
	m_modelOrder.Remove(m_modelOrder.Find(m_modelIndex));
	m_modelOrder.Add(m_modelIndex);
	m_skinOrder.Remove(m_skinOrder.Find(m_skinIndex));
	m_skinOrder.Add(m_skinIndex);
	m_state = MENUCAR_READY;
	MenuSkin &skin = m_skins[m_skinIndex];
	MenuModel &model = m_models[m_modelIndex];
	model.m_materials[model.m_skinMaterial].m_texture = skin.m_texture;
	model.m_materials[model.m_skinMaterial].m_unk8 = skin.m_texture;
	return &m_models[m_modelIndex].m_node;
}

// FUNCTION: FLATOUT 0x00460af0
// name: inferred - replaces the skin that has not been used for the longest time by the one in the buffer
void MenuCar::CreateSkin()
{
	int index = m_skinOrder.m_next->m_item;
	m_skinOrder.RemoveFirst();
	m_skinOrder.Add(index);
	m_skinIndex = index;
	MenuSkin &skin = m_skins[index];
	skin.m_car = m_car;
	skin.m_skin = m_skinBuffer.m_number;
	if (skin.m_texture)
		skin.m_texture->Release();
	skin.m_texture = g_renderDevice->LoadTextureFromMemory(NULL, m_skinBuffer.m_data, m_skinBuffer.m_size, 0);
	m_skin = m_skinBuffer.m_number;
	MenuModel &model = m_models[m_modelIndex];
	m_skinBuffer.m_state = LOAD_NONE;
	model.m_materials[model.m_skinMaterial].m_texture = skin.m_texture;
	model.m_materials[model.m_skinMaterial].m_unk8 = skin.m_texture;
}

// FUNCTION: FLATOUT 0x00460be0
// name: inferred - builds the model from the file "data/menu/cars/menucar_%i.bgm" in the buffer, replaces the one that has not been used for the longest time
void MenuCar::CreateModel()
{
	int index = m_modelOrder.m_next->m_item;
	m_carBuffer.m_state = LOAD_NONE;
	m_car = m_carBuffer.m_number;
	m_modelOrder.RemoveFirst();
	m_modelOrder.Add(index);
	m_modelIndex = index;
	MenuModel &model = m_models[index];
	model.Release();
	model.m_car = m_carBuffer.m_number;
	const char *data = (const char *)m_carBuffer.m_data;
	char directory[512];
	sprintf(directory, "data/cars/car_%i", m_carBuffer.m_number);
	TextureManager::SetDirectory(directory);
	TextureManager::SetSharedDirectory("data/cars/shared");
	Scene *scene = g_scene;
	data += sizeof(int);	// version of the file, not checked
	int numMaterials = *(const int *)data;
	data += sizeof(int);
	model.m_numMaterials = numMaterials;
	for (int i = 0; i < numMaterials; i++)
	{
		Material &material = model.m_materials[i];
		data += sizeof(int);	// unknown, 0x4c3290 reads it as well
		material.m_name = data;
		data = SkipString(data);
		int isBody = 0;
		if (material.m_name == "body")
		{
			model.m_skinMaterial = i;
			isBody = 1;
		}
		CopyBytes(&material.m_unk14, data, sizeof(int));
		data += sizeof(int);
		CopyBytes(&material.m_flags, data, sizeof(int));
		data += sizeof(int);
		data += sizeof(int);
		int type = *(const int *)data;
		data += sizeof(int);
		material.m_unk8C = type;
		data += 2 * sizeof(int);
		MaterialNumbers unk44 = *(const MaterialNumbers *)data;
		data += sizeof(MaterialNumbers);
		MaterialNumbers unk48 = *(const MaterialNumbers *)data;
		data += sizeof(MaterialNumbers);
		data += 17 * sizeof(float);	// the colors, see MaterialRecord
		String textureName = data;
		data = SkipString(data);
		data = SkipString(data);
		data = SkipString(data);
		if (!isBody)
		{
			Texture *texture = g_textureManager->Load(textureName.c_str(), 2, 0);
			material.m_texture = texture;
			((DeviceTexture *)texture)->m_unk44 = unk44.m_unk0[0];
			((DeviceTexture *)texture)->m_unk48 = unk48.m_unk0[0];
		}
		switch (type)
		{
		case 5:
			material.m_unk4 = (int)scene->m_unk0;
			material.m_unkC = scene->m_unk4;
			break;
		case 6:
			material.m_unk4 = (int)scene->m_unk0;
			material.m_unk8 = scene->m_unk4;
			break;
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			material.m_unk4 = (int)scene->m_unk4;
			type = 3;
			break;
		}
		material.m_unk8C = type;
		material.m_shader = g_renderDevice->GetShader(type);
		if (material.m_unk14)
			material.m_unk90 = g_renderDevice->GetUnk2CC(type);
		else
			material.m_unk90 = g_renderDevice->GetUnk2C8(type);
	}
	int numBuffers = *(const int *)data;
	data += sizeof(int);
	model.m_buffers = new ModelBuffer[numBuffers];
	for (int j = 0; j < numBuffers; j++)
	{
		ModelBuffer &buffer = model.m_buffers[j];
		int type = *(const int *)data;
		data += sizeof(int);
		if (type == BUFFER_VERTICES)
		{
			VertexHeader header = *(const VertexHeader *)data;
			data += sizeof(VertexHeader);
			VertexBuffer *vertices = g_renderDevice->CreateVertexBuffer(header.m_format, header.m_vertexSize, header.m_count, D3DUSAGE_WRITEONLY, D3DPOOL_MANAGED);
			if (!vertices)
				FatalError("Cannot create vertex buffers");
			void *memory = vertices->Lock(0, 0, 0);
			if (!memory)
				FatalError("Cannot lock vertex buffers");
			int size = header.m_vertexSize * header.m_count;
			memcpy(memory, data, size);
			data += size;
			vertices->Unlock();
			buffer.m_type = BUFFER_VERTICES;
			buffer.m_count = header.m_count;
			buffer.m_elementSize = header.m_vertexSize;
			buffer.m_format = header.m_format;
			buffer.m_vertices = vertices;
		}
		else if (type == BUFFER_INDICES)
		{
			IndexHeader header = *(const IndexHeader *)data;
			data += sizeof(IndexHeader);
			IndexBuffer *indices = g_renderDevice->CreateIndexBuffer(header.m_count, D3DUSAGE_WRITEONLY, D3DPOOL_MANAGED);
			if (!indices)
				FatalError("Cannot create index buffers");
			void *memory = indices->Lock(0, 0, 0);
			if (memory)
			{
				memcpy(memory, data, header.m_count * sizeof(short));
				indices->Unlock();
			}
			data += header.m_count * sizeof(short);
			buffer.m_type = BUFFER_INDICES;
			buffer.m_count = header.m_count;
			buffer.m_elementSize = sizeof(short);
			buffer.m_format = 0;
			buffer.m_indices = indices;
		}
		else if (type == BUFFER_MEMORY)
		{
			MemoryHeader header = *(const MemoryHeader *)data;
			data += sizeof(MemoryHeader);
			int size = header.m_elementSize * header.m_count;
			char *memory = (char *)malloc(size);
			memcpy(memory, data, size);
			data += size;
			buffer.m_type = BUFFER_MEMORY;
			buffer.m_count = header.m_count;
			buffer.m_elementSize = header.m_elementSize;
			buffer.m_format = 0;
			buffer.m_memory = memory;
		}
		else
			FatalError("Invalid stream in file");
	}
	int numParts = *(const int *)data;
	data += sizeof(int);
	for (int k = 0; k < numParts; k++)
	{
		DrawCall &part = model.m_parts[k];
		PartHeader header = *(const PartHeader *)data;
		part.m_material = &model.m_materials[header.m_material];
		part.m_numVertices = (short)header.m_unk8;
		part.m_format = header.m_unkC;
		part.m_numPrimitives = (short)header.m_unk10;
		part.m_primitiveType = header.m_primitiveType;
		part.m_numIndices = (short)header.m_unk18;
		data += PART_RECORD_SIZE;
		part.m_memory = NULL;
		part.m_indices = NULL;
		int numUsed = *(const int *)data;
		data += sizeof(int);
		for (int n = 0; n < numUsed; n++)
		{
			PartBuffer used = *(const PartBuffer *)data;
			data += sizeof(PartBuffer);
			ModelBuffer &buffer = model.m_buffers[used.m_buffer];
			switch (buffer.m_type)
			{
			case BUFFER_VERTICES:
				part.m_unk20 = (short)(used.m_offset / buffer.m_elementSize);
				part.m_vertexSize = buffer.m_elementSize;
				part.m_vertexBuffer = buffer.m_vertices;
				break;
			case BUFFER_INDICES:
				part.m_firstIndex = (short)(used.m_offset / 2);
				part.m_indexBuffer = buffer.m_indices;
				break;
			case BUFFER_MEMORY:
				part.m_memory = buffer.m_memory + used.m_offset;
				break;
			}
		}
		part.m_firstVertex = 0;
		if (part.m_material->m_unk14)
		{
			part.m_unk8 = 0x80000C00;
			part.m_unk8 |= part.m_material->m_unk90;
		}
		else
		{
			part.m_unk8 = 0xC00;
			part.m_unk8 |= part.m_material->m_unk90;
		}
	}
	data += 3 * sizeof(int);
	// 0x4c3290 reads the same part once for each model of a file, with its name local to the loop. The file of a car has
	// one model, and here too the exe frees the name before it reads what follows the parts.
	{
		String modelName = data;
		data = SkipString(data);
		Vector3 box[2];		// center and half of the size
		memcpy(box, data, sizeof(box));
		data += sizeof(box);
		data += sizeof(int);
		int numUsed = *(const int *)data;
		data += sizeof(int);
		model.m_model.m_bounds.m_min.SetDifference(box[0], box[1]);
		model.m_model.m_bounds.m_max.SetSum(box[0], box[1]);
		model.m_model.m_bounds.m_center = box[0];
		model.m_model.m_bounds.m_radius = box[1].Length();
		model.m_model.m_parts.Clear();
		for (int m = 0; m < numUsed; m++)
		{
			model.m_model.m_parts.Add(&model.m_parts[*(const int *)data]);
			data += sizeof(int);
		}
	}
	data += 2 * sizeof(int);
	model.m_node.m_name = data;
	data = SkipString(data);
	data = SkipString(data);
	data += 2 * sizeof(int);
	Matrix matrix = *(const Matrix *)data;
	model.m_node.m_matrix = matrix;
	model.m_node.m_worldMatrix = matrix;
	model.m_node.m_lods.Clear();
	model.m_node.m_lods.Add(&model.m_model, 0.0f);
	model.m_node.SetBounds(model.m_model.m_bounds);
}
