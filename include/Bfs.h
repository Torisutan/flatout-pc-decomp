// Read streams and the BFS archives that hold the game data.
// File name: inferred (functions 0x4f9510..0x4fab40 and 0x4fee20..0x4ff930 share these classes).
#ifndef BFS_H
#define BFS_H

#include <windows.h>
#include "Array.h"
#include "Memory.h"

// name: sdk - zlib.h 1.1.4; the exe passes "1.1.4" and 0x38 to inflateInit_
struct internal_state;
typedef void *(*alloc_func)(void *opaque, unsigned int items, unsigned int size);
typedef void (*free_func)(void *opaque, void *address);
struct z_stream
{
	unsigned char *next_in;		// +0x00
	unsigned int avail_in;		// +0x04
	unsigned long total_in;		// +0x08
	unsigned char *next_out;	// +0x0C
	unsigned int avail_out;		// +0x10
	unsigned long total_out;	// +0x14
	char *msg;					// +0x18
	internal_state *state;		// +0x1C
	alloc_func zalloc;			// +0x20
	free_func zfree;			// +0x24
	void *opaque;				// +0x28
	int data_type;				// +0x2C
	unsigned long adler;		// +0x30
	unsigned long reserved;		// +0x34
};
#define ZLIB_VERSION "1.1.4"
#define Z_OK 0
#define Z_STREAM_END 1
#define Z_PARTIAL_FLUSH 1
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, sizeof(z_stream))
extern "C"
{
	int inflateInit_(z_stream *strm, const char *version, int stream_size);	// 0x00522bda
	int inflate(z_stream *strm, int flush);	// 0x00522bf5
	int inflateEnd(z_stream *strm);	// 0x00522a0b
}

// name: inferred - called when it is set, before every blocking read and when one fails
typedef void (*ReadCallback)();
extern ReadCallback g_readCallback;	// 0x006c0084
extern ReadCallback g_readErrorCallback;	// 0x006c0088

void DecryptBlock(unsigned int *data, const unsigned int *key, unsigned int count);	// 0x005033a0

enum
{
	// name: inferred - bits of Stream::m_flags
	STREAM_READ = 0x01,			// GENERIC_READ in 0x4fa740
	STREAM_WRITE = 0x02,		// GENERIC_WRITE in 0x4fa740
	STREAM_ENCRYPTED = 0x10,	// decrypts every page in 0x4fa8f0
	STREAM_CRC = 0x20,			// updates m_crc in 0x4fa8f0
	STREAM_SHORT_READ = 0x40,	// Read returns less at the end of the file
	STREAM_NO_SEEK_READ = 0x100,	// Seek does not read the pages between

	STREAM_BUFFER_SIZE = 0x4000,
	STREAM_BUFFER_SHIFT = 14
};

// INSTANCE: FLATOUT 0x004fa630 ??_GStream@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00667354
// name: inferred - buffered file, also the base of the archive streams
class Stream
{
public:
	Stream();
	virtual ~Stream()
	{
		if (m_file)
		{
			CloseHandle(m_file);
			m_file = NULL;
		}
	}
	virtual int Read(void *buffer, int size);
	virtual int Write(const void *buffer, int size);
	virtual void Open(const char *name, int flags);
	virtual void Close();
	virtual void Seek(int offset, int origin);
	virtual int IsAtEnd();
	virtual int GetSize();
	virtual int GetPosition();
	virtual void ReadAll(void *buffer);
	virtual void CancelReadAll() {}
	virtual bool IsReadAllDone() { return true; }
	virtual void Reset();
	virtual void SetFilePosition(int position);
	virtual int ReadPage(int page);

	char m_buffer[STREAM_BUFFER_SIZE];	// +0x0004
	int m_bufferPage;					// +0x4004
	int m_position;						// +0x4008
	int m_filePosition;					// +0x400C
	int m_size;							// +0x4010
	HANDLE m_file;						// +0x4014
	int m_flags;						// +0x4018
	const unsigned int *m_key;			// +0x401C
	unsigned int m_crc;					// +0x4020
};

