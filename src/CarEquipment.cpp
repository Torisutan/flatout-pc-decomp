// Parts of the car that depend on its equipment, and places in its model.
// File name: inferred (0x42acc0 and 0x42e850..0x42ec60).
#include <math.h>
#include <string.h>
#include "Car.h"
#include "FloatToInt.h"
#include "Inventory.h"
#include "Model.h"
#include "NodeTree.h"
#include "Race.h"
#include "ScriptHost.h"
#include "VectorTools.h"

// FUNCTION: FLATOUT 0x0042a980
// name: inferred - for the message to the other machines, 0x490430
void Car::GetDamage(CarDamageData *data) const
{
	for (int i = 0; i < 4; i++)
	{
		data->m_brakes[i] = PackUnit(m_wheels[i].m_brakeHealth);
		data->m_unk8[i] = PackUnit(m_unk376C[i]);
		data->m_unkC[i] = PackUnit(m_wheels[i].m_unk178);
	}
	data->m_engine = PackUnit(m_performance.m_engine.m_health);
	data->m_unk11 = PackUnit(m_performance.m_engine.m_unk124);
	data->m_unk12 = PackUnit(m_performance.m_engine.m_unk128);
}

// FUNCTION: FLATOUT 0x0042ab70
// name: inferred - see GetDamage
void Car::SetDamage(const CarDamageData *data)
{
	for (int i = 0; i < 4; i++)
	{
		m_wheels[i].m_brakeHealth = data->m_brakes[i] * (1.0f / 255.0f);
		m_unk376C[i] = data->m_unk8[i] * (1.0f / 255.0f);
		m_wheels[i].m_unk178 = data->m_unkC[i] * (1.0f / 255.0f);
	}
	m_performance.m_engine.m_health = data->m_engine * (1.0f / 255.0f);
	m_performance.m_engine.m_unk124 = data->m_unk11 * (1.0f / 255.0f);
	m_performance.m_engine.m_unk128 = data->m_unk12 * (1.0f / 255.0f);
}

// FUNCTION: FLATOUT 0x0042acc0
// name: inferred - shows the engine and the tires that the player has bought
void Car::UpdateMeshes()
{
	lua_State *state = g_scriptHost->m_lua->m_state;
	LuaState lua(state);
	LuaStackGuard guard(state);
	Equipment *engine = FindEquipment(g_playerInventory->GetEquipmentList(m_player->m_index), "Car", "Engine");
	SetEngineMesh(lua[engine->GetRootTable()][engine->GetTypeTable()][engine->GetName()].GetInt("Mesh") - 1);
	Equipment *tires = FindEquipment(g_playerInventory->GetEquipmentList(m_player->m_index), "Car", "Tires");
	SetTireMesh(lua[tires->GetRootTable()][tires->GetTypeTable()][tires->GetName()].GetInt("Mesh") - 1);
	ShowUnk1098(0);
}

