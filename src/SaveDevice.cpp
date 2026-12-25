// Saved games as files on the hard disk.
// File name: inferred (functions 0x4a5db0..0x4a6a50 in address order).
#include "SaveDevice.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

const int g_numSaveSlots[NUM_SAVE_TYPES] = { 1, 7 };
const int g_saveSizes[NUM_SAVE_TYPES] = { SAVE_BUFFER_SIZE, SAVE_BUFFER_SIZE };
const char *g_saveNames[NUM_SAVE_TYPES] = { "options", "player" };
const char *g_saveDirectory = "Savegame";
DiskSaveFile *g_saveFile;
char g_saveNumber[8];
char g_saveFileName[32];

// FUNCTION: FLATOUT 0x004a5db0
// name: inferred - constructor, writes the vtable 0x663fc0
SaveDevice::SaveDevice()
{
	m_slots[SAVE_OPTIONS] = new SaveSlot[1];
	m_slots[SAVE_PLAYER] = new SaveSlot[7];
	ClearSlots(SAVE_OPTIONS);
	ClearSlots(SAVE_PLAYER);
	memset(&m_info, 0, sizeof(m_info));
	m_lastError = 0;
	m_state = 3;
	m_unk8 = 0x90;
}

// FUNCTION: FLATOUT 0x004a5f70
// name: inferred - number of saved games of one kind, slot 3
unsigned int SaveDevice::GetNumSlots(int device)
{
	return g_numSaveSlots[device];
}

// FUNCTION: FLATOUT 0x004a5f80
// name: inferred - counts the slots for which SaveExists is true
unsigned int SaveDevice::GetNumExistingSaves(int device)
{
	unsigned int count = 0;
	for (unsigned int i = 0; i < GetNumSlots(device); i++)
	{
		if (SaveExists(device, i))
			count++;
	}
	return count;
}

// FUNCTION: FLATOUT 0x004a5fc0
// name: inferred - slot 4, the scripts call the number usable slots
unsigned int SaveDevice::GetNumUsableSlots(int device)
{
	return m_numUsable[device];
}

// FUNCTION: FLATOUT 0x004a5fd0
// name: inferred - slot 6, usable slots without the existing saves
int SaveDevice::GetNumFreeSlots(int device)
{
	return GetNumUsableSlots(device) - GetNumExistingSaves(device);
}

// FUNCTION: FLATOUT 0x004a6000
// name: inferred - size of a saved game without its header
int SaveDevice::GetDataSize(int device)
{
	return g_saveSizes[device] - sizeof(SaveHeader);
}

// FUNCTION: FLATOUT 0x004a6020
// name: inferred - slot 8, true for a slot with a file
bool SaveDevice::SaveExists(int device, unsigned int slot)
{
	if (slot < GetNumSlots(device))
	{
		return m_slots[device][slot].IsUsed();
	}
	return false;
}

// FUNCTION: FLATOUT 0x004a6070
// name: inferred - copies name and date of a saved game
bool SaveDevice::GetSaveInfo(int device, unsigned int slot, SaveInfo *info)
{
	if (slot < GetNumSlots(device) && SaveExists(device, slot))
	{
		SaveHeader *header = &m_slots[device][slot].m_header;
		info->m_used = header->m_unk0 != 0;
		info->m_date = header->m_date;
		info->m_unk4 = header->m_unk0;
		int i;
		for (i = 0; i < MAX_SAVE_NAME - 1 && header->m_name[i]; i++)
			info->m_name[i] = header->m_name[i];
		info->m_name[i] = 0;
		return true;
	}
	return false;
}

// FUNCTION: FLATOUT 0x004a6100
// name: inferred - saves to the first slot without a file
SaveFile *SaveDevice::SaveNew(int device, const wchar_t *name)
{
	int count = GetNumSlots(device);
	for (int i = 0; i < count; i++)
	{
		if (!SaveExists(device, i))
			return Save(device, i, name);
	}
	m_lastError = 3;
	return NULL;
}

// FUNCTION: FLATOUT 0x004a6150
// name: inferred - forgets the files of one kind
void SaveDevice::ClearSlots(int device)
{
	m_numExisting[device] = 0;
	m_numUsable[device] = 0;
	int count = g_numSaveSlots[device];
	for (int i = 0; i < count; i++)
		m_slots[device][i].Clear();
}