// name: inferred - directory entry of an archive, the name follows without a final zero, then the offsets of the copies
struct BfsEntry
{
	unsigned int GetNearestOffset(unsigned int position);

	unsigned char m_flags;				// +0x00
	unsigned char m_numCopies;			// +0x01
	unsigned short m_unk02;				// +0x02
	unsigned int m_offset;				// +0x04
	unsigned int m_size;				// +0x08
	unsigned int m_packedSize;			// +0x0C
	unsigned int m_unk10;				// +0x10
	unsigned short m_nameLength;		// +0x14
	char m_name[2];						// +0x16
};

// name: inferred - first 16 bytes of an archive, read in 0x4ff6b0
struct BfsHeader
{
	unsigned int m_id;					// +0x0
	unsigned int m_unk4;				// +0x4
	unsigned int m_directorySize;		// +0x8, the top bit says that the directory is encrypted
	unsigned int m_numEntries;			// +0xC
};

// name: string - "BFS archive <%s> has invalid id"
class BfsArchive
{
public:
	BfsArchive(const char *name);
	~BfsArchive()
	{
		CloseHandle(m_file);
		delete[] m_directory;
	}
	BfsEntry *FindEntry(const char *name);

	HANDLE m_file;						// +0x000
	unsigned int m_size;				// +0x004
	char m_name[512];					// +0x008
	char *m_directory;					// +0x208
	unsigned int m_directorySize;		// +0x20C
	unsigned int m_numEntries;			// +0x210
	unsigned int *m_entryOffsets;		// +0x214
	unsigned int *m_hashTable;			// +0x218
	unsigned int m_base;				// +0x21C
};

// name: inferred - block of the memory zlib allocates, see 0x4ff4f0
struct ZlibBlock
{
	ZlibBlock(unsigned int offset, unsigned int size) : m_offset(offset), m_size(size) {}

	unsigned int m_offset;				// +0x0
	unsigned int m_size;				// +0x4
};

enum
{
	// name: inferred - values of BfsStream::m_readState
	BFS_READ_NONE = 0,
	BFS_READ_QUEUED = 1,
	BFS_READ_DONE = 2,
	BFS_READ_CANCELLED = 3,

	BFS_MAX_STREAMS = 2,
	BFS_HASH_SIZE = 997,
	BFS_ZLIB_MEMORY = 0x10000
};

// INSTANCE: FLATOUT 0x004fef00 ??_GBfsStream@@UAEPAXI@Z
// VTABLE: FLATOUT 0x006676fc
// name: inferred - file inside an archive
class BfsStream : public Stream
{
public:
	BfsStream();
	~BfsStream();
	virtual int Read(void *buffer, int size);
	virtual int Write(const void *buffer, int size) { return 0; }
	virtual void Close();
	virtual void Seek(int offset, int origin);
	virtual void ReadAll(void *buffer);
	virtual void CancelReadAll();
	virtual bool IsReadAllDone();
	virtual void Reset();

	void Open(BfsArchive *archive, BfsEntry *entry, int flags);
	void FillBuffer();
	void *AllocateZlib(unsigned int size);
	void FreeZlib(void *memory);

	BfsArchive *m_archive;				// +0x4024
	BfsEntry *m_entry;					// +0x4028
	int m_bufferLeft;					// +0x402C
	int m_bufferPosition;				// +0x4030
	z_stream m_zlib;					// +0x4034
	int m_unk406C;						// +0x406C
	bool m_packed;						// +0x4070
	int m_packedSize;					// +0x4074
	unsigned int m_offset;				// +0x4078
	int m_readState;					// +0x407C
	char *m_zlibMemory;					// +0x4080
	unsigned int m_zlibUsed;			// +0x4084
	Array<ZlibBlock> m_zlibBlocks;		// +0x4088
};