// FUNCTION: FLATOUT 0x0042af00
// name: inferred - reads the values of the tires from the script database and scales the table "GlobalDynamics" with them
void Car::LoadTires()
{
	Equipment *equipment = FindEquipment(g_playerInventory->GetEquipmentList(m_player->m_index), "Car", "Tires");
	lua_State *state = g_scriptHost->m_lua->m_state;
	LuaState lua(state);
	LuaStackGuard guard(state);
	lua.RunFile("data/global/dynamics/tiredynamics.bed", 0);
	LuaValue table = LuaValue(state, LUA_GLOBALSINDEX)[equipment->GetRootTable()][equipment->GetTypeTable()][equipment->GetName()][g_playerInventory->GetSettingsTable()];
	LuaValue local = table["LocalDynamics"];
	float rollingResistance = local.GetFloat("RollingResistance");
	float inducedDragCoeff = local.GetFloat("InducedDragCoeff");
	float pneumaticTrail = local.GetFloat("PneumaticTrail");
	float pneumaticOffset = local.GetFloat("PneumaticOffset");
	float optimalSlipRatio = local.GetFloat("OptimalSlipRatio");
	float optimalSlipAngle = local.GetFloat("OptimalSlipAngle");
	float optimalSlipLoad = local.GetFloat("OptimalSlipLoad");
	float optimalLoadFactor = local.GetFloat("OptimalLoadFactor");
	Vector2 xFriction = local.GetVector2("XFriction");
	Vector2 zFriction = local.GetVector2("ZFriction");
	float weight = m_mass * 0.25f * 9.81f;
	Vector3 xStiffness(optimalSlipLoad * weight * 2.68f / tanf(optimalSlipAngle * (3.14159265f / 180.0f)), optimalLoadFactor * weight * 0.001f, 0.0f);
	Vector3 zStiffness(0.0f, optimalSlipLoad / optimalSlipRatio * weight * 2.68f / (weight * 0.001f), 0.0f);

	LuaValue global = LuaValue(state, LUA_GLOBALSINDEX)["GlobalDynamics"];
	for (int i = 0; i < global.GetCount(); i++)
	{
		LuaValue entry = global[i + 1];
		m_tireDynamics[i].m_rollingResistance = entry["RollingResistance"].ToFloat() * rollingResistance;
		m_tireDynamics[i].m_inducedDragCoeff = entry["InducedDragCoeff"].ToFloat() * inducedDragCoeff;
		m_tireDynamics[i].m_pneumaticTrail = entry["PneumaticTrail"].ToFloat() * pneumaticTrail;
		m_tireDynamics[i].m_pneumaticOffset = entry["PneumaticOffset"].ToFloat() * pneumaticOffset;
		m_tireDynamics[i].m_zStiffness[0] = entry["ZStiffness"][1].ToFloat() * zStiffness.x;
		m_tireDynamics[i].m_zStiffness[1] = entry["ZStiffness"][2].ToFloat() * zStiffness.y;
		m_tireDynamics[i].m_zStiffness[2] = entry["ZStiffness"][3].ToFloat() * zStiffness.z;
		m_tireDynamics[i].m_xStiffness[0] = entry["XStiffness"][1].ToFloat() * xStiffness.x;
		m_tireDynamics[i].m_xStiffness[1] = entry["XStiffness"][2].ToFloat() * xStiffness.y;
		m_tireDynamics[i].m_xStiffness[2] = entry["XStiffness"][3].ToFloat() * xStiffness.z;
		m_tireDynamics[i].m_cStiffness[0] = entry["CStiffness"][1].ToFloat() * 0.0f;
		m_tireDynamics[i].m_cStiffness[1] = entry["CStiffness"][2].ToFloat() * 0.0f;
		m_tireDynamics[i].m_zFriction.x = entry["ZFriction"][1].ToFloat() * zFriction.x;
		m_tireDynamics[i].m_zFriction.y = entry["ZFriction"][2].ToFloat() * zFriction.y;
		m_tireDynamics[i].m_xFriction.x = entry["XFriction"][1].ToFloat() * xFriction.x;
		m_tireDynamics[i].m_xFriction.y = entry["XFriction"][2].ToFloat() * xFriction.y;
		m_tireDynamics[i].m_slideControl = entry.GetFloat("SlideControl");
		m_tireDynamics[i].m_underSteer = entry.GetFloat("UnderSteer");
		m_tireDynamics[i].m_slowDown = entry.GetFloat("SlowDown");
	}

	m_axleTires[0].m_mass = table.GetFloat("Mass");
	m_axleTires[0].m_momentOfInertia = table.GetFloat("MomentOfInertia");
	m_axleTires[0].m_radius = table.GetFloat("Radius");
	m_axleTires[0].m_width = table.GetFloat("Width");
	m_axleTires[0].m_suspensionLift = table.GetFloat("SuspensionLift");
	m_axleTires[1] = m_axleTires[0];
}

