// Script table "Equipment": loading, reading and changing the equipment of the players.
// File name: inferred (functions 0x43bc60..0x43cb80, between the lists and the constructor of the same classes).
#include <string.h>
#include "Game.h"
#include "Inventory.h"
#include "Player.h"
#include "ScriptHost.h"

static int AddEquipment(lua_State *L);
// name: script - registered in 0x43bc60
static int GetPlayerInventory(lua_State *L);
static int SetPlayerInventory(lua_State *L);

// FUNCTION: FLATOUT 0x0043bc60
// name: inferred - creates the script table Equipment
void EquipmentManager::RegisterScript()
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	lua_newtable(L);
	int table = lua_gettop(L);
	lua_pushstring(L, "Equipment");
	lua_pushvalue(L, table);
	lua_settable(L, LUA_GLOBALSINDEX);
	SetFunction(L, table, "GetPlayerInventory", GetPlayerInventory);
	SetFunction(L, table, "SetPlayerInventory", SetPlayerInventory);
	g_scriptHost->m_lua->SetFunction("AddEquipment", AddEquipment);
}

// FUNCTION: FLATOUT 0x0043bd20
// name: inferred - fills the list of a player from the script table Players, or with new equipment in career mode
void EquipmentManager::LoadEquipment(Player *player)
{
	Equipment *equipment;
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(L);
	EquipmentList *list = &m_equipment[player->m_index];
	if (g_game->m_gameMode != GAMEMODE_HOST && g_game->m_gameMode != GAMEMODE_JOIN)
	{
		if (g_game->m_careerMode && !g_game->m_unk10)
		{
			list->Clear(0);
			equipment = new Equipment(1);
			equipment->m_unk4 = 1;
			list->Add(equipment);
			equipment = new Equipment(2);
			equipment->m_unk4 = 1;
			list->Add(equipment);
			equipment = new Equipment(3);
			equipment->m_unk4 = 1;
			list->Add(equipment);
			equipment = new Equipment(4);
			equipment->m_unk4 = 1;
			list->Add(equipment);
			equipment = new Equipment(5);
			equipment->m_unk4 = 1;
			list->Add(equipment);
		}
		else
		{
			list->Clear(0);
			int index = player->m_unk2C4 + 1;
			LuaValue owned = LuaValue(L, LUA_GLOBALSINDEX)["Players"][index];
			if (owned.IsNil())
				return;
			equipment = m_equipment[0].Find(owned["Body"].ToString());
			if (equipment)
			{
				equipment->m_unk4 = 0;
				list->Add(equipment);
			}
			equipment = m_equipment[0].Find(owned["Engine"].ToString());
			if (equipment)
			{
				equipment->m_unk4 = 0;
				list->Add(equipment);
			}
			equipment = m_equipment[0].Find(owned["Gearbox"].ToString());
			if (equipment)
			{
				equipment->m_unk4 = 0;
				list->Add(equipment);
			}
			equipment = m_equipment[0].Find(owned["Suspension"].ToString());
			if (equipment)
			{
				equipment->m_unk4 = 0;
				list->Add(equipment);
			}
			equipment = m_equipment[0].Find(owned["Tires"].ToString());
			if (equipment)
			{
				equipment->m_unk4 = 0;
				list->Add(equipment);
			}
		}
	}
	else
	{
		list->Clear(0);
		int index = player->m_unk2C4 + 1;
		LuaValue owned = LuaValue(L, LUA_GLOBALSINDEX)["Players"][index];
		if (owned.IsNil())
			return;
		equipment = m_equipment[0].Find(owned["Body"].ToString());
		if (equipment)
		{
			equipment->m_unk4 = 0;
			list->Add(equipment);
		}
		equipment = m_equipment[0].Find(owned["Engine"].ToString());
		if (equipment)
		{
			equipment->m_unk4 = 0;
			list->Add(equipment);
		}
		equipment = m_equipment[0].Find(owned["Gearbox"].ToString());
		if (equipment)
		{
			equipment->m_unk4 = 0;
			list->Add(equipment);
		}
		equipment = m_equipment[0].Find(owned["Suspension"].ToString());
		if (equipment)
		{
			equipment->m_unk4 = 0;
			list->Add(equipment);
		}
		equipment = m_equipment[0].Find(owned["Tires"].ToString());
		if (equipment)
		{
			equipment->m_unk4 = 0;
			list->Add(equipment);
		}
	}
}

// FUNCTION: FLATOUT 0x0043c250
// name: inferred - fills the list of a player from the script table Players and stops the game when a part does not exist
void EquipmentManager::LoadPlayerEquipment(Player *player)
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(L);
	int profile = player->m_unk2C4 + 1;
	int index = player->m_index;
	LuaValue owned = LuaValue(L, LUA_GLOBALSINDEX)["Players"][profile];
	if (owned.IsNil())
		return;
	EquipmentList *list = &m_equipment[index];
	list->Clear(0);
	Equipment *equipment;
	equipment = m_equipment[0].Find(owned["Body"].ToString());
	if (equipment)
	{
		equipment->m_unk4 = 0;
		list->Add(equipment);
	}
	else
		FatalError("EquipmentManager::Body not found for player %d", index);
	equipment = m_equipment[0].Find(owned["Engine"].ToString());
	if (equipment)
	{
		equipment->m_unk4 = 0;
		list->Add(equipment);
	}
	else
		FatalError("EquipmentManager::Engine not found for player %d", index);
	equipment = m_equipment[0].Find(owned["Gearbox"].ToString());
	if (equipment)
	{
		equipment->m_unk4 = 0;
		list->Add(equipment);
	}
	else
		FatalError("EquipmentManager::Gearbox not found for player %d", index);
	equipment = m_equipment[0].Find(owned["Suspension"].ToString());
	if (equipment)
	{
		equipment->m_unk4 = 0;
		list->Add(equipment);
	}
	else
		FatalError("EquipmentManager::Suspension not found for player %d", index);
	equipment = m_equipment[0].Find(owned["Tires"].ToString());
	if (equipment)
	{
		equipment->m_unk4 = 0;
		list->Add(equipment);
	}
	else
		FatalError("EquipmentManager::Tires not found for player %d", index);
}

