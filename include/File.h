// A file opened through the game's file layer.
// File name: inferred (0x4eef60 opens it with a path, 0x4ef110 closes it).
#ifndef FILE_H
#define FILE_H

#include "Bfs.h"
#include <string>

enum
{
	// name: inferred - bit of the open flags that 0x4ef1a0 tests before it looks into an archive
	FILE_NOT_IN_ARCHIVE = 0x80
};

// name: inferred - constructor 0x4eef60
class File
{
public:
	int Read(void *buffer, int size) { return m_stream->Read(buffer, size); }
	void Seek(int position) { m_stream->Seek(position, 1); }

	std::string m_name;		// +0x00
	int m_flags;			// +0x1C
	Stream *m_stream;	// +0x20
	bool m_inArchive;		// +0x24
};

// name: inferred - paths that are put in front of a name when it is not found as it is. The array ends before 0x6bdbb8, room for 10 or 11
extern char *g_searchPaths[10];	// 0x006bdb8c
extern int g_numSearchPaths;	// 0x006c0074
// name: inferred - result of the last FileExists outside of an archive
extern int g_fileFound;	// 0x006c0078
extern const char *g_foundPath;	// 0x006bda80
extern char g_fullPath[MAX_PATH];	// 0x006bda88

const char *GetFullPath(const char *name, int index);	// 0x004eed50
void CloseArchives();	// 0x004eeec0
bool FileExists(const char *name, int flags);	// 0x004ef1a0

#endif
