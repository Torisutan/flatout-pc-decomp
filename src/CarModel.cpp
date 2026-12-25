// File name: inferred, see CarModel.h.
#include <stdio.h>
#include <string.h>
#include "Car.h"
#include "CarLid.h"
#include "CarModel.h"
#include "HingedObject.h"
#include "LoadingScreen.h"
#include "LuaTable.h"
#include "Texture.h"

// FUNCTION: FLATOUT 0x004237c0
// name: inferred - reads characters up to a zero or the end of the file
String ReadString(File *file)
{
	static String text;	// 0x006c607c
	text = "";
	char character = file->ReadChar();
	while (character)
	{
		if (file->IsAtEnd())
			break;
		text += character;
		character = file->ReadChar();
	}
	return text;
}

// FUNCTION: FLATOUT 0x00424490
// name: inferred - loads "body.bgm" and sorts its nodes by their names, then "crash.dat", the tires and the wipers
void Car::LoadModel(const char *directory, LoadingScreen *screen)
{
	TextureManager *textures = GetTextureManager();
	textures->SetDirectory("data/cars/shared/");
	textures->SetSharedDirectory(directory);

	ModelFile file;
	file.m_makeMaterial = MakeCarMaterial;
	file.m_object = this;
	char panelsName[512];
	char bodyName[512];
	char crashName[512];
	sprintf(panelsName, "%spanels.ini", m_unk98.c_str());
	sprintf(bodyName, "%sbody.bgm", m_unk98.c_str());
	sprintf(crashName, "%scrash.dat", m_unk98.c_str());
	if (g_bfsManager)
		g_bfsManager->ReadAhead(panelsName, 1);
	{
		LuaState lua("unnamed");
		lua.RunFile((m_unk98 + "body.ini").c_str(), 0);
		Vector3 min;
		Vector3 max;
		min = lua.GetVector3("CollisionFullMin");
		max = lua.GetVector3("CollisionFullMax");
		min -= m_centerOfMass;
		max -= m_centerOfMass;
		m_startBox.m_halfSize.x = max.x - min.x;
		m_startBox.m_halfSize.y = max.y - min.y;
		m_startBox.m_halfSize.z = max.z - min.z;
		m_startBox.m_halfSize *= 0.5f;
		m_startBox.m_center.x = (max.x + min.x) * 0.5f;
		m_startBox.m_center.y = (max.y + min.y) * 0.5f;
		m_startBox.m_center.z = (max.z + min.z) * 0.5f;
		min = lua.GetVector3("CollisionBottomMin");
		max = lua.GetVector3("CollisionBottomMax");
		min -= m_centerOfMass;
		max -= m_centerOfMass;
		m_startBoxes[0].m_halfSize.x = max.x - min.x;
		m_startBoxes[0].m_halfSize.y = max.y - min.y;
		m_startBoxes[0].m_halfSize.z = max.z - min.z;
		m_startBoxes[0].m_halfSize *= 0.5f;
		m_startBoxes[0].m_center.x = (max.x + min.x) * 0.5f;
		m_startBoxes[0].m_center.y = (max.y + min.y) * 0.5f;
		m_startBoxes[0].m_center.z = (max.z + min.z) * 0.5f;
		min = lua.GetVector3("CollisionTopMin");
		max = lua.GetVector3("CollisionTopMax");
		min -= m_centerOfMass;
		max -= m_centerOfMass;
		m_startBoxes[1].m_halfSize.x = max.x - min.x;
		m_startBoxes[1].m_halfSize.y = max.y - min.y;
		m_startBoxes[1].m_halfSize.z = max.z - min.z;
		m_startBoxes[1].m_halfSize *= 0.5f;
		m_startBoxes[1].m_center.x = (max.x + min.x) * 0.5f;
		m_startBoxes[1].m_center.y = (max.y + min.y) * 0.5f;
		m_startBoxes[1].m_center.z = (max.z + min.z) * 0.5f;
	}
	if (g_bfsManager)
		g_bfsManager->ReadAhead(bodyName, 1);
	LuaState panels("unnamed");
	panels.RunFile(panelsName, 0);
	String text;
	int numCrashNodes = 0;
	ObjectNode *crashNodes[512];
	if (g_bfsManager)
		g_bfsManager->ReadAhead(crashName, 1);

	file.Load(bodyName);
	ModelBuffer *buffers = file.m_buffers;
	m_modelBuffers.Add(buffers);
	DrawCall *unk10 = file.m_unk10;
	m_modelUnk10.Add(unk10);
	Model *models = file.m_models;
	m_models.Add(models);
	ObjectNode *nodes = file.m_nodes;
	m_modelNodes.Add(nodes);
	Dummy *dummies = file.m_dummies;
	m_modelDummies.Add(dummies);
	m_dummies.Reserve(file.m_unkC);
	int i;
	for (i = 0; i < file.m_unkC; i++)
	{
		Dummy *dummy = &file.m_dummies[i];
		*(Vector3 *)dummy->m_matrix.m[3] -= m_centerOfMass;
		m_dummies.Add(dummy);
	}
	ObjectNode *hood = NULL;
	ObjectNode *hood2 = NULL;
	if (screen)
		screen->AddProgress(0.15f);

	for (i = 0; i < file.m_unk8; i++)
	{
		ObjectNode *node = &file.m_nodes[i];
		const char *name = node->m_name.c_str();
		if (strstr(name, "_crash"))
			crashNodes[numCrashNodes++] = node;
		else if (!_stricmp(name, "body"))
		{
			m_unkE50 = node;
			m_rootNode->CopyBounds(*node);
			m_rootNode->m_matrix = node->m_matrix;
			m_rootNode->m_boxMin -= m_centerOfMass;
			m_rootNode->m_boxMax -= m_centerOfMass;
			m_rootNode->m_center -= m_centerOfMass;
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
		}
		else if (!_stricmp(name, "body_shadow"))
			m_unk1D30 = node;
		else if (!_stricmp(name, "frame"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			m_unkE54 = node;
		}
		else if (!_stricmp(name, "dash_lo"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			m_dash = node;
			m_unk1104.Add(node);
		}
		else if (!_strnicmp(name, "needle_", 7))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
		}
		else if (!_stricmp(name, "engine_1"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 50.0f);
			node->m_state = &m_state;
			m_engine.m_nodes[0] = node;
		}
		else if (!_stricmp(name, "engine_2"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 50.0f);
			node->m_state = &m_state;
			m_engine.m_nodes[1] = node;
		}
		else if (!_stricmp(name, "engine_3"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 50.0f);
			node->m_state = &m_state;
			m_engine.m_nodes[2] = node;
		}
		else if (!_stricmp(name, "coolingfan_1"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_state = &m_state;
			node->m_lods.Add(NULL, 20.0f);
			m_unk1074.m_nodes[0] = node;
		}
		else if (!_stricmp(name, "coolingfan_2"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_state = &m_state;
			node->m_lods.Add(NULL, 20.0f);
			m_unk1074.m_nodes[1] = node;
		}
		else if (!_stricmp(name, "coolingfan_3"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_state = &m_state;
			node->m_lods.Add(NULL, 20.0f);
			m_unk1074.m_nodes[2] = node;
		}
		else if (!_stricmp(name, "nitro"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_state = &m_state;
			node->m_lods.Add(NULL, 20.0f);
			m_unk1098.m_nodes[0] = node;
		}
		else if (!_stricmp(name, "wheelhub_fl"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 50.0f);
			m_wheelHubs[0] = node;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "wheelhub_fr"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 50.0f);
			m_wheelHubs[1] = node;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "wheelhub_rr"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 50.0f);
			m_wheelHubs[2] = node;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "wheelhub_rl"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 50.0f);
			m_wheelHubs[3] = node;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "driveshaft"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 20.0f);
			m_driveshaft = node;
			m_unk1104.Add(node);
			Model *model = node->m_lods.m_lods[0].m_model;
			for (unsigned int j = 0; j < model->m_parts.GetCount(); j++)
				model->m_parts[j]->m_shape = &m_driveshaftShape;
		}
		else if (!_stricmp(name, "driveshaft_2"))
			continue;
		else if (!_stricmp(name, "susp_front"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 20.0f);
			m_suspension[0] = node;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "susp_rear"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 20.0f);
			m_suspension[1] = node;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "susp_fl"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 20.0f);
			m_springs[0] = node;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "susp_fr"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 20.0f);
			m_springs[1] = node;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "susp_rl"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 20.0f);
			m_springs[3] = node;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "susp_rr"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 20.0f);
			m_springs[2] = node;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "shock_fl"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 20.0f);
			m_shocks[0] = node;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "shock_fr"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 20.0f);
			m_shocks[1] = node;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "shock_rl"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 20.0f);
			m_shocks[3] = node;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "shock_rr"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			node->m_lods.Add(NULL, 20.0f);
			m_shocks[2] = node;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "steering_wheel_lo"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			m_unk2740 = node;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "brakelight"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			m_unk1104.Add(node);
		}
		else if (!_stricmp(name, "trunk"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			m_trunk = new CarLid(this, node, &panels, false);
			m_parts.Add(m_trunk);
		}
		else if (!_stricmp(name, "hood") || !_stricmp(name, "hood_1"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			hood = node;
		}
		else if (!_stricmp(name, "hood_2"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			hood2 = node;
		}
		else if (!_strnicmp(name, "door_", 5))
		{
			bool isRight = !_stricmp(name, "door_r");
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			DynamicObject *door = new HingedObject(this, node, &panels, file.m_dummies, file.m_unkC, isRight);
			if (isRight)
				m_lids[1] = door;
			else
				m_lids[0] = door;
			m_parts.Add(door);
		}
		else if (!strstr(name, "shadow"))
		{
			*(Vector3 *)node->m_matrix.m[3] -= m_centerOfMass;
			m_parts.Add(new DynamicObject(this, node, &panels, file.m_dummies, file.m_unkC));
		}
	}

	for (i = 0; i < 4; i++)
	{
		ObjectNode *shock = m_shocks[i];
		ObjectNode *hub = m_wheelHubs[i];
		if (shock && hub)
		{
			m_shockShape[i].x = -shock->m_boxMin.y;
			m_shockShape[i].y = shock->m_matrix.m[3][1] + shock->m_boxMin.y - hub->m_matrix.m[3][1];
			m_shockShape[i].z = 1.0f;
			m_shockShape[i].w = 1.0f;
			Model *model = shock->m_lods.m_lods[0].m_model;
			for (unsigned int j = 0; j < model->m_parts.GetCount(); j++)
				model->m_parts[j]->m_shape = &m_shockShape[i];
		}
		ObjectNode *spring = m_springs[i];
		if (spring)
		{
			Model *model = spring->m_lods.m_lods[0].m_model;
			for (unsigned int j = 0; j < model->m_parts.GetCount(); j++)
				model->m_parts[j]->m_shape = &m_springShape[i];
		}
	}
	if (screen)
		screen->AddProgress(0.1f);
	if (hood)
	{
		m_hood = new CarLid(this, hood, &panels, true);
		m_parts.Add(m_hood);
		if (hood2)
			m_hood->m_nodes[1] = hood2;
	}

	for (i = 0; i < file.m_unkC; i++)
	{
		const Dummy *dummy = &file.m_dummies[i];
		const char *name = dummy->m_name.c_str();
		const Vector3 &position = *(const Vector3 *)dummy->m_matrix.m[3];
		if (!_stricmp(name, "placeholder_tire_fl"))
		{
			m_tires[0].m_position = position;
			m_unkFC0[0].m_position = position;
		}
		else if (!_stricmp(name, "placeholder_tire_fr"))
		{
			m_tires[1].m_position = position;
			m_unkFC0[1].m_position = position;
		}
		else if (!_stricmp(name, "placeholder_tire_rl"))
		{
			m_tires[3].m_position = position;
			m_unkFC0[3].m_position = position;
		}
		else if (!_stricmp(name, "placeholder_tire_rr"))
		{
			m_tires[2].m_position = position;
			m_unkFC0[2].m_position = position;
		}
	}
	m_wheelSuspension[0].m_position = m_tires[0].m_position;
	m_wheels[0].m_unk130 = m_tires[0].m_position;
	m_wheels[0].m_matrix.SetPosition(m_tires[0].m_position);
	m_wheelSuspension[1].m_position = m_tires[1].m_position;
	m_wheels[1].m_unk130 = m_tires[1].m_position;
	m_wheels[1].m_matrix.SetPosition(m_tires[1].m_position);
	m_wheelSuspension[3].m_position = m_tires[3].m_position;
	m_wheels[3].m_unk130 = m_tires[3].m_position;
	m_wheels[3].m_matrix.SetPosition(m_tires[3].m_position);
	m_wheelSuspension[2].m_position = m_tires[2].m_position;
	m_wheels[2].m_unk130 = m_tires[2].m_position;
	m_wheels[2].m_matrix.SetPosition(m_tires[2].m_position);
	if (g_bfsManager)
		g_bfsManager->ReadAhead("data/cars/shared/tire_1.bgm", 1);

	text = directory;
	text += "crash.dat";
	if (FileExists(text.c_str(), 0))
	{
		File crashFile(text.c_str(), STREAM_READ | FILE_UNK8);
		int count;
		crashFile.Read(&count, 4);
		for (i = 0; i < count; i++)
		{
			String name = ReadString(&crashFile);
			int numParts;
			crashFile.Read(&numParts, 4);
			if (numParts > 0)
			{
				if (!_stricmp(name.c_str(), "body_crash"))
				{
					Model *model = m_unkE50->m_lods.m_lods[0].m_model;
					m_unk10D8 = new ObjectParts;
					LuaValue table = panels.GetGlobal(m_unkE50->m_name.c_str());
					Vector2 volume = table.GetVector2("CrashVolume");
					m_unk10D8->m_minRadius = volume.x;
					m_unk10D8->m_maxRadius = volume.y;
					float nominal = table.GetFloat("CrashNominal");
					Vector2 momentum = table.GetVector2("CrashMomentum") * m_mass;
					m_unk10D8->m_minStrength = momentum.x;
					m_unk10D8->m_maxStrength = momentum.y;
					m_unk10D8->m_unk20 = nominal * m_mass;
					m_unk10D8->Read(model, m_unkE50, numParts, crashFile);
				}
				else
				{
					int length = name.size() - 6;	// without "_crash"
					int found = 0;
					for (int j = 0; j < m_parts.GetCount() && !found; j++)
					{
						DynamicObject *object = m_parts[j];
						for (int k = 0; k < 2; k++)
						{
							ObjectNode *node = object->m_nodes[k];
							if (node && !_strnicmp(node->m_name.c_str(), name.c_str(), length))
							{
								ObjectParts *parts = new ObjectParts;
								LuaValue table = panels.GetGlobal(node->m_name.c_str());
								Vector2 volume = table.GetVector2("CrashVolume");
								parts->m_minRadius = volume.x;
								parts->m_maxRadius = volume.y;
								float nominal = table.GetFloat("CrashNominal");
								Vector2 momentum = table.GetVector2("CrashMomentum") * m_mass;
								parts->m_minStrength = momentum.x;
								parts->m_maxStrength = momentum.y;
								parts->m_unk20 = nominal * m_mass;
								parts->Read(node->m_lods.m_lods[0].m_model, node, numParts, crashFile);
								if (k == 0)
									object->m_parts = parts;
								object->m_nodeParts[k] = parts;
								found = 1;
								break;
							}
						}
					}
				}
			}
		}
		crashFile.Close();
	}
	if (screen)
		screen->AddProgress(0.1f);

	for (i = 0; i < m_parts.GetCount(); i++)
	{
		DynamicObject *object = m_parts[i];
		object->Unk8(m_parts, file.m_dummies, file.m_unkC);
		String joint = object->m_node->m_name;
		joint += "_joint";
		for (int j = 0; j < file.m_unkC; j++)
		{
			if (!_stricmp(joint.c_str(), file.m_dummies[j].m_name.c_str()))
			{
				object->SetUnk34C(*(const Vector3 *)file.m_dummies[j].m_matrix.m[3]);
				break;
			}
		}
	}
	if (screen)
		screen->AddProgress(0.05f);
	if (g_bfsManager)
		g_bfsManager->ReadAhead("data/cars/shared/tire_2.bgm", 1);
	LoadTires(&file, "tire_1.bgm", 0);
	if (screen)
		screen->AddProgress(0.05f);
	LoadTires(&file, "tire_2.bgm", 1);
	LoadWipers(&file, directory);
	if (screen)
		screen->AddProgress(0.05f);
}