// FUNCTION: FLATOUT 0x0042b920
// name: inferred - reads the values of the suspension from the script database, the damping depends on the weight of the car
void Car::LoadSuspension()
{
	lua_State *state = g_scriptHost->m_lua->m_state;
	LuaState lua(state);
	LuaStackGuard guard(state);
	Equipment *equipment = FindEquipment(g_playerInventory->GetEquipmentList(m_player->m_index), "Car", "Suspension");
	float wheelMass = m_mass * 0.25f;
	float weight = wheelMass * 9.81f;
	float inverseMass = 1.0f / wheelMass;
	for (int i = 0; i < 2; i++)
	{
		LuaStackGuard tableGuard(state);
		LuaValue table = i == 0 ?
			lua[equipment->GetRootTable()][equipment->GetTypeTable()][equipment->GetName()][g_playerInventory->GetSettingsTable()]["Front"] :
			lua[equipment->GetRootTable()][equipment->GetTypeTable()][equipment->GetName()][g_playerInventory->GetSettingsTable()]["Rear"];
		m_axleSuspension[i].m_minLength = table.GetFloat("MinLength");
		m_axleSuspension[i].m_maxLength = table.GetFloat("MaxLength");
		m_axleSuspension[i].m_restLength = table.GetFloat("RestLength");
		m_axleSuspension[i].m_springRate = weight / table.GetFloat("DefaultCompression");
		float criticalDamp = sqrtf(m_axleSuspension[i].m_springRate * inverseMass) * wheelMass * 2.0f;
		m_axleSuspension[i].m_bumpDamp = table.GetFloat("BumpDamp") * criticalDamp;
		m_axleSuspension[i].m_reboundDamp = table.GetFloat("ReboundDamp") * criticalDamp;
		m_axleSuspension[i].m_bumperLength = table.GetFloat("BumperLength");
		m_axleSuspension[i].m_bumperConst = table.GetFloat("BumperConst");
		m_axleSuspension[i].m_bumperRestitution = table.GetFloat("BumperRestitution");
		m_axleSuspension[i].m_rollBarStiffness = table.GetFloat("RollBarStiffness") * m_axleSuspension[i].m_springRate;
		m_axleSuspension[i].m_camberAngle = table.GetFloat("CamberAngle") * (3.14159265f / 180.0f);
		m_axleSuspension[i].m_camberChangeUp = table.GetFloat("CamberChangeUp") * (3.14159265f / 180.0f);
		m_axleSuspension[i].m_camberChangeDown = table.GetFloat("CamberChangeDown") * (3.14159265f / 180.0f);
		m_axleSuspension[i].m_camberChangeIn = table.GetFloat("CamberChangeIn");
		m_axleSuspension[i].m_camberChangeOut = table.GetFloat("CamberChangeOut");
	}
}

// FUNCTION: FLATOUT 0x0042c120
// name: inferred - gives the wheels the values of the tires and of the suspension
void Car::SetUpWheels()
{
	float weight = m_unk1130 * 0.25f * 9.81f;
	m_axleSuspension[0].m_unk40 = m_axleTires[0].m_suspensionLift + m_axleSuspension[0].m_restLength - weight / m_axleSuspension[0].m_springRate;
	m_axleSuspension[1].m_unk40 = m_axleTires[1].m_suspensionLift + m_axleSuspension[1].m_restLength - weight / m_axleSuspension[1].m_springRate;
	for (int i = 0; i < 4; i++)
	{
		const AxleSuspension &axle = m_axleSuspension[i >> 1];
		float radius = m_axleTires[i >> 1].m_radius;
		m_wheels[i].SetInertia(m_axleTires[i >> 1].m_momentOfInertia);
		m_wheels[i].m_mass = m_axleTires[i >> 1].m_mass;
		m_wheels[i].m_radius = radius;
		m_wheels[i].m_inverseRadius = 1.0f / radius;
		m_wheels[i].m_unk1B0 = 1.0f / (radius * 3.14159265f);
		m_wheels[i].m_unk1B4 = m_wheels[i].m_unk1B0 * 10.0f;
		float lift = m_axleTires[i >> 1].m_suspensionLift;
		Vector3 position(m_wheelSuspension[i].m_position.x, m_wheels[i].m_radius - m_centerOfMass.y, m_wheelSuspension[i].m_position.z);
		m_wheelSuspension[i].m_position = position;
		m_wheels[i].m_unk130 = position;
		m_wheelSuspension[i].m_restLength = lift + axle.m_restLength;
		m_wheelSuspension[i].m_minLength = lift + axle.m_minLength;
		m_wheelSuspension[i].m_maxLength = lift + axle.m_maxLength;
		m_wheelSuspension[i].m_springRate = axle.m_springRate;
		m_wheelSuspension[i].m_bumpDamp = axle.m_bumpDamp;
		m_wheelSuspension[i].m_reboundDamp = axle.m_reboundDamp;
		m_wheelSuspension[i].m_bumperStart = axle.m_bumperLength + axle.m_minLength + lift;
		m_wheelSuspension[i].m_bumperConst = axle.m_bumperConst;
		m_wheelSuspension[i].m_bumperRestitution = axle.m_bumperRestitution;
	}
}

