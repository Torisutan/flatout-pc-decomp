// The storage for saved games.
// File name: inferred (the script functions 0x445c40..0x4461f0 call the object at 0x6bd91c).
#ifndef SAVEDEVICE_H
#define SAVEDEVICE_H

#include <windows.h>
#include <string.h>
#include "File.h"

enum
{
	// name: string - first part of the file names, table 0x68bddc
	SAVE_OPTIONS = 0,
	SAVE_PLAYER = 1,
	NUM_SAVE_TYPES = 2,			// name: inferred - number of entries of the tables

	MAX_SAVE_NAME = 32,			// name: inferred - 0x4a6350 copies at most 31 characters
	SAVE_BUFFER_SIZE = 0x2000	// name: inferred - both entries of the table 0x659f98
};

// name: inferred - 0x4a6350 writes 0, 0, 1, 1 and 2000 here, no other use is known
struct SaveDate
{
	unsigned char m_unk0;	// +0x00
	unsigned char m_unk1;	// +0x01
	unsigned char m_unk2;	// +0x02
	unsigned char m_unk3;	// +0x03
	int m_year;				// +0x04, 2000
};

// name: inferred - first 0x60 bytes of a saved game
struct SaveHeader
{
	int m_unk0;						// +0x00, member m_unk8 of the device, 0 and 1 are not valid
	wchar_t m_name[MAX_SAVE_NAME];	// +0x04
	SaveDate m_date;				// +0x44
	int m_unk4C[5];					// +0x4C
};

// INSTANCE: FLATOUT 0x00664064 ??_7SaveFile@@6B@
// name: inferred - a saved game that is being read or written
class SaveFile
{
public:
	SaveFile()
	{
		m_data = NULL;
		m_dataSize = 0;
	}
	virtual void Write() = 0;	// slot 0, called after the data is filled in
	virtual void Close() = 0;	// slot 1, the pointer is not used after this
	virtual ~SaveFile() {}		// slot 2, 0x004a6230

	int m_device;				// +0x04
	int m_slot;					// +0x08
	unsigned char *m_data;		// +0x0C
	int m_dataSize;				// +0x10
};

// VTABLE: FLATOUT 0x00664014
// name: inferred - a saved game on the hard disk
class DiskSaveFile : public SaveFile
{
public:
	DiskSaveFile()
	{
		m_file = NULL;
		m_device = 0;
		m_slot = 0;
	}
	virtual void Write();
	virtual void Close();
	~DiskSaveFile() { delete m_file; }

	bool Create(File *file, SaveHeader *header, int size, unsigned char *data, int dataSize, const wchar_t *name);	// 0x004a6350

	File *m_file;				// +0x14, NULL for a saved game that was read
	SaveHeader *m_header;		// +0x18
	int m_size;					// +0x1C, with the header
};

// name: inferred - a file name and its header, 0x84 bytes
struct SaveSlot
{
	bool IsUsed() const { return m_used && m_header.m_unk0 != 1; }
	void Clear()
	{
		m_used = false;
		m_fileName.clear();
	}

	bool m_used;			// +0x00
	String m_fileName;		// +0x04
	SaveHeader m_header;	// +0x20
	int m_unk80;			// +0x80
};

// name: inferred - numbers that GetSaveDeviceInfo 0x445c40 hands to the scripts, named by its table keys
struct SaveDeviceInfo
{
	int m_freeSpace;		// +0x00
	int m_requiredSpace;	// +0x04
	int m_usedSpace;		// +0x08
	int m_unkC;				// +0x0C
	int m_unk10;			// +0x10
	int m_minRecommended;	// +0x14
};

// name: inferred - filled in by slot 9 of the device, 0x4455a0 copies it for the save menu
struct SaveInfo
{
	bool m_used;					// +0x00, false for an empty slot
	int m_unk4;						// +0x04, SaveHeader::m_unk0
	wchar_t m_name[MAX_SAVE_NAME];	// +0x08
	SaveDate m_date;				// +0x48
};

// name: inferred - virtual functions named by the script function that calls them. The first argument is one of the
// two kinds of saved games, scripts always use 1
// VTABLE: FLATOUT 0x00663fc0
class SaveDevice
{
public:
	SaveDevice();	// 0x004a5db0

