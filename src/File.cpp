// File name: inferred (functions 0x4eed50..0x4ef1a0).
#include "File.h"
#include "Bzf.h"
#include <ctype.h>
#include <string.h>
#include <sys/stat.h>

char *g_searchPaths[10];
int g_numSearchPaths;
int g_fileFound;
const char *g_foundPath;
char g_fullPath[MAX_PATH];

// FUNCTION: FLATOUT 0x004eed50
// name: inferred - puts a search path in front of a name
const char *GetFullPath(const char *name, int index)
{
	const char *path = g_searchPaths[index];
	int length = strlen(path);
	memcpy(g_fullPath, path, length);
	strcpy(&g_fullPath[length], name);
	return g_fullPath;
}

// FUNCTION: FLATOUT 0x004eeda0
// name: inferred - lower case with one kind of slashes, returns the length
int NormalizePath(char *destination, const char *source, int backslashes)
{
	if (!backslashes)
	{
		unsigned int length = strlen(source);
		for (unsigned int i = 0; i < length; i++)
		{
			char c = *source++;
			if (c == '\\')
				c = '/';
			else if (isupper(c))
				c += 'a' - 'A';
			*destination++ = c;
		}
		*destination = 0;
		return length;
	}
	char *start = destination;
	*destination = 0;
	destination += strlen(destination);
	char c;
	while ((c = *source) != 0)
	{
		source++;
		if (c == '/')
			c = '\\';
		if (isupper(c))
			c += 'a' - 'A';
		*destination++ = c;
	}
	*destination = 0;
	return destination - start;
}

// FUNCTION: FLATOUT 0x004eee50
// name: inferred - adds an archive, the first one creates the manager; NULL closes them all
void OpenBfsArchive(const char *name)
{
	if (name)
	{
		if (!g_bfsManager)
			g_bfsManager = new BfsManager;
		g_bfsManager->AddArchive(name);
	}
	else
	{
		delete g_bfsManager;
		g_bfsManager = NULL;
	}
}

// FUNCTION: FLATOUT 0x004eeec0
// name: inferred - closes the archives of both kinds and frees the search paths
void CloseArchives()
{
	if (g_bfsManager)
		delete g_bfsManager;
	CloseBzfArchives();
	if (g_numSearchPaths > 0)
	{
		for (int i = 0; i < g_numSearchPaths; i++)
			free(g_searchPaths[i]);
	}
}

// FUNCTION: FLATOUT 0x004eef10
// name: inferred - constructor of a file that is not open
File::File()
{
	m_name.clear();
	m_flags = 0;
	m_stream = NULL;
	m_inArchive = false;
}

// FUNCTION: FLATOUT 0x004eef60
// name: inferred - constructor that opens the file
File::File(const char *name, int flags, int unused1, int unused2)
{
	m_name.clear();
	m_flags = 0;
	m_stream = NULL;
	m_inArchive = false;
	Open(name, flags, unused1, unused2);
}

// FUNCTION: FLATOUT 0x004eeff0
// name: inferred - a file to read comes from the archives or else from the disk, a file to write from the disk
bool File::Open(const char *name, int flags, int unused1, int unused2)
{
	char path[MAX_PATH];
	if ((flags & (STREAM_READ | FILE_NOT_IN_ARCHIVE)) == STREAM_READ && g_bfsManager)
	{
		m_stream = g_bfsManager->Open(name, flags);
		if (!m_stream)
		{
			FatalError("File '%s' not found from the file system!", name);
			return false;
		}
		m_inArchive = true;
		m_name = name;
		m_flags = flags;
	}
	else
	{
		m_stream = NULL;
		NormalizePath(path, name, 0);
		if ((flags & (STREAM_READ | FILE_NOT_IN_ARCHIVE)) == STREAM_READ)
			m_stream = OpenBzfStream(path, flags);
		if (!m_stream)
		{
			NormalizePath(path, name, 1);
			if (flags & (STREAM_ENCRYPTED | STREAM_CRC))
				flags &= ~STREAM_NO_SEEK_READ;
			else
				flags |= STREAM_NO_SEEK_READ;
			m_stream = OpenStream(path, flags);
			if (!m_stream)
				FatalError("Cannot open file: %s", path);
		}
		m_name = path;
		m_flags = flags;
	}
	return true;
}

// FUNCTION: FLATOUT 0x004ef110
// name: inferred - a stream of an archive belongs to the archive manager
void File::Close()
{
	if (m_stream)
	{
		m_stream->Close();
		if (!m_inArchive)
			delete m_stream;
	}
	m_stream = NULL;
	m_flags = 0;
	m_name.clear();
}

// FUNCTION: FLATOUT 0x004ef190
// name: inferred - passes both arguments on to vtable slot 0x14 of the stream, Stream::Seek, as Read 0x4ef170 beside it does for Read
void File::Seek(int offset, int origin)
{
	m_stream->Seek(offset, origin);
}

// FUNCTION: FLATOUT 0x004ef1a0
// name: inferred - looks in the archives, then on the disk and in the search paths, and keeps the path it found
bool FileExists(const char *name, int flags)
{
	char path[MAX_PATH];
	if (!(flags & FILE_NOT_IN_ARCHIVE) && g_bfsManager)
	{
		BfsFile file;
		return g_bfsManager->FindFile(name, file);
	}
	NormalizePath(path, name, 0);
	if (!(flags & FILE_NOT_IN_ARCHIVE) && IsInBzfArchive(path))
		return true;
	bool found = false;
	g_foundPath = NULL;
	NormalizePath(path, name, 1);
	struct _stat status;
	if (_stat(path, &status) == 0)
	{
		found = true;
		strcpy(g_fullPath, path);
		g_foundPath = g_fullPath;
	}
	else if (g_numSearchPaths > 0)
	{
		NormalizePath(path, name, 0);
		for (int i = 0; i < g_numSearchPaths; i++)
		{
			const char *fullPath = GetFullPath(path, i);
			if (_stat(fullPath, &status) == 0)
			{
				found = true;
				g_foundPath = fullPath;
				break;
			}
		}
	}
	g_fileFound = found;
	return found;
}