// FUNCTION: FLATOUT 0x0042e020
// name: inferred - moves the visible parts of the suspension with the wheels and turns a part of the engine
void Car::Unk42e020()
{
	m_state.m_unk0 = true;
	TransformPoint(m_state.m_unk8, m_body.m_box.m_center, m_body.m_matrix);
	ObjectNode *hub;
	ObjectNode *shock;
	ObjectNode *spring;

	hub = m_wheelHubs[0];
	if (hub)
	{
		hub->m_matrix = m_wheels[0].m_matrix;
		shock = m_shocks[0];
		if (shock)
			m_shockShape[0].w = (shock->m_matrix.m[3][1] - hub->m_matrix.m[3][1] - m_shockShape[0].y) / m_shockShape[0].x;
	}
	spring = m_springs[0];
	if (spring)
		m_springShape[0].w = (m_wheels[0].m_matrix.m[3][1] - spring->m_matrix.m[3][1]) / spring->m_boxMin.x;

	hub = m_wheelHubs[1];
	if (hub)
	{
		hub->m_matrix = m_wheels[1].m_matrix;
		shock = m_shocks[1];
		if (shock)
			m_shockShape[1].w = (shock->m_matrix.m[3][1] - hub->m_matrix.m[3][1] - m_shockShape[1].y) / m_shockShape[1].x;
	}
	spring = m_springs[1];
	if (spring)
		m_springShape[1].w = (m_wheels[1].m_matrix.m[3][1] - spring->m_matrix.m[3][1]) / spring->m_boxMin.x;

	hub = m_wheelHubs[2];
	if (hub)
	{
		hub->m_matrix = m_wheels[2].m_matrix;
		shock = m_shocks[2];
		if (shock)
			m_shockShape[2].w = (shock->m_matrix.m[3][1] - hub->m_matrix.m[3][1] - m_shockShape[2].y) / m_shockShape[2].x;
	}
	spring = m_springs[2];
	if (spring)
		m_springShape[2].w = (m_wheels[2].m_matrix.m[3][1] - spring->m_matrix.m[3][1]) / spring->m_boxMin.x;

	hub = m_wheelHubs[3];
	if (hub)
	{
		hub->m_matrix = m_wheels[3].m_matrix;
		shock = m_shocks[3];
		if (shock)
			m_shockShape[3].w = (shock->m_matrix.m[3][1] - hub->m_matrix.m[3][1] - m_shockShape[3].y) / m_shockShape[3].x;
	}
	spring = m_springs[3];
	if (spring)
		m_springShape[3].w = (m_wheels[3].m_matrix.m[3][1] - spring->m_matrix.m[3][1]) / spring->m_boxMin.x;

	// the axles lie between the places of their two wheels
	if (m_suspension[0])
	{
		Matrix &matrix = m_suspension[0]->m_matrix;
		matrix.m[2][0] = 0.0f;
		matrix.m[2][1] = 0.0f;
		matrix.m[2][2] = 1.0f;
		float height1 = m_wheels[0].m_matrix.m[3][1];
		float height2 = m_wheels[1].m_matrix.m[3][1];
		matrix.m[3][1] = (height1 + height2) * 0.5f;
		float x = m_wheels[1].m_matrix.m[3][0] - m_wheels[0].m_matrix.m[3][0];
		float y = height2 - height1;
		float scale = 1.0f / sqrtf(x * x + y * y);
		matrix.m[0][0] = x * scale;
		matrix.m[0][1] = y * scale;
		matrix.m[0][2] = 0.0f * scale;
		SetCross(*(Vector3 *)matrix.m[1], *(const Vector3 *)matrix.m[2], *(const Vector3 *)matrix.m[0]);
	}
	if (m_suspension[1])
	{
		Matrix &matrix = m_suspension[1]->m_matrix;
		matrix.m[2][0] = 0.0f;
		matrix.m[2][1] = 0.0f;
		matrix.m[2][2] = 1.0f;
		float height1 = m_wheels[3].m_matrix.m[3][1];
		float height2 = m_wheels[2].m_matrix.m[3][1];
		matrix.m[3][1] = (height1 + height2) * 0.5f;
		float x = m_wheels[2].m_matrix.m[3][0] - m_wheels[3].m_matrix.m[3][0];
		float y = height2 - height1;
		float scale = 1.0f / sqrtf(x * x + y * y);
		matrix.m[0][0] = x * scale;
		matrix.m[0][1] = y * scale;
		matrix.m[0][2] = 0.0f * scale;
		SetCross(*(Vector3 *)matrix.m[1], *(const Vector3 *)matrix.m[2], *(const Vector3 *)matrix.m[0]);
	}
	if (m_driveshaft)
		m_driveshaftShape.w = ((m_wheels[3].m_matrix.m[3][1] + m_wheels[2].m_matrix.m[3][1]) * 0.5f - m_driveshaft->m_matrix.m[3][1]) / m_driveshaft->m_boxMin.x;
	ObjectNode *node = m_unk1074.GetCurrent();
	if (node)
	{
		float angle = ((unsigned int)g_race->m_unk1E24C & 0xFF) * (2.0f * 3.14159265f / 255.0f);
		float s = sinf(angle);
		float c = cosf(angle);
		Matrix rotation;
		rotation.SetIdentity();
		rotation.m[0][0] = c;
		rotation.m[0][1] = s;
		rotation.m[1][0] = -s;
		rotation.m[1][1] = c;
		for (int i = 0; i < 3; i++)
			*(Vector4 *)node->m_matrix.m[i] = *(const Vector4 *)rotation.m[i];
	}
}