// FUNCTION: FLATOUT 0x004a62c0
// name: inferred - writes the buffer and closes the file
void DiskSaveFile::Write()
{
	if (m_file && m_header)
	{
		m_file->Write(m_header, m_size);
		m_file->Close();
		delete m_file;
		m_file = NULL;
		((DiskSaveDevice *)g_saveDevice)->FinishWrite(this);
	}
	else
		g_saveDevice->m_lastError = 6;
}

// FUNCTION: FLATOUT 0x004a6340
// name: inferred - forgets the buffer, which belongs to the device
void DiskSaveFile::Close()
{
	m_data = NULL;
	m_dataSize = 0;
	m_header = NULL;
	m_size = 0;
}

// FUNCTION: FLATOUT 0x004a6350
// name: inferred - takes over the file and fills in the header
bool DiskSaveFile::Create(File *file, SaveHeader *header, int size, unsigned char *data, int dataSize, const wchar_t *name)
{
	delete m_file;
	m_file = file;
	m_data = data;
	m_dataSize = dataSize;
	m_header = header;
	m_size = size;
	memset(header, 0, size);
	header->m_unk0 = g_saveDevice->m_unk8;
	int length = wcslen(name);
	if (length > MAX_SAVE_NAME - 1)
		length = MAX_SAVE_NAME - 1;
	for (int i = 0; i < length; i++)
		header->m_name[i] = name[i];
	header->m_name[length] = 0;
	header->m_date.m_unk0 = 0;
	header->m_date.m_unk1 = 0;
	header->m_date.m_unk2 = 1;
	header->m_date.m_unk3 = 1;
	header->m_date.m_year = 2000;
	return true;
}

// FUNCTION: FLATOUT 0x004a6480
// name: inferred - slot 1, looks for the files when that was not done yet
void DiskSaveDevice::Refresh()
{
	if (!m_refreshed)
	{
		m_state = 0;
		m_info.m_freeSpace = 999999;
		m_info.m_requiredSpace = 0;
		m_info.m_unkC = 0;
		m_info.m_unk10 = 0;
		m_info.m_minRecommended = 0;
		FindSaves();
		m_numUsable[SAVE_OPTIONS] = GetNumSlots(SAVE_OPTIONS);
		m_numUsable[SAVE_PLAYER] = GetNumSlots(SAVE_PLAYER);
		m_state = GetNumUsableSlots(SAVE_PLAYER) < 1 ? 2 : 0;
		m_refreshed = true;
		m_lastError = 0;
	}
}

// FUNCTION: FLATOUT 0x004a64f0
// name: inferred - slot 2, nothing to do on a hard disk
void DiskSaveDevice::Format()
{
	m_lastError = 0;
}

// FUNCTION: FLATOUT 0x004a6500
// name: inferred - slot 10, reads a file into the buffer
SaveFile *DiskSaveDevice::Load(int device, unsigned int slot)
{
	if (slot >= GetNumSlots(device))
	{
		m_lastError = 1;
		return NULL;
	}
	if (m_slots[device][slot].m_used)
	{
		String path = g_saveDirectory;
		path += "/";
		path += m_slots[device][slot].m_fileName;
		int dataSize = GetDataSize(device);
		int size = dataSize + sizeof(SaveHeader);
		File file;
		file.Open(path.c_str(), STREAM_READ | FILE_UNK8 | FILE_NOT_IN_ARCHIVE);
		int fileSize = file.GetSize();
		if (fileSize != size)
		{
			file.Close();
			m_lastError = 1;
			return NULL;
		}
		file.Read(m_buffer, fileSize);
		file.Close();
		DiskSaveFile *saveFile = g_saveFile;
		saveFile->m_file = NULL;
		saveFile->m_device = device;
		saveFile->m_slot = slot;
		saveFile->m_header = (SaveHeader *)m_buffer;
		saveFile->m_size = dataSize + sizeof(SaveHeader);
		saveFile->m_data = m_buffer + sizeof(SaveHeader);
		saveFile->m_dataSize = dataSize;
		return saveFile;
	}
	m_lastError = 1;
	return NULL;
}