// name: inferred - one page of an archive and where it is in memory
struct BfsPage
{
	BfsArchive *m_archive;				// +0x0
	unsigned int m_page;				// +0x4
	char *m_data;						// +0x8
};

// name: inferred - page to read ahead after another one, set in 0x4f9830
struct BfsReadAhead
{
	BfsReadAhead() : m_afterArchive(NULL), m_wait(false) {}
	void CancelIfSame();	// 0x004f9510

	BfsArchive *m_afterArchive;			// +0x00
	unsigned int m_afterPage;			// +0x04
	BfsArchive *m_archive;				// +0x08
	unsigned int m_page;				// +0x0C
	bool m_wait;						// +0x10
};

// name: inferred - a whole file read in the background
struct BfsRequest
{
	BfsRequest(BfsStream *stream, BfsArchive *archive, unsigned int offset, unsigned int size, void *buffer)
		: m_state(0), m_stream(stream), m_archive(archive), m_offset(offset), m_size(size), m_buffer(buffer) {}

	int m_state;						// +0x00
	BfsStream *m_stream;				// +0x04
	BfsArchive *m_archive;				// +0x08
	unsigned int m_offset;				// +0x0C
	unsigned int m_size;				// +0x10
	void *m_buffer;						// +0x14
};

// name: inferred - result of BfsManager::FindFile
struct BfsFile
{
	BfsArchive *m_archive;				// +0x0
	BfsEntry *m_entry;					// +0x4
};

// name: string - "BfsManager: exceeded the limit of open files."
class BfsManager
{
public:
	BfsManager();
	~BfsManager();
	void AddArchive(const char *name);
	BfsStream *Open(const char *name, int flags);
	void ReadAhead(const char *name, int enable);
	bool FindFile(const char *name, BfsFile &file);
	void Read(BfsArchive *archive, void *buffer, unsigned int offset, unsigned int size);
	void LoadPage(BfsArchive *archive, unsigned int page);
	void AddRequest(BfsStream *stream, unsigned int size, void *buffer, unsigned int offset);
	void UpdateRequests();
	void RemoveRequest(BfsStream *stream);
	bool StartRead(BfsArchive *archive, void *buffer, unsigned int offset, unsigned int size);
	void WaitForRead();
	bool IsReadDone();
	char *GetData(BfsArchive *archive, unsigned int offset, unsigned int *available);

	Array<BfsArchive *> m_archives;		// +0x00
	int m_numOpen;						// +0x0C
	BfsStream *m_streams[BFS_MAX_STREAMS];	// +0x10
	unsigned int m_pageSize;			// +0x18
	unsigned int m_pageShift;			// +0x1C
	unsigned int m_pageMask;			// +0x20
	BfsPage m_page;						// +0x24
	BfsPage m_nextPage;					// +0x30
	char *m_memory;						// +0x3C
	BfsReadAhead m_readAhead;			// +0x40
	Array<BfsRequest> m_requests;		// +0x54
	bool m_readPending;					// +0x60
	HANDLE m_readFile;					// +0x64
	OVERLAPPED m_overlapped;			// +0x68
	unsigned int m_readSize;			// +0x7C
};

extern BfsManager *g_bfsManager;	// 0x006c00a0

// name: inferred - expanded in the loops of 0x462460 and 0x465910 that wait for the archives
inline bool HasBfsRequests()
{
	return g_bfsManager && g_bfsManager->m_requests.GetCount();
}
// name: inferred - set on Windows NT 5 and later, the archives are then read with overlapped calls
extern BOOL g_useOverlapped;	// 0x006c00a4
// name: inferred - decrypts the directory of an archive
extern const unsigned int g_directoryKey[4];	// 0x006948e0

Stream *OpenStream(const char *name, int flags);	// 0x004fa6a0
void OpenBfsArchive(const char *name);	// 0x004eee50
extern char g_path[512];	// 0x006bf150, name of the file that 0x4ff890 looks for
int NormalizePath(char *destination, const char *source, int backslashes);	// 0x004eeda0

#endif