// FUNCTION: FLATOUT 0x0042e490
// name: inferred - brings the nodes of the body, the loose parts and the wheels to the place of the car
void Car::UpdateNodes()
{
	m_rootNode->UpdateTree();
	for (DynamicObject **part = m_parts.Begin(); part != m_parts.End(); part++)
	{
		if ((*part)->m_parentNode)
			(*part)->m_node->UpdateTree();
	}
	ObjectNode *body = m_unkE50;
	if (body)
	{
		AddFlaggedNode(body);
		body->m_flags |= 0x200;
		if (m_unk1D30)
		{
			m_unk1D30->m_matrix = body->m_worldMatrix;
			m_unk1D30->m_worldMatrix = body->m_worldMatrix;
		}
	}
	for (int i = 0; i < 4; i++)
	{
		ObjectNode *node = m_unkFC0[i].GetCurrent();
		m_shadow->m_wheelNodes[i] = node;
		if (node)
		{
			node->m_matrix = m_wheels[i].m_matrix;
			node->m_worldMatrix = m_wheels[i].m_worldMatrix;
		}
	}
	m_shadow->Update();
	if (m_driverShadow)
		m_driverShadow->Update();
}

// FUNCTION: FLATOUT 0x0042e680
// name: inferred - 0: seen from the seat of the driver, with all details and other windows, 2: not drawn
void Car::SetViewMode(int mode)
{
	if (mode == m_unk1C68 && !m_unk1C70)
		return;
	m_unk1C68 = mode;
	if (mode == 2)
		HideTree(m_rootNode);
	else
		ShowTree(m_rootNode);
	int i;
	int windowMode = 8;
	if (mode == 0)
	{
		if (m_unk2740)
			m_unk2740->m_lods.SetFixedLod(0);
		if (m_unk1E30)
			m_unk1E30->m_lods.SetFixedLod(0);
		if (m_dash)
			m_dash->m_lods.SetFixedLod(0);
		windowMode = 9;
		for (i = 0; i < 4; i++)
		{
			if (m_windows[i].m_material)
				m_windows[i].m_material->m_flags |= 2;
		}
	}
	else
	{
		if (m_unk2740)
			m_unk2740->m_lods.SetFixedLod(1);
		if (m_unk1E30)
			m_unk1E30->m_lods.SetFixedLod(1);
		if (m_dash)
			m_dash->m_lods.SetFixedLod(1);
		for (i = 0; i < 4; i++)
		{
			if (m_windows[i].m_material)
				m_windows[i].m_material->m_flags &= ~2;
		}
	}
	for (unsigned int part = 0; part < m_windowParts.GetCount(); part++)
		m_windowParts[part]->m_unk8 = m_windowParts[part]->m_unk8 & ~0xFF | windowMode;
}

