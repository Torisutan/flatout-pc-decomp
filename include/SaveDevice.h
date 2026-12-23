// The storage for saved games.
// File name: inferred (the script functions 0x445c40..0x4461f0 call the object at 0x6bd91c).
#ifndef SAVEDEVICE_H
#define SAVEDEVICE_H

// name: inferred - a saved game that is being read or written
class SaveFile
{
public:
	virtual void Write() = 0;	// slot 0, called after the data is filled in
	virtual void Close() = 0;	// slot 1, the pointer is not used after this

	int m_unk4;					// +0x04
	int m_slot;					// +0x08
	unsigned char *m_data;		// +0x0C
	int m_unk10;				// +0x10, loaded and not used in 0x444450 and 0x444620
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
	bool m_used;			// +0x00, false for an empty slot
	int m_unk4;				// +0x04
	wchar_t m_name[36];		// +0x08, the length follows from the stack of 0x4455a0
};

// name: inferred - virtual functions named by the script function that calls them, the first argument is always 1
class SaveDevice
{
public:
	virtual bool IsIdle() = 0;							// slot 0, polled after every request
	virtual void Refresh() = 0;							// slot 1
	virtual void Format() = 0;							// slot 2
	virtual int GetNumSlots(int device) = 0;			// slot 3
	virtual int GetNumUsableSlots(int device) = 0;		// slot 4
	virtual unsigned int GetNumExistingSaves(int device) = 0;	// slot 5
	virtual int GetNumFreeSlots(int device) = 0;		// slot 6
	virtual void Unk1C() = 0;							// slot 7
	virtual bool SaveExists(int device, int slot) = 0;	// slot 8
	virtual bool GetSaveInfo(int device, int slot, SaveInfo *info) = 0;	// slot 9
	virtual SaveFile *Load(int device, int slot) = 0;	// slot 10
	virtual SaveFile *Save(int device, int slot, const wchar_t *name) = 0;	// slot 11
	virtual SaveFile *SaveNew(int device, const wchar_t *name) = 0;	// slot 12
	virtual void Delete(int device, int slot) = 0;		// slot 13

	int m_lastError;		// +0x04
	int m_unk8;				// +0x08
	int m_state;			// +0x0C
	SaveDeviceInfo m_info;	// +0x10
};

extern SaveDevice *g_saveDevice;	// 0x006bd91c

#endif
