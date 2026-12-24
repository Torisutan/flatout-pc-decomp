// A file opened through the game's file layer.
// File name: inferred (0x4eef60 opens it with a path, 0x4ef110 closes it).
#ifndef FILE_H
#define FILE_H

#include "Bfs.h"
#include "GameString.h"

enum
{
	// name: inferred - open flags beside those of Stream (Bfs.h)
	FILE_UNK8 = 0x08,			// given together with the read or write flag, no function that tests it is known
	FILE_NOT_IN_ARCHIVE = 0x80	// 0x4ef1a0 and 0x4eeff0 test it before they look into an archive
};

// INSTANCE: FLATOUT 0x004eefc0 ??1File@@QAE@XZ
// name: inferred - constructor 0x4eef60
class File
{
public:
	File();									// 0x004eef10
	File(const char *name, int flags, int unused1 = 0, int unused2 = 0);	// 0x004eef60, gives the last two to Open, which does not read them
	~File() { Close(); }

	bool Open(const char *name, int flags, int unused1 = 0, int unused2 = 0);	// 0x004eeff0
	void Close();							// 0x004ef110
	// INSTANCE: FLATOUT 0x004ef170 ?Read@File@@QAEHPAXH@Z
	int Read(void *buffer, int size) { return m_stream->Read(buffer, size); }
	// name: inferred - expanded twice in 0x4237c0
	char ReadChar()
	{
		char character;
		m_stream->Read(&character, 1);
		return character;
	}
	int Write(const void *buffer, int size) { return m_stream->Write(buffer, size); }
	int IsAtEnd() { return m_stream->IsAtEnd(); }
	// INSTANCE: FLATOUT 0x004ef180 ?GetSize@File@@QAEHXZ
	int GetSize() { return m_stream->GetSize(); }
	void ReadAll(void *buffer) { m_stream->ReadAll(buffer); }
	bool IsReadAllDone() { return m_stream->IsReadAllDone(); }
	void Seek(int offset, int origin);		// 0x004ef190
	void Seek(int position) { m_stream->Seek(position, 1); }
	void Skip(int size) { m_stream->Seek(size, 0); }	// name: inferred - expanded in 0x4c3290

	String m_name;		// +0x00
	int m_flags;			// +0x1C
	Stream *m_stream;		// +0x20
	bool m_inArchive;		// +0x24
};

// name: inferred - paths that are put in front of a name when it is not found as it is. The array ends before 0x6bdbb8, room for 10 or 11
extern char *g_searchPaths[10];	// 0x006bdb8c
extern int g_numSearchPaths;	// 0x006c0074
// name: inferred - result of the last FileExists outside of an archive
extern int g_fileFound;	// 0x006c0078
extern const char *g_foundPath;	// 0x006bda80
extern char g_fullPath[MAX_PATH];	// 0x006bda88

// name: inferred - expanded in 0x411d40: hands out the result of the last FileExists and forgets it
inline const char *GetFoundPath()
{
	const char *path = g_foundPath;
	g_foundPath = NULL;
	g_fileFound = 0;
	return path;
}

const char *GetFullPath(const char *name, int index);	// 0x004eed50
void CloseArchives();	// 0x004eeec0
bool FileExists(const char *name, int flags);	// 0x004ef1a0

#endif