// FUNCTION: FLATOUT 0x0042e850
// name: inferred - called with the entry "Mesh" of the engine, the hood changes with the third one
void Car::SetEngineMesh(int mesh)
{
	if (m_engine.m_shown != -1)
	{
		m_engine.DetachCurrent();
		m_engine.Hide(m_engine.m_current);
		m_engine.m_current = mesh;
		m_unk1074.DetachCurrent();
		m_unk1074.Hide(m_unk1074.m_current);
		m_unk1074.m_current = mesh;
		if (mesh != -1)
		{
			m_engine.SetParent(m_rootNode);
			m_engine.Show(mesh);
			m_unk1074.SetParent(m_rootNode);
			m_unk1074.Show(mesh);
		}
	}
	else
	{
		m_engine.m_current = mesh;
		m_unk1074.m_current = mesh;
	}
	DynamicObject *hood = FindPart("hood_1");
	if (hood)
	{
		if (mesh == 2 && hood->m_nodes[1])
		{
			hood->m_node = hood->m_nodes[1];
			hood->m_parts = hood->m_nodeParts[1];
		}
		else
		{
			hood->m_node = hood->m_nodes[0];
			hood->m_parts = hood->m_nodeParts[0];
		}
	}
}

// FUNCTION: FLATOUT 0x0042e9a0
// name: inferred - called with the entry "Mesh" of the tires
void Car::SetTireMesh(int mesh)
{
	int i;
	if (m_tires[0].m_shown != -1)
	{
		for (i = 0; i < 4; i++)
		{
			m_tires[i].DetachCurrent();
			m_tires[i].Hide(m_tires[i].m_current);
			m_tires[i].m_current = mesh;
			m_unkFC0[i].m_current = mesh;
			if (mesh != -1)
			{
				m_wheels[i].SetNode(m_tires[i].m_nodes[mesh]);
				m_tires[i].Show(mesh);
			}
		}
	}
	else
	{
		for (i = 0; i < 4; i++)
		{
			m_unkFC0[i].m_current = mesh;
			m_tires[i].m_current = mesh;
			m_wheels[i].SetNode(mesh == -1 ? NULL : m_tires[i].m_nodes[mesh]);
		}
	}
}