// FUNCTION: FLATOUT 0x004a6680
// name: inferred - slot 11, opens a file, SaveFile::Write writes the data
SaveFile *DiskSaveDevice::Save(int device, unsigned int slot, const wchar_t *name)
{
	if (m_state != 0)
	{
		m_lastError = 2;
		return NULL;
	}
	if (slot >= GetNumSlots(device))
	{
		m_lastError = 3;
		return NULL;
	}
	String path = g_saveDirectory;
	path += "/";
	path += GetFileName(device, slot);
	DiskSaveFile *saveFile = g_saveFile;
	saveFile->m_file = NULL;
	saveFile->m_device = device;
	saveFile->m_slot = slot;
	File *file = new File(path.c_str(), STREAM_WRITE | FILE_UNK8);
	saveFile->Create(file, (SaveHeader *)m_buffer, g_saveSizes[device], m_buffer + sizeof(SaveHeader), GetDataSize(device), name);
	m_lastError = 0;
	return saveFile;
}

// FUNCTION: FLATOUT 0x004a67c0
// name: inferred - looks at the files again and checks the one that was written
void DiskSaveDevice::FinishWrite(SaveFile *file)
{
	m_refreshed = false;
	Refresh();
	SaveSlot *save = &m_slots[file->m_device][file->m_slot];
	if (save->m_used && (unsigned int)save->m_header.m_unk0 > 0)
		m_lastError = 0;
	else
		m_lastError = 5;
}

// FUNCTION: FLATOUT 0x004a6800
// name: inferred - slot 13, deletes a file
void DiskSaveDevice::Delete(int device, unsigned int slot)
{
	if (slot < GetNumSlots(device) && m_slots[device][slot].m_used)
	{
		String path = g_saveDirectory;
		path += "/";
		path += GetFileName(device, slot);
		if (DeleteFile(path.c_str()))
		{
			m_refreshed = false;
			Refresh();
			m_lastError = 0;
			return;
		}
	}
	m_lastError = 1;
}

// FUNCTION: FLATOUT 0x004a6900
// name: inferred - "options.sav" or "player001.sav"
const char *DiskSaveDevice::GetFileName(int device, int slot)
{
	strcpy(g_saveFileName, g_saveNames[device]);
	if (GetNumSlots(device) > 1)
	{
		sprintf(g_saveNumber, "%03d", slot + 1);
		strcat(g_saveFileName, g_saveNumber);
	}
	strcat(g_saveFileName, ".sav");
	return g_saveFileName;
}

// FUNCTION: FLATOUT 0x004a69a0
// name: inferred - reads the first 0x60 bytes of a file
bool DiskSaveDevice::ReadHeader(const char *fileName, SaveHeader *header)
{
	char path[256];
	sprintf(path, "%s/%s", g_saveDirectory, fileName);
	header->m_unk0 = 0;
	File file;
	file.Open(path, STREAM_READ | FILE_UNK8 | FILE_NOT_IN_ARCHIVE);
	file.Read(header, sizeof(SaveHeader));
	file.Close();
	return true;
}

// FUNCTION: FLATOUT 0x004a6a50
// name: inferred - goes through the files "*.sav" of the folder
void DiskSaveDevice::FindSaves()
{
	ClearSlots(SAVE_OPTIONS);
	ClearSlots(SAVE_PLAYER);
	String pattern = g_saveDirectory;
	pattern += "/";
	pattern += "*.sav";
	WIN32_FIND_DATA data;
	HANDLE find = FindFirstFile(pattern.c_str(), &data);
	if (find == INVALID_HANDLE_VALUE)
	{
		m_lastError = 0;
		return;
	}
	do
	{
		// the slot with the same name gets the file
		bool found = false;
		for (int device = 0; device < NUM_SAVE_TYPES; device++)
		{
			unsigned int count = GetNumSlots(device);
			for (unsigned int slot = 0; slot < count; slot++)
			{
				if (!stricmp(data.cFileName, GetFileName(device, slot)))
				{
					m_slots[device][slot].m_fileName = data.cFileName;
					ReadHeader(m_slots[device][slot].m_fileName.c_str(), &m_slots[device][slot].m_header);
					m_slots[device][slot].m_used = true;
					m_numExisting[device]++;
					found = true;
					break;
				}
			}
			if (found)
				break;
		}
	}
	while (FindNextFile(find, &data));
	FindClose(find);
	m_lastError = 0;
}