// FUNCTION: FLATOUT 0x0043c510
// name: string - registered in 0x43bc60, arguments are category, type and name of the equipment
static int AddEquipment(lua_State *L)
{
	LuaStackGuard guard(L);
	const char *category = lua_tostring(L, -3);
	const char *type = lua_tostring(L, -2);
	const char *name = lua_tostring(L, -1);
	int equipmentType = GetEquipmentType(category, type);
	Equipment *equipment = new Equipment(equipmentType);
	equipment->m_name = name;
	LuaValue table = LuaValue(L, LUA_GLOBALSINDEX)[category][type][name];
	int price = table["Price"].ToInt();
	table["Name"].ToString();
	equipment->m_price = price;
	g_playerInventory->m_equipment[0].Add(equipment);
	return 0;
}

// FUNCTION: FLATOUT 0x0043c690
// name: string - registered in 0x43bc60, gives the script a table with class and name of all parts of a player
static int GetPlayerInventory(lua_State *L)
{
	EquipmentList *list = g_playerInventory->GetEquipmentList(LuaValue(L, 1).ToInt());
	lua_newtable(L);
	int result = lua_gettop(L);

	Equipment *body = list->Find(1);
	lua_newtable(L);
	int bodyTable = lua_gettop(L);
	lua_pushstring(L, "BODY");
	lua_pushvalue(L, bodyTable);
	lua_settable(L, result);
	SetString(L, bodyTable, "Class", body->GetTypeTable());
	SetString(L, bodyTable, "Name", body->GetName());
	SetInteger(L, bodyTable, "ID", 0);

	Equipment *engine = list->Find(2);
	lua_newtable(L);
	int engineTable = lua_gettop(L);
	lua_pushstring(L, "ENGINE");
	lua_pushvalue(L, engineTable);
	lua_settable(L, result);
	SetString(L, engineTable, "Class", engine->GetTypeTable());
	SetString(L, engineTable, "Name", engine->GetName());
	SetInteger(L, engineTable, "ID", 1);

	Equipment *suspension = list->Find(4);
	lua_newtable(L);
	int suspensionTable = lua_gettop(L);
	lua_pushstring(L, "SUSPENSION");
	lua_pushvalue(L, suspensionTable);
	lua_settable(L, result);
	SetString(L, suspensionTable, "Class", suspension->GetTypeTable());
	SetString(L, suspensionTable, "Name", suspension->GetName());
	SetInteger(L, suspensionTable, "ID", 5);

	Equipment *gearbox = list->Find(3);
	lua_newtable(L);
	int gearboxTable = lua_gettop(L);
	lua_pushstring(L, "GEARBOX");
	lua_pushvalue(L, gearboxTable);
	lua_settable(L, result);
	SetString(L, gearboxTable, "Class", gearbox->GetTypeTable());
	SetString(L, gearboxTable, "Name", gearbox->GetName());
	SetInteger(L, gearboxTable, "ID", 3);

	Equipment *tires = list->Find(5);
	lua_newtable(L);
	int tiresTable = lua_gettop(L);
	lua_pushstring(L, "TIRES");
	lua_pushvalue(L, tiresTable);
	lua_settable(L, result);
	SetString(L, tiresTable, "Class", tires->GetTypeTable());
	SetString(L, tiresTable, "Name", tires->GetName());
	SetInteger(L, tiresTable, "ID", 4);

	lua_pushvalue(L, result);
	return 1;
}

// FUNCTION: FLATOUT 0x0043cb80
// name: string - registered in 0x43bc60, takes such a table and replaces all parts except the body
static int SetPlayerInventory(lua_State *L)
{
	EquipmentList *list = g_playerInventory->GetEquipmentList(LuaValue(L, 1).ToInt());
	EquipmentList *available = &g_playerInventory->m_equipment[0];
	LuaValue engine = LuaValue(L, 2)["ENGINE"];
	list->Remove(list->Find(2));
	list->Add(available->Find(engine["Name"].ToString()));
	LuaValue suspension = LuaValue(L, 2)["SUSPENSION"];
	list->Remove(list->Find(4));
	list->Add(available->Find(suspension["Name"].ToString()));
	LuaValue gearbox = LuaValue(L, 2)["GEARBOX"];
	list->Remove(list->Find(3));
	list->Add(available->Find(gearbox["Name"].ToString()));
	LuaValue tires = LuaValue(L, 2)["TIRES"];
	list->Remove(list->Find(5));
	list->Add(available->Find(tires["Name"].ToString()));
	return 0;
}