// FUNCTION: FLATOUT 0x0042eaf0
// name: inferred - see SetEngineMesh, always called with 0
void Car::ShowUnk1098(int index)
{
	if (m_unk1098.m_shown != -1)
	{
		m_unk1098.DetachCurrent();
		m_unk1098.Hide(m_unk1098.m_current);
		m_unk1098.m_current = index;
		if (index != -1)
		{
			m_unk1098.SetParent(m_rootNode);
			m_unk1098.Show(index);
		}
	}
	else
		m_unk1098.m_current = index;
}

// FUNCTION: FLATOUT 0x0042eb80
// name: inferred - looks up a place of the model by its name
Dummy *FindDummy(const PointerList<Dummy *> &dummies, const char *name)
{
	Dummy *found = NULL;
	for (Dummy **dummy = dummies.Begin(); dummy != dummies.End(); dummy++)
	{
		if (!_stricmp((*dummy)->m_name.c_str(), name))
		{
			found = *dummy;
			break;
		}
	}
	return found;
}

// FUNCTION: FLATOUT 0x0042ebd0
// name: inferred - looks for the places "exhaust_r_dummy_1" and "exhaust_l_dummy_1"
void Car::FindExhausts()
{
	m_numExhausts = 0;
	Dummy *dummy = FindDummy(m_dummies, "exhaust_r_dummy_1");
	if (dummy)
		GetTranslation(dummy->m_matrix, m_exhausts[m_numExhausts++]);
	dummy = FindDummy(m_dummies, "exhaust_l_dummy_1");
	if (dummy)
		GetTranslation(dummy->m_matrix, m_exhausts[m_numExhausts++]);
}

// FUNCTION: FLATOUT 0x0042ec60
// name: inferred - looks for the places "engine_fire_dummy" and "engine_smoke_dummy"
void Car::FindEnginePlaces()
{
	m_firePosition = Vector3(0.0f, 2.0f, 0.0f);
	m_smokePosition = Vector3(0.0f, 2.0f, 0.0f);
	Dummy *dummy = FindDummy(m_dummies, "engine_fire_dummy");
	if (dummy)
		GetTranslation(dummy->m_matrix, m_firePosition);
	dummy = FindDummy(m_dummies, "engine_smoke_dummy");
	if (dummy)
		GetTranslation(dummy->m_matrix, m_smokePosition);
}

// FUNCTION: FLATOUT 0x0042ed00
// name: inferred - the wheels that turn on the ground throw the particles of the two effects of its kind
void Car::Unk42ed00()
{
	for (int i = 0; i < 4; i++)
	{
		if (m_wheels[i].m_unk170)
		{
			const GroundKind &ground = g_scene->m_groundKinds[m_wheelSurfaces[i]];
			if (ground.m_effects[0][0])
			{
				switch (ground.m_effects[0][0])
				{
				case 1:
					m_unk1D34->AddSpray(this, &m_wheels[i]);
					m_unk1D38->AddFromWheel(this, ground.m_effects[0][1] - 1, &m_wheels[i]);
					break;
				case 2:
					m_dirt.AddFromWheel(this, ground.m_effects[0][1] - 1, &m_wheels[i]);
					break;
				case 3:
					m_unk1D34->AddSpray(this, &m_wheels[i]);
					break;
				case 4:
					m_unk1D34->AddDrops(i, &m_wheels[i], this);
					break;
				}
			}
			if (ground.m_effects[1][0])
			{
				switch (ground.m_effects[1][0])
				{
				case 1:
					m_unk1D38->AddFromWheel(this, ground.m_effects[1][1] - 1, &m_wheels[i]);
					break;
				case 2:
					m_dirt.AddFromWheel(this, ground.m_effects[1][1] - 1, &m_wheels[i]);
					break;
				case 3:
					m_unk1D34->AddSpray(this, &m_wheels[i]);
					break;
				case 4:
					m_unk1D34->AddDrops(i, &m_wheels[i], this);
					break;
				}
			}
		}
	}
}
