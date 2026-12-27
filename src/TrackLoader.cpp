// Loader of the track, "geometry/track_geom.w32".
// File name: inferred. The function is not optimized, nor are the array destructors that only it uses (0x4cd650, 0x4cd6d0, 0x4cd740).
#include "TrackObject.h"
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include "Application.h"
#include "DeviceBuffers.h"
#include "File.h"
#include "LoadingScreen.h"
#include "Protection.h"
#include "Ragdoll.h"
#include "RenderDevice.h"
#include "Scoring.h"
#include "TrackNodes.h"
#include "Tree.h"
#include "VectorTools.h"

// functions the compiler made for the arrays of the loader, not optimized like the loader itself
// INSTANCE: FLATOUT 0x004cd650 ??_ETrackPart@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004cd6c0 ??0TreePicture@@QAE@XZ
// INSTANCE: FLATOUT 0x004cd6d0 ??_ETree@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004cd7b0 ?at@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAEAADI@Z
// INSTANCE: FLATOUT 0x004cd740 ??_ETrackModel@@UAEPAXI@Z
// inline functions that only the loader calls, everywhere else they are expanded
// INSTANCE: FLATOUT 0x00403690 _sqrtf
// INSTANCE: FLATOUT 0x00409bb0 ??0LuaStackGuard@@QAE@ABVLuaState@@@Z
// INSTANCE: FLATOUT 0x00411540 ??2@YAPAXIPAX@Z

