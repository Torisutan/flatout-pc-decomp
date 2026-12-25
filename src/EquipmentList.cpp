// File name: inferred (functions 0x43ce10..0x43cf70 in address order, behind the script functions 0x43bc60..0x43cb80 of InventoryScript.cpp).
#include <string.h>
#include "Inventory.h"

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
