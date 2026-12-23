// Named values from a text file.
// File name: string (see ConfigRegistry.h).
#include <malloc.h>
#include <stdlib.h>
#include <string.h>
#include "ConfigRegistry.h"
#include "File.h"

// FUNCTION: FLATOUT 0x00439100
// name: inferred - copies the next word and moves the position behind it
void ReadWord(const char **position, char *word)
{
	const char *text = *position;
	while (*text == ' ' || *text == '\t')
		text++;
	int length = 0;
	while (*text && *text != ' ' && *text != '\t')
		word[length++] = *text++;
	word[length] = 0;
	*position = text;
}

// FUNCTION: FLATOUT 0x00439140
// name: inferred - reads lines of the form "type name value"
void ConfigRegistry::Load(const char *fileName)
{
	m_entries.Clear();
	File file(fileName, STREAM_READ | FILE_UNK8);
	int size = file.m_stream->GetSize();
	char *text = (char *)_alloca(size);
	int position = 0;
	file.Read(text, size);
	file.Close();
	for (int line = 1; ; line++)
	{
		char buffer[512];
		int length = 0;
		bool complete = false;
		while (position < size && length < 511)
		{
			char c = text[position++];
			if (c == '\r')
			{
				buffer[length] = 0;
				complete = true;
				break;
			}
			buffer[length++] = c;
		}
		if (!complete)
			break;
		if (!buffer[0] || buffer[0] == ' ' || buffer[0] == '\t')
			continue;

		const char *next = buffer;
		char word[128];
		ReadWord(&next, word);
		int type = CONFIG_INT;
		if (!strcmp(word, "int"))
			type = CONFIG_INT;
		else if (!strcmp(word, "float"))
			type = CONFIG_FLOAT;
		else if (!strcmp(word, "vec2"))
			type = CONFIG_VEC2;
		else if (!strcmp(word, "vec3"))
			type = CONFIG_VEC3;
		else if (!strcmp(word, "vec4"))
			type = CONFIG_VEC4;
		else
			FatalError("ConfigRegistry (%s): invalid type on line %d.", fileName, line);

		ConfigEntry entry;
		entry.m_type = type;
		ReadWord(&next, word);
		if (strlen(word) > 27)
			FatalError("ConfigRegistry (%s): Too long name (max 27 chars) on line %d.", fileName, line);
		strcpy(entry.m_name, word);
		entry.m_float[0] = 0.0f;
		entry.m_float[1] = 0.0f;
		entry.m_float[2] = 0.0f;
		entry.m_float[3] = 0.0f;
		switch (type)
		{
		case CONFIG_INT:
			ReadWord(&next, word);
			entry.m_int = atoi(word);
			break;
		case CONFIG_FLOAT:
			ReadWord(&next, word);
			entry.m_float[0] = (float)atof(word);
			break;
		case CONFIG_VEC2:
			ReadWord(&next, word);
			entry.m_float[0] = (float)atof(word);
			ReadWord(&next, word);
			entry.m_float[1] = (float)atof(word);
			break;
		case CONFIG_VEC3:
			ReadWord(&next, word);
			entry.m_float[0] = (float)atof(word);
			ReadWord(&next, word);
			entry.m_float[1] = (float)atof(word);
			ReadWord(&next, word);
			entry.m_float[2] = (float)atof(word);
			break;
		case CONFIG_VEC4:
			ReadWord(&next, word);
			entry.m_float[0] = (float)atof(word);
			ReadWord(&next, word);
			entry.m_float[1] = (float)atof(word);
			ReadWord(&next, word);
			entry.m_float[2] = (float)atof(word);
			ReadWord(&next, word);
			entry.m_float[3] = (float)atof(word);
			break;
		}
		m_entries.Add(entry);
	}
}

// FUNCTION: FLATOUT 0x00439460
// name: inferred - entry with this name or NULL
ConfigEntry *ConfigRegistry::Find(const char *name)
{
	int count = m_entries.GetCount();
	ConfigEntry *entry = m_entries.m_begin;
	for (int i = 0; i < count; i++)
	{
		if (!strcmp(name, entry->m_name))
			return entry;
		entry++;
	}
	return NULL;
}