// evidence: only this function has every value in its own place of the frame. string::at 0x4cd7b0, which the compiler makes at the end of the file, is optimized again
#pragma optimize("", off)
// FUNCTION: FLATOUT 0x004ca150
// name: inferred - reads "geometry/track_geom.w32": materials, buffers, parts, trees, models, and makes the objects a car can push away. The file is laid
// out like the models in ModelFile.cpp up to the parts.
void TrackObjects::Load(ActiveNodes *nodes, const char *stage, const char *objects, int weather, int a, int b, int detail, LoadingScreen *screen, float progress)
{
	String fileName;
	String textureDirectory;
	String sharedDirectory;
	String skyName;		// this one and the next are not used afterwards
	String sunName;
	fileName = m_unk1C;
	fileName += "geometry/track_geom.w32";
	textureDirectory = m_unk38 + "textures/";
	sharedDirectory = m_unk0 + "textures/";
	skyName = m_unk38 + "lighting/";
	skyName += stage;
	skyName += "_sky_vtx.rad";
	sunName = m_unk38 + "lighting/";
	sunName += stage;
	sunName += "_sun";
	sunName += (char)('1' + weather);
	sunName += "_vtx.rad";

	Scene *scene = g_scene;
	ClearSmashValues();
	LuaState lua("unnamed");
	lua.RunFile(objects, 0);
	TextureManager *textures = GetTextureManager();
	TextureManager::SetDirectory(textureDirectory.c_str());
	TextureManager::SetSharedDirectory(sharedDirectory.c_str());
	LuaState settings("unnamed");
	settings.RunFile("data/settings/lods.ini", 0);
	if (screen)
		screen->AddProgress(progress * 0.2f);
	float distances[MAX_LODS + 1];
	distances[0] = settings["FadeInDynamicRanges"][1].ToFloat();
	distances[1] = settings["FadeInDynamicRanges"][2].ToFloat();
	distances[2] = settings["FadeInDynamicRanges"][3].ToFloat();
	distances[3] = settings["FadeInDynamicRanges"][4].ToFloat();

	File file;
	file.Open(fileName.c_str(), STREAM_READ | FILE_UNK8);
	int version;
	file.Read(&version, sizeof(version));

	// 0x4ca4e3: squares of the light colors that nothing reads afterwards
	Vector4 blackColor = scene->m_ambientBlack;
	Vector4 ambientColor = scene->m_ambientColor;
	Vector4 sunColor = scene->m_sunColor;
	float sunIntensity = scene->m_sunIntensity;
	blackColor.x *= blackColor.x;
	blackColor.y *= blackColor.y;
	blackColor.z *= blackColor.z;
	blackColor.w *= blackColor.w;
	ambientColor.x *= ambientColor.x;
	ambientColor.y *= ambientColor.y;
	ambientColor.z *= ambientColor.z;
	ambientColor.w *= ambientColor.w;
	ambientColor.x -= blackColor.x;
	ambientColor.y -= blackColor.y;
	ambientColor.z -= blackColor.z;
	ambientColor.w -= blackColor.w;
	sunColor.x *= sunColor.x;
	sunColor.y *= sunColor.y;
	sunColor.z *= sunColor.z;
	sunColor.w *= sunColor.w;

	// a bright one for each color of the vertices, in the light of this weather
	char colorName[MAX_PATH];
	Color *vertexColors = NULL;
	unsigned int numColors = 0;
	sprintf(colorName, "%slighting/vertexcolors_w%i.w32", m_unk38.c_str(), weather + 1);
	if (FileExists(colorName, 0))
	{
		File colorFile(colorName, STREAM_READ | FILE_UNK8);
		numColors = (unsigned int)colorFile.GetSize() / sizeof(Color);
		vertexColors = new Color[numColors];
		colorFile.Read(vertexColors, colorFile.GetSize());
		colorFile.Close();
	}

	int i;
	int header[16];		// the records of the file
	MaterialRecord record;
	int numMaterials;
	file.Read(&numMaterials, sizeof(numMaterials));
	m_materials.Reserve(numMaterials);
	for (i = 0; i < numMaterials; i++)
	{
		int unk;
		int unk7C;
		int type;
		int unk80;
		int unk84;
		file.Read(&unk, sizeof(unk));
		record.m_name = ReadLevelString(&file);
		file.Read(&record.m_unk74, sizeof(record.m_unk74));
		file.Read(&record.m_flags, sizeof(record.m_flags));
		file.Read(&unk7C, sizeof(unk7C));
		file.Read(&type, sizeof(type));
		file.Read(&unk80, sizeof(unk80));
		file.Read(&unk84, sizeof(unk84));
		record.m_type = type;
		record.m_unk7C[0] = unk7C;
		record.m_unk7C[1] = unk80;
		record.m_unk7C[2] = unk84;
		ProtectedInt4CD800 skipped(ProtectedInt4CD800(0, 2, 0x44219fe4));
		file.Seek(skipped.Decode(), 0);
		file.Read(record.m_unk90, sizeof(record.m_unk90));
		file.Read(record.m_unkA0, sizeof(record.m_unkA0));
		file.Read(record.m_unkB0, sizeof(record.m_unkB0));
		file.Read(record.m_unkC0, sizeof(record.m_unkC0));
		file.Read(&record.m_unkD0, sizeof(record.m_unkD0));
		record.m_textureName = ReadLevelString(&file);
		record.m_unk38 = ReadLevelString(&file);
		record.m_unk54 = ReadLevelString(&file);

		Material *material = NULL;
		if (m_makeMaterial)
			material = m_makeMaterial(&record, m_makeMaterialObject);
		int shader = record.m_type;
		if (!material)
		{
			material = new Material;
			material->m_name = record.m_name;
			material->m_flags = record.m_flags;
			material->m_unk14 = record.m_unk74;
			material->m_unk8C = record.m_type;
			material->m_unk88 = record.m_unk7C[2];
			material->m_unk50.Set(record.m_unk90[0], record.m_unk90[1], record.m_unk90[2], record.m_unk90[3]);
			material->m_unk20.Set(record.m_unkA0[0], record.m_unkA0[1], record.m_unkA0[2], record.m_unkA0[3]);
			material->m_unk40.Set(record.m_unkB0[0], record.m_unkB0[1], record.m_unkB0[2], record.m_unkB0[3]);
			material->m_unk30.Set(record.m_unkC0[0], record.m_unkC0[1], record.m_unkC0[2], record.m_unkC0[3]);
			material->m_unk60 = record.m_unkD0;
			if (material->m_unk14)
			{
				if (material->m_flags & 0x4000)
				{
					material->m_unk14 = 0;
					material->m_unk18 = 0x80;
					material->m_flags &= ~2;
				}
				material->m_flags |= 0x40;
			}
			if (record.m_unk7C[1])
			{
				String lightMapName;
				lightMapName = m_unk38 + "lighting/";
				lightMapName += "lightmap1_w";
				lightMapName += (char)('1' + weather);
				lightMapName += ".tga";
				material->m_texture = textures->Load(lightMapName.c_str(), a, 0);
				if (record.m_unk38.size() > 0)
					material->m_unk4 = (int)textures->Load(record.m_unk38.c_str(), a, 0);
				material->m_shader = g_renderDevice->GetShader(shader);
				material->m_unk90 = g_renderDevice->GetUnk2C8(shader);
				material->m_unk40.Set(0.0f, 0.0f, 0.0f, 0.0f);
				material->m_unk20.Set(1.0f, 1.0f, 1.0f, 1.0f);
				material->m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
			}
			else
			{
				if (record.m_textureName.size() > 0)
					material->m_texture = textures->Load(record.m_textureName.c_str(), a, 0);
				if (record.m_unk38.size() > 0)
					material->m_unk4 = (int)textures->Load(record.m_unk38.c_str(), a, 0);
				material->m_shader = g_renderDevice->GetShader(shader);
				if (((GameApplication *)g_application)->m_unk38 && (shader == 3 || shader == 4))
				{
					material->m_unk4 = (int)scene->m_unk4;
					material->m_flags |= 0x30;
				}
				material->m_unk8C = shader;
				material->m_unk90 = material->m_unk14 ? g_renderDevice->GetUnk2CC(shader) : g_renderDevice->GetUnk2C8(shader);
				material->m_unk20.Set(0.0f, 0.0f, 0.0f, 0.0f);
				material->m_unk40.Set(0.0f, 0.0f, 0.0f, 0.0f);
				material->m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
				if (record.m_textureName.size() > 0)
				{
					if (stricmp(record.m_textureName.c_str(), "alpha_traffic_line.tga") == 0)
					{
						material->m_unk90 = 5;
						material->m_flags |= 2;
					}
					else if (stricmp(record.m_textureName.c_str(), "alpha_forestwall.tga") == 0)
						material->m_unk90 = 19;
				}
			}
		}
		material->m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
		m_materials.Add(material);
	}
	if (screen)
		screen->AddProgress(progress * 0.1f);

	file.Read(header, sizeof(int));
	int numBuffers = header[0];
	m_buffers = new ModelBuffer[numBuffers];
	for (i = 0; i < numBuffers; i++)
	{
		ModelBuffer &buffer = m_buffers[i];
		int type;
		file.Read(&type, sizeof(type));
		if (type == BUFFER_VERTICES)
		{
			ProtectedInt4CD840 pool(ProtectedInt4CD840(0, 2, 0x2d6f6774));
			D3DPOOL vertexPool = (D3DPOOL)pool.Decode();
			file.Read(header, 4 * sizeof(int));
			int count = header[1];
			int size = header[2];
			DWORD format = header[3];
			VertexBuffer *vertices = g_renderDevice->CreateVertexBuffer(format, size, count, D3DUSAGE_WRITEONLY, vertexPool);
			if (!vertices)
				FatalError("Cannot create vertex buffers");
			void *memory = vertices->Lock(0, 0, 0);
			if (!memory)
				FatalError("Cannot lock vertex buffers");
			if (format & D3DFVF_DIFFUSE)
			{
				Color *data = new Color[count * size / 4];
				file.Read(data, count * size);
				// a color without alpha is a number in the file of the weather
				Color *color = data + 3;
				for (int j = 0; j < count; j++)
				{
					unsigned int value = color->m_value;
					if (((value >> 24) & 0xFF) != 0xFF)
						*color = vertexColors[value & 0xFFFFFF];
					color += size / 4;
				}
				memcpy(memory, data, count * size);
				delete[] data;
			}
			else
				file.Read(memory, count * size);
			vertices->Unlock();
			buffer.m_type = BUFFER_VERTICES;
			buffer.m_count = count;
			buffer.m_elementSize = size;
			buffer.m_format = format;
			buffer.m_vertices = vertices;
		}
		else if (type == BUFFER_INDICES)
		{
			file.Read(header, 2 * sizeof(int));
			int count = header[1];
			IndexBuffer *indices = g_renderDevice->CreateIndexBuffer(count, D3DUSAGE_WRITEONLY, D3DPOOL_MANAGED);
			if (!indices)
				FatalError("Cannot create index buffers");
			void *memory = indices->Lock(0, 0, 0);
			if (memory)
			{
				file.Read(memory, count * sizeof(short));
				indices->Unlock();
			}
			buffer.m_type = BUFFER_INDICES;
			buffer.m_count = count;
			buffer.m_elementSize = sizeof(short);
			buffer.m_format = 0;
			buffer.m_indices = indices;
		}
		else if (type == BUFFER_MEMORY)
		{
			file.Read(header, 3 * sizeof(int));
			int count = header[1];
			int size = header[2];
			char *memory = new char[count * size];
			file.Read(memory, count * size);
			buffer.m_type = BUFFER_MEMORY;
			buffer.m_count = count;
			buffer.m_elementSize = size;
			buffer.m_format = 0;
			buffer.m_memory = memory;
		}
		else
			FatalError("Invalid stream in file<%s>", stage);
	}
	if (screen)
		screen->AddProgress(progress * 0.2f);

	int numParts;
	file.Read(&numParts, sizeof(numParts));
	m_parts = new DrawCall[numParts];
	m_numParts = numParts;
	Vector3 *bounds = (Vector3 *)_alloca(numParts * 2 * sizeof(Vector3));	// center and half of the size for each part
	for (i = 0; i < numParts; i++)
	{
		file.Read(header, 7 * sizeof(int));
		int unk = header[0];	// the exe copies it as well and does not use it
		int material = header[1];
		int numVertices = header[2];
		int format = header[3];
		int numPrimitives = header[4];
		int primitiveType = header[5];
		int numIndices = header[6];
		DrawCall &part = m_parts[i];
		part.m_material = m_materials[material];
		part.m_numVertices = (unsigned short)numVertices;
		part.m_format = format;
		part.m_memory = NULL;
		part.m_indices = NULL;
		part.m_numPrimitives = (unsigned short)numPrimitives;
		part.m_primitiveType = (D3DPRIMITIVETYPE)primitiveType;
		part.m_numIndices = (unsigned short)numIndices;
		file.Read(&bounds[i * 2], sizeof(Vector3));
		file.Read(&bounds[i * 2 + 1], sizeof(Vector3));
		file.Read(header, sizeof(int));
		int numUsed = header[0];
		for (int j = 0; j < numUsed; j++)
		{
			file.Read(header, 2 * sizeof(int));
			int index = header[0];
			int offset = header[1];
			ModelBuffer &buffer = m_buffers[index];
			switch (buffer.m_type)
			{
			case BUFFER_VERTICES:
				part.m_unk20 = (unsigned short)(offset / buffer.m_elementSize);
				part.m_vertexSize = buffer.m_elementSize;
				part.m_vertexBuffer = buffer.m_vertices;
				break;
			case BUFFER_INDICES:
				part.m_firstIndex = (unsigned short)(offset / 2);
				part.m_indexBuffer = buffer.m_indices;
				break;
			case BUFFER_MEMORY:
				part.m_memory = buffer.m_memory + offset;
				break;
			}
		}
		part.m_firstVertex = 0;
		if (part.m_material->m_unk14)
		{
			part.m_unk8 = 0xC00;
			part.m_unk11 = 1;
			part.m_layer = part.m_material->m_unk90;
		}
		else
		{
			part.m_unk8 = 0xC00;
			part.m_layer = part.m_material->m_unk90;
		}
	}

	file.Read(&m_numTrackParts, sizeof(m_numTrackParts));
	m_trackParts = new TrackPart[m_numTrackParts];
	for (i = 0; i < m_numTrackParts; i++)
	{
		file.Read(header, 4 * sizeof(int));
		TrackPart &part = m_trackParts[i];
		part.m_call = &m_parts[header[0]];
		part.m_center = bounds[header[0] * 2];
		part.m_halfSize = bounds[header[0] * 2 + 1];
		nodes->SetSector(header[2], &part);
	}
	if (screen)
		screen->AddProgress(progress * 0.1f);

	int numLeafColors;
	file.Read(&numLeafColors, sizeof(numLeafColors));
	m_leafColors = new Color[numLeafColors];
	file.Read(m_leafColors, numLeafColors * sizeof(Color));
	for (i = 0; i < numLeafColors; i++)
	{
		unsigned int index = m_leafColors[i].m_value & 0xFFFFFF;
		m_leafColors[i] = vertexColors[index];
	}

	int numPictures;
	file.Read(&numPictures, sizeof(numPictures));
	if (numPictures > 0)
	{
		m_treePictures = new TreePicture[numPictures];
		file.Read(m_treePictures, numPictures * sizeof(TreePicture));
		for (i = 0; i < numPictures; i++)
		{
			TreePicture &picture = m_treePictures[i];
			unsigned int index = picture.m_color & 0xFFFFFF;
			picture.m_color = vertexColors[index].m_value & 0xFFFFFF;
		}
	}

	file.Read(&m_numTrees, sizeof(m_numTrees));
	m_trees = new Tree[m_numTrees];
	for (i = 0; i < m_numTrees; i++)
	{
		Tree &tree = m_trees[i];
		file.Read(header, 4 * sizeof(int));
		tree.m_kind = header[0];
		int sector = header[3];
		file.Read(&tree.m_matrix, sizeof(tree.m_matrix));
		file.Read(&tree.m_scale, sizeof(tree.m_scale));
		tree.m_matrix.m[0][0] *= tree.m_scale.x;
		tree.m_matrix.m[0][1] *= tree.m_scale.x;
		tree.m_matrix.m[0][2] *= tree.m_scale.x;
		tree.m_matrix.m[1][0] *= tree.m_scale.y;
		tree.m_matrix.m[1][1] *= tree.m_scale.y;
		tree.m_matrix.m[1][2] *= tree.m_scale.y;
		tree.m_matrix.m[2][0] *= tree.m_scale.z;
		tree.m_matrix.m[2][1] *= tree.m_scale.z;
		tree.m_matrix.m[2][2] *= tree.m_scale.z;
		file.Read(header, 6 * sizeof(int));
		if (header[0] != -1)
		{
			tree.m_trunk = &m_parts[header[0]];
			m_trunkMaterials[tree.m_kind] = tree.m_trunk->m_material;
		}
		if (header[1] != -1)
		{
			tree.m_branches = &m_parts[header[1]];
			m_branchMaterials[tree.m_kind] = tree.m_branches->m_material;
		}
		if (header[2] != -1)
		{
			tree.m_leaves = &m_parts[header[2]];
			m_leafMaterials[tree.m_kind] = tree.m_leaves->m_material;
		}
		tree.m_leafColors = &m_leafColors[header[3]];
		if (header[4] != -1)
			tree.m_far = &m_treePictures[header[4]];
		if (header[5] != -1)
			m_farTreeMaterials[tree.m_kind] = m_materials[header[5]];
		nodes->SetSector(sector, &tree);
	}
	delete[] vertexColors;
	if (screen)
		screen->AddProgress(progress * 0.1f);

	if ((unsigned int)version >= 0x10004)
		file.Read(&m_unk60, sizeof(m_unk60));

	int numModels;
	file.Read(&numModels, sizeof(numModels));
	m_models = new Model[numModels];
	for (i = 0; i < numModels; i++)
	{
		Vector3 box[2];		// center and half of the size
		Model &model = m_models[i];
		int unk[2];
		file.Read(&unk[0], sizeof(unk[0]));
		file.Read(&unk[1], sizeof(unk[1]));
		String name = ReadLevelString(&file);
		ProtectedInt4CD8D0 boxSize(ProtectedInt4CD8D0(0, 2, 0x99651b78));
		file.Read(box, boxSize.Decode());
		file.Seek(4, 0);
		model.m_bounds.m_min.SetDifference(box[0], box[1]);
		model.m_bounds.m_max.SetSum(box[0], box[1]);
		model.m_bounds.m_center = box[0];
		model.m_bounds.m_radius = GetLength(box[1]);
		int numUsed;
		file.Read(&numUsed, sizeof(numUsed));
		for (int j = 0; j < numUsed; j++)
		{
			int index;
			file.Read(&index, sizeof(index));
			model.m_parts.Add(&m_parts[index]);
		}
	}

	unsigned int numDummies;
	file.Read(&numDummies, sizeof(numDummies));
	Dummy *dummies = NULL;
	if (numDummies)
	{
		ProtectedInt4CD800 matrixSize(ProtectedInt4CD800(0, 2, 0xe33db1fc));
		int size = matrixSize.Decode();
		dummies = new Dummy[numDummies];
		for (i = 0; (unsigned int)i < numDummies; i++)
		{
			Dummy &dummy = dummies[i];
			dummy.m_matrix.SetIdentity();
			dummy.m_worldMatrix.SetIdentity();
			int unk[2];
			file.Read(&unk[0], sizeof(unk[0]));
			dummy.m_name = ReadLevelString(&file);
			String parent = ReadLevelString(&file);
			file.Read(&unk[1], sizeof(unk[1]));
			Matrix matrix;
			file.Read(&matrix, size);
			dummy.m_matrix = matrix;
			dummy.m_worldMatrix = matrix;
		}
	}

	int numGroups;
	int numObjects;
	file.Read(&numGroups, sizeof(numGroups));
	file.Read(&numObjects, sizeof(numObjects));
	m_groups = new BodyGroup[numGroups];
	m_numGroups = numGroups;
	m_objects.Reserve(numObjects);
	m_trackModels = new TrackModel[numObjects];
	// newer files leave objects out in some races: the folder of the track ends with a letter for the kind
	int kinds = 0xE000;
	if ((unsigned int)version >= 0x10005)
	{
		char kind = m_unk38.at(m_unk38.size() - 2);
		kinds = 0;
		if (kind == 'b' || kind == 'B')
			kinds = 0x4000;
		else if (kind == 'c' || kind == 'C')
			kinds = 0x8000;
		else
			kinds = 0x2000;
	}
	for (i = 0; i < numObjects; i++)
	{
		TrackModel &node = m_trackModels[i];
		int unk;
		file.Read(&unk, sizeof(unk));
		String dummyName = ReadLevelString(&file);
		String name = ReadLevelString(&file);
		int flags;
		int group;
		Matrix matrix;
		int numLods;
		file.Read(&flags, sizeof(flags));
		file.Read(&group, sizeof(group));
		file.Read(&matrix, sizeof(matrix));
		file.Read(&numLods, sizeof(numLods));
		for (int lod = 0; lod < numLods; lod++)
		{
			int index;
			file.Read(&index, sizeof(index));
			if (name.size())
			{
				node.GetLods().Add(&m_models[index], distances[lod]);
				for (unsigned int j = 0; j < m_models[index].m_parts.GetCount(); j++)
				{
					DrawCall *part = m_models[index].m_parts[j];
					if (!part->m_material->m_unk14)
						part->m_layer = 1;
				}
			}
		}
		const Model *model = node.m_lods.m_lods[0].m_model;
		if (model)
		{
			node.m_center = model->m_bounds.m_center;
			node.m_radius = model->m_bounds.m_radius;
		}
		if (((unsigned int)version < 0x10005 || (flags & kinds)) && name.size())
		{
			LuaStackGuard guard(lua);
			node.m_unkC = 1;
			Create(name.c_str(), &lua, &node, dummyName.c_str(), matrix, group, dummies, numDummies);
		}
	}
	if (screen)
		screen->AddProgress(progress * 0.1f);
	CreateWires(dummies, numDummies);
	if (screen)
		screen->AddProgress(progress * 0.2f);
	delete[] dummies;
	file.Close();

	int numSmashObjects = 0;	// not used afterwards
	LuaValue nitro = lua["BonusTypeMayhem"];
	LuaValue money = lua["BonusTypePrice"];
	for (ProtectedInt4CD8D0 kind(ProtectedInt4CD8D0(0, 2, 0x0a5a8a63)); kind != ProtectedInt4CD8D0(0, 2, 0x99d5ef4e); kind.Increment())
	{
		int number = kind.Decode();
		if (!nitro.IsNil())
		{
			LuaStackGuard guard(lua);
			LuaValue value = nitro[number];
			if (value.IsNumeric())
				g_smashNitro[number] = value.ToFloat();
			value = money[number];
			if (value.IsNumeric())
				g_smashMoney[number] = value.ToFloat();
		}
		numSmashObjects += g_unk6BD9E0[number];
	}
}
#pragma optimize("", on)
