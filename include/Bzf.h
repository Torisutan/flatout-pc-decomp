// BZF archives: an older kind of archive that takes the place of a folder, "folder.bzf" holds the files of "folder".
// File name: inferred (functions 0x4f9ee0..0x4fa480 and 0x4ff980..0x4ffdf0 share these classes, "BZF" is the word in their error texts).
#ifndef BZF_H
#define BZF_H

#include "Bfs.h"

// name: inferred - directory entry in memory, 0x4f9ee0 fills it from the packed form in the file
struct BzfEntry
{
	int m_offset;						// +0x00
	int m_size;							// +0x04
	int m_packedSize;					// +0x08
	int m_unk0C;						// +0x0C
	int m_unk10;						// +0x10, a signed byte in the file
	char *m_name;						// +0x14
	int m_unk18;						// +0x18, set to 0
};

// name: inferred - first 16 bytes of an archive, checked in 0x4f9ee0
struct BzfHeader
{
	int m_id;							// +0x0
	int m_version;						// +0x4
	int m_directorySize;				// +0x8, with this header
	int m_numEntries;					// +0xC
};

enum
{
	// name: inferred - values 0x4f9ee0 compares with
	BZF_ID = 0x32667a62,				// "bzf2"
	BZF_VERSION = 0x20021011,
	BZF_ENTRY_SIZE = 19					// an entry in the file without its name: a byte, four ints, the length of the name
};

class BzfArchive;
// name: inferred - the archive whose last stream was closed most recently, its file stays open until another one takes its place
extern BzfArchive *g_lastBzfArchive;	// 0x006c00a8

// name: string - "BZF archive<%s> has invalid id"
class BzfArchive
{
public:
	BzfArchive(const char *name);
	// name: inferred - expanded in 0x4fa1c0
	~BzfArchive()
	{
		CloseFile();
		if (g_lastBzfArchive == this)
			g_lastBzfArchive = NULL;
		delete[] m_entries;
		delete[] m_names;
		delete[] m_name;
	}
	BzfEntry *FindEntry(const char *name);
	// name: inferred - expanded in 0x4fa1c0 and 0x4ffb40
	void CloseFile()
	{
		if (m_file)
			CloseHandle(m_file);
		m_file = NULL;
	}

	HANDLE m_file;						// +0x00
	int m_filePosition;					// +0x04
	BzfEntry *m_entries;				// +0x08
	int m_numEntries;					// +0x0C
	int m_numOpen;						// +0x10
	char *m_names;						// +0x14
	char *m_name;						// +0x18
};

// INSTANCE: FLATOUT 0x004ffab0 ??_GBzfStream@@UAEPAXI@Z
// VTABLE: FLATOUT 0x0066783c
// name: inferred - file inside a BZF archive ("BZF codec" in the text of Write)
class BzfStream : public Stream
{
public:
	BzfStream(BzfArchive *archive, BzfEntry *entry, int flags);
	virtual ~BzfStream() { Close(); }
	virtual int Read(void *buffer, int size);
	virtual int Write(const void *buffer, int size);
	virtual void Close();
	virtual void Seek(int offset, int origin);
	virtual void Reset();

	int ReadInput();
	void FillBuffer();

	char m_output[STREAM_BUFFER_SIZE];	// +0x4024
	int m_inputPosition;				// +0x8024
	int m_outputPosition;				// +0x8028
	int m_outputLeft;					// +0x802C
	z_stream m_zlib;					// +0x8030
	int m_unk8068;						// +0x8068
	int m_packedSize;					// +0x806C
	BzfArchive *m_archive;				// +0x8070
	BzfEntry *m_entry;					// +0x8074
};

extern Array<BzfArchive *> g_bzfArchives;	// 0x006c48f4
// name: inferred - decrypts the directory of an archive
extern const unsigned int g_bzfDirectoryKey[4];	// 0x00694680

void CloseBzfArchives();	// 0x004fa1c0
BzfArchive *GetBzfArchive(const char *name);	// 0x004fa240
bool IsInBzfArchive(const char *name);	// 0x004fa330
Stream *OpenBzfStream(const char *name, int flags);	// 0x004fa480

#endif