	virtual bool IsIdle() = 0;							// slot 0, polled after every request
	virtual void Refresh() = 0;							// slot 1
	virtual void Format() = 0;							// slot 2
	virtual unsigned int GetNumSlots(int device);		// slot 3
	virtual unsigned int GetNumUsableSlots(int device);			// slot 4
	virtual unsigned int GetNumExistingSaves(int device);	// slot 5
	virtual int GetNumFreeSlots(int device);			// slot 6
	virtual int GetDataSize(int device);				// slot 7
	virtual bool SaveExists(int device, unsigned int slot);	// slot 8
	virtual bool GetSaveInfo(int device, unsigned int slot, SaveInfo *info);	// slot 9
	virtual SaveFile *Load(int device, unsigned int slot) = 0;	// slot 10
	virtual SaveFile *Save(int device, unsigned int slot, const wchar_t *name) = 0;	// slot 11
	virtual SaveFile *SaveNew(int device, const wchar_t *name);	// slot 12
	virtual void Delete(int device, unsigned int slot) = 0;		// slot 13
	virtual void Unk38() {}								// slot 14, 0x0044b5a0
	virtual void Unk3C() {}								// slot 15, 0x0044b5a0
	virtual ~SaveDevice()								// slot 16
	{
		delete[] m_slots[SAVE_PLAYER];
		delete[] m_slots[SAVE_OPTIONS];
	}

	void ClearSlots(int device);	// 0x004a6150

	int m_lastError;		// +0x04
	int m_unk8;				// +0x08, written to the start of each saved game
	int m_state;			// +0x0C
	SaveDeviceInfo m_info;	// +0x10
	int m_numExisting[NUM_SAVE_TYPES];		// +0x28
	int m_numUsable[NUM_SAVE_TYPES];		// +0x30
	SaveSlot *m_slots[NUM_SAVE_TYPES];		// +0x38
};

extern SaveDevice *g_saveDevice;	// 0x006bd91c
extern DiskSaveFile *g_saveFile;	// 0x006bd920
// name: inferred - constant tables with one entry for each kind of saved game
extern const int g_numSaveSlots[NUM_SAVE_TYPES];	// 0x00659f90
extern const int g_saveSizes[NUM_SAVE_TYPES];		// 0x00659f98
extern const char *g_saveNames[NUM_SAVE_TYPES];		// 0x0068bddc
extern const char *g_saveDirectory;					// 0x0068bde4
extern char g_saveNumber[8];						// 0x006c540c
extern char g_saveFileName[32];						// 0x006c5414

// INSTANCE: FLATOUT 0x00664020 ??_7DiskSaveDevice@@6B@
// name: inferred - saved games as files in the folder "Savegame", vtable 0x664020
class DiskSaveDevice : public SaveDevice
{
public:
	// name: inferred - constructor, expanded in 0x4a6f30
	DiskSaveDevice()
	{
		g_saveFile = new DiskSaveFile;
		m_refreshed = false;
		CreateDirectory(g_saveDirectory, NULL);
	}

	// INSTANCE: FLATOUT 0x004800c0 ?IsIdle@DiskSaveDevice@@UAE_NXZ
	virtual bool IsIdle() { return true; }	// 0x004800c0
	virtual void Refresh();
	virtual void Format();
	virtual SaveFile *Load(int device, unsigned int slot);
	virtual SaveFile *Save(int device, unsigned int slot, const wchar_t *name);
	virtual void Delete(int device, unsigned int slot);
	virtual ~DiskSaveDevice()
	{
		delete g_saveFile;
		g_saveFile = NULL;
	}

	void FinishWrite(SaveFile *file);						// 0x004a67c0
	const char *GetFileName(int device, int slot);			// 0x004a6900
	bool ReadHeader(const char *fileName, SaveHeader *header);	// 0x004a69a0
	void FindSaves();										// 0x004a6a50
	// name: inferred - gives a file the slot with the same name, expanded in 0x4a6a50
	void AddSave(const char *fileName)
	{
		for (int device = 0; device < NUM_SAVE_TYPES; device++)
		{
			unsigned int count = GetNumSlots(device);
			for (unsigned int slot = 0; slot < count; slot++)
			{
				if (!stricmp(fileName, GetFileName(device, slot)))
				{
					SaveSlot *save = &m_slots[device][slot];
					save->m_fileName = fileName;
					ReadHeader(save->m_fileName.c_str(), &save->m_header);
					m_slots[device][slot].m_used = true;
					m_numExisting[device]++;
					return;
				}
			}
		}
	}

	unsigned char m_buffer[SAVE_BUFFER_SIZE];	// +0x40, header and data
	bool m_refreshed;							// +0x2040
};

// deleting destructors with the destructors expanded in them
// INSTANCE: FLATOUT 0x004a5e70 ??_GSaveDevice@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004a6230 ??_GSaveFile@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004a6250 ??_GDiskSaveFile@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004a6270 ??1DiskSaveFile@@UAE@XZ
// INSTANCE: FLATOUT 0x004a6420 ??_GDiskSaveDevice@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004a5eb0 ??_ESaveSlot@@QAEPAXI@Z

#endif
