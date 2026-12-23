// Equipment of the players' cars and the table of equipment types.
// File name: inferred (functions 0x43b9e0..0x43cf70 share these classes).
#ifndef INVENTORY_H
#define INVENTORY_H

#include "GameString.h"

// name: inferred - row of the table that maps the script names to the type number
struct EquipmentType
{
	int m_type;				// +0x00
	const char *m_category;	// +0x04, "Car" or "NONE"
	const char *m_name;		// +0x08, "Body", "Engine", "Gearbox", "Suspension", "Tires"
};

extern EquipmentType g_equipmentTypes[6];	// 0x0068bbe0

class Player;

int GetEquipmentType(const char *category, const char *name);	// 0x0043ba90

// name: string - "Equipment" is the script table these objects are read from, "AddEquipment" (0x43c510) creates one
// VTABLE: FLATOUT 0x0065f490
class Equipment
{
public:
	Equipment(int type);	// 0x0043ba10
	virtual ~Equipment() {}

	// path of the script table with the values: Player.Equipment.<type> or <category>.<type>.<name>
	const char *GetRootTable() const { return m_unk4 ? "Player" : g_equipmentTypes[m_type].m_category; }
	const char *GetTypeTable() const { return m_unk4 ? "Equipment" : g_equipmentTypes[m_type].m_name; }
	const char *GetName() const { return m_unk4 ? g_equipmentTypes[m_type].m_name : m_name.c_str(); }

	int m_unk4;				// +0x04
	int m_unk8;				// +0x08
	float m_unkC;			// +0x0C
	int m_type;				// +0x10
	String m_name;			// +0x14
	int m_price;			// +0x30, "Price" in the script table
};
// INSTANCE: FLATOUT 0x0043ba40 ??_GEquipment@@UAEPAXI@Z

// name: inferred - array of Equipment pointers
class EquipmentList : public PointerArray
{
public:
	EquipmentList() : PointerArray(128) {}
	~EquipmentList() { Clear(0); }

	Equipment *Find(int type) const;	// 0x0043cf70
	Equipment *Find(const char *name) const;
	void Clear(int all);
	void Add(Equipment *equipment) { PointerArray::Add(equipment); }
	void Remove(Equipment *equipment);
};

// name: inferred - lookup by script names, expanded with the same test for a null list in all 8 callers of 0x43cf70
inline Equipment *FindEquipment(EquipmentList *list, const char *category, const char *name)
{
	return list ? list->Find(GetEquipmentType(category, name)) : 0;
}

// name: script - "GetPlayerInventory" and "SetPlayerInventory" (0x43c690, 0x43cb80) read and write it.
// The error texts of 0x43c250 begin with "EquipmentManager::", which is likely the name of this class.
class PlayerInventory
{
public:
	PlayerInventory();
	~PlayerInventory();

	void RegisterScript();
	void LoadEquipment(Player *player);
	void LoadPlayerEquipment(Player *player);	// 0x0043c250
	EquipmentList *GetEquipmentList(int player) { return &m_equipment[player]; }
	const char *GetSettingsTable() const
	{
		switch (m_unk6C)
		{
		case 0:
			return "Settings";
		case 1:
			return "SettingsMedium";
		case 2:
			return "SettingsFull";
		}
		return "Settings";
	}

	EquipmentList m_equipment[9];	// +0x00
	int m_unk6C;					// +0x6C
};

extern PlayerInventory *g_playerInventory;	// 0x006c5228

#endif
