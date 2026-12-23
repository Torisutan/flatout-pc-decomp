// Named values from a text file.
// File name: string - "ConfigRegistry (%s): invalid type on line %d." 0x65ee90.
#ifndef CONFIGREGISTRY_H
#define CONFIGREGISTRY_H

#include "Array.h"
#include "VectorMath.h"

// name: string - the words "int", "float", "vec2", "vec3" and "vec4" in front of a name
enum ConfigType
{
	CONFIG_INT,
	CONFIG_FLOAT,
	CONFIG_VEC2,
	CONFIG_VEC3,
	CONFIG_VEC4
};

// name: inferred - one line of the file
struct ConfigEntry
{
	Vector2 GetVector2() const { return Vector2(m_float[0], m_float[1]); }
	Vector3 GetVector3() const { return Vector3(m_float[0], m_float[1], m_float[2]); }

	char m_name[28];	// +0x00, name: string - "Too long name (max 27 chars)"
	int m_type;			// +0x1C, ConfigType
	union
	{
		int m_int;			// +0x20
		float m_float[4];	// +0x20
	};
};

// name: string - "ConfigRegistry"
class ConfigRegistry
{
public:
	ConfigRegistry() { m_entries.Reserve(256); }	// expanded in 0x476450
	void Load(const char *fileName);			// 0x00439140
	ConfigEntry *Find(const char *name);		// 0x00439460

	Array<ConfigEntry> m_entries;	// +0x00
};

// INSTANCE: FLATOUT 0x004394d0 ?Grow@?$Array@UConfigEntry@@@@QAEXXZ

#endif
