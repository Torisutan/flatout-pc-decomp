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

// FUNCTION: FLATOUT 0x0043ce60
// name: inferred - appends the entry, only 0x43bd20 calls it
void EquipmentList::Add(Equipment *equipment)
{
	PointerArray::Add(equipment);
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
