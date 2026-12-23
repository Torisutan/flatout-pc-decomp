// File name: inferred (functions 0x43b9e0..0x43cf70 in address order).
#include <string.h>
#include "Game.h"
#include "Inventory.h"
#include "Player.h"
#include "ScriptHost.h"

// name: inferred - the numbers are the indices of the table
EquipmentType g_equipmentTypes[6] =
{
	{ 0, "NONE", "NONE" },
	{ 1, "Car", "Body" },
	{ 2, "Car", "Engine" },
	{ 3, "Car", "Gearbox" },
	{ 4, "Car", "Suspension" },
	{ 5, "Car", "Tires" }
};

EquipmentManager *g_playerInventory;

static int AddEquipment(lua_State *L);
// name: script - registered in 0x43bc60
static int GetPlayerInventory(lua_State *L);
static int SetPlayerInventory(lua_State *L);

// FUNCTION: FLATOUT 0x0043ba10
// name: inferred - constructor
Equipment::Equipment(int type)
{
	m_unk4 = 0;
	m_type = type;
	m_price = 0;
	m_unk8 = 0;
	m_unkC = 1.0f;
}

// FUNCTION: FLATOUT 0x0043ba90
// name: inferred - type number for a category and a name, 0 when unknown
int GetEquipmentType(const char *category, const char *name)
{
	if (category && name)
	{
		for (int i = 0; i < 6; i++)
		{
			if (!strcmp(g_equipmentTypes[i].m_category, category) && !strcmp(g_equipmentTypes[i].m_name, name))
				return g_equipmentTypes[i].m_type;
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x0043bb40
// name: inferred - constructor of the object behind GetPlayerInventory, room for 128 entries in each of the 9 lists
EquipmentManager::EquipmentManager()
{
	m_unk6C = 0;
	RegisterScript();
}

// FUNCTION: FLATOUT 0x0043bb90
// name: inferred - destructor, list 0 holds all equipment of the scripts
EquipmentManager::~EquipmentManager()
{
	for (int i = 1; i < 9; i++)
		m_equipment[i].Clear(0);
	m_equipment[0].Clear(1);
}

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
	int top = lua_gettop(L);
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
			LuaValue owned = LuaValue(L, LUA_GLOBALSINDEX)["Players"][player->m_unk2C4 + 1];
			if (owned.IsNil())
			{
				lua_settop(L, top);
				return;
			}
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
		LuaValue owned = LuaValue(L, LUA_GLOBALSINDEX)["Players"][player->m_unk2C4 + 1];
		if (!owned.IsNil())
		{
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
	lua_settop(L, top);
}

// FUNCTION: FLATOUT 0x0043c250
// name: inferred - fills the list of a player from the script table Players and stops the game when a part does not exist
void EquipmentManager::LoadPlayerEquipment(Player *player)
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	int top = lua_gettop(L);
	int index = player->m_index;
	LuaValue owned = LuaValue(L, LUA_GLOBALSINDEX)["Players"][player->m_unk2C4 + 1];
	if (owned.IsNil())
	{
		lua_settop(L, top);
		return;
	}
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
	lua_settop(L, top);
}

// FUNCTION: FLATOUT 0x0043c510
// name: string - registered in 0x43bc60, arguments are category, type and name of the equipment
static int AddEquipment(lua_State *L)
{
	int top = lua_gettop(L);
	const char *category = lua_tostring(L, -3);
	const char *type = lua_tostring(L, -2);
	const char *name = lua_tostring(L, -1);
	Equipment *equipment = new Equipment(GetEquipmentType(category, type));
	equipment->m_name = name;
	LuaValue table = LuaValue(L, LUA_GLOBALSINDEX)[category][type][name];
	int price = table["Price"].ToInt();
	table["Name"].ToString();
	equipment->m_price = price;
	g_playerInventory->m_equipment[0].Add(equipment);
	lua_settop(L, top);
	return 0;
}

// FUNCTION: FLATOUT 0x0043c690
// name: string - registered in 0x43bc60, gives the script a table with class and name of all parts of a player
static int GetPlayerInventory(lua_State *L)
{
	EquipmentList *list = g_playerInventory->GetEquipmentList(LuaValue(L, 1).ToInt());
	lua_newtable(L);
	int result = lua_gettop(L);

	Equipment *equipment = list->Find(1);
	lua_newtable(L);
	int table = lua_gettop(L);
	lua_pushstring(L, "BODY");
	lua_pushvalue(L, table);
	lua_settable(L, result);
	SetString(L, table, "Class", equipment->GetTypeTable());
	SetString(L, table, "Name", equipment->GetName());
	SetInteger(L, table, "ID", 0);

	equipment = list->Find(2);
	lua_newtable(L);
	table = lua_gettop(L);
	lua_pushstring(L, "ENGINE");
	lua_pushvalue(L, table);
	lua_settable(L, result);
	SetString(L, table, "Class", equipment->GetTypeTable());
	SetString(L, table, "Name", equipment->GetName());
	SetInteger(L, table, "ID", 1);

	equipment = list->Find(4);
	lua_newtable(L);
	table = lua_gettop(L);
	lua_pushstring(L, "SUSPENSION");
	lua_pushvalue(L, table);
	lua_settable(L, result);
	SetString(L, table, "Class", equipment->GetTypeTable());
	SetString(L, table, "Name", equipment->GetName());
	SetInteger(L, table, "ID", 5);

	equipment = list->Find(3);
	lua_newtable(L);
	table = lua_gettop(L);
	lua_pushstring(L, "GEARBOX");
	lua_pushvalue(L, table);
	lua_settable(L, result);
	SetString(L, table, "Class", equipment->GetTypeTable());
	SetString(L, table, "Name", equipment->GetName());
	SetInteger(L, table, "ID", 3);

	equipment = list->Find(5);
	lua_newtable(L);
	table = lua_gettop(L);
	lua_pushstring(L, "TIRES");
	lua_pushvalue(L, table);
	lua_settable(L, result);
	SetString(L, table, "Class", equipment->GetTypeTable());
	SetString(L, table, "Name", equipment->GetName());
	SetInteger(L, table, "ID", 4);

	lua_pushvalue(L, result);
	return 1;
}

// FUNCTION: FLATOUT 0x0043cb80
// name: string - registered in 0x43bc60, takes such a table and replaces all parts except the body
static int SetPlayerInventory(lua_State *L)
{
	EquipmentList *list = g_playerInventory->GetEquipmentList(LuaValue(L, 1).ToInt());
	LuaValue part = LuaValue(L, 2)["ENGINE"];
	list->Remove(list->Find(2));
	list->Add(g_playerInventory->m_equipment[0].Find(part["Name"].ToString()));
	part = LuaValue(L, 2)["SUSPENSION"];
	list->Remove(list->Find(4));
	list->Add(g_playerInventory->m_equipment[0].Find(part["Name"].ToString()));
	part = LuaValue(L, 2)["GEARBOX"];
	list->Remove(list->Find(3));
	list->Add(g_playerInventory->m_equipment[0].Find(part["Name"].ToString()));
	part = LuaValue(L, 2)["TIRES"];
	list->Remove(list->Find(5));
	list->Add(g_playerInventory->m_equipment[0].Find(part["Name"].ToString()));
	return 0;
}

// FUNCTION: FLATOUT 0x0043ce10
// name: inferred - deletes the entries that belong to the list, or all, and empties it
void EquipmentList::Clear(int all)
{
	for (void **item = m_begin; item != m_end; item++)
	{
		Equipment *equipment = (Equipment *)*item;
		if (all || equipment->m_unk4)
			delete equipment;
	}
	m_end = m_begin;
}

// FUNCTION: FLATOUT 0x0043ce90
// name: inferred - takes the entry out of the list without deleting it
void EquipmentList::Remove(Equipment *equipment)
{
	void **item;
	for (item = m_begin; item != m_end; item++)
	{
		if (*item == equipment)
			break;
	}
	if (item != m_end)
		Erase(item);
}

// FUNCTION: FLATOUT 0x0043cee0
// name: inferred - first entry with the given name
Equipment *EquipmentList::Find(const char *name) const
{
	if (name)
	{
		for (void **item = m_begin; item != m_end; item++)
		{
			if (!strcmp(name, ((Equipment *)*item)->GetName()))
				return (Equipment *)*item;
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x0043cf70
// name: inferred - first entry of the given type
Equipment *EquipmentList::Find(int type) const
{
	for (void **item = m_begin; item != m_end; item++)
	{
		Equipment *equipment = (Equipment *)*item;
		if (equipment && equipment->m_type == type)
			return equipment;
	}
	return 0;
}
