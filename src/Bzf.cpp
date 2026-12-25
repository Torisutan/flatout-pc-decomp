// File name: inferred (functions 0x4f9ee0..0x4fa480 and 0x4ff980..0x4ffdf0).
#include "Bzf.h"
#include <malloc.h>
#include <string.h>
#include <sys/stat.h>

unsigned int g_bzfDirectoryKey[4] = { 0xFED41B76, 0x89D32BE0, 0x10DA7A5A, 0x67DD4ACC };
Array<BzfArchive *> g_bzfArchives;
BzfArchive *g_lastBzfArchive;

// FUNCTION: FLATOUT 0x004f9ee0
// name: inferred - constructor, reads and unpacks the directory and adds the archive to the list
BzfArchive::BzfArchive(const char *name)
{
	m_file = NULL;
	m_entries = NULL;
	m_numEntries = 0;
	m_numOpen = 0;
	m_names = NULL;
	HANDLE file = m_file = CreateFile(name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_READONLY | FILE_FLAG_NO_BUFFERING, NULL);
	if (!file)
		FatalError("Failed to open bzf archive: %s", name);

	char *buffer = (char *)_alloca(2 * STREAM_BUFFER_SIZE);
	DWORD read = 0;
	ReadFile(file, buffer, STREAM_BUFFER_SIZE, &read, NULL);
	BzfHeader *header = (BzfHeader *)buffer;
	if (header->m_id != BZF_ID)
		FatalError("BZF archive<%s> has invalid id", name);
	if (header->m_version != BZF_VERSION)
		FatalError("BZF archive<%s> has incompatible version", name);
	int directorySize = header->m_directorySize;
	int numEntries = header->m_numEntries;
	int alignedSize = (directorySize + 3) & ~3;

	m_numEntries = numEntries;
	BzfEntry *entry = m_entries = new BzfEntry[numEntries];
	char *names = m_names = new char[directorySize - numEntries * (BZF_ENTRY_SIZE - 1) - sizeof(BzfHeader)];
	char *directory = new char[alignedSize - sizeof(BzfHeader)];
	memcpy(directory, buffer + sizeof(BzfHeader), alignedSize - sizeof(BzfHeader));
	DecryptBlock((unsigned int *)directory, g_bzfDirectoryKey, (alignedSize - (int)sizeof(BzfHeader)) >> 2);

	char *p = directory;
	char *entryName = names;
	int position = 0;
	for (int i = 0; i < numEntries; i++)
	{
		entry->m_unk10 = *p;
		p++;
		entry->m_offset = *(int *)p;
		p += 4;
		entry->m_size = *(int *)p;
		p += 4;
		entry->m_packedSize = *(int *)p;
		p += 4;
		entry->m_unk0C = *(int *)p;
		p += 4;
		entry->m_name = entryName;
		entry->m_unk18 = 0;
		int length = *(unsigned short *)p;
		p += 2;
		memcpy(entryName, p, length);
		p += length;
		position += length + 1;
		entryName = &names[position];
		entryName[-1] = 0;
		entry++;
	}
	delete[] directory;

	m_name = new char[strlen(name) + 1];
	memcpy(m_name, name, strlen(name) + 1);
	m_filePosition = STREAM_BUFFER_SIZE;
	g_bzfArchives.Add(this);
}

// FUNCTION: FLATOUT 0x004fa160
// name: inferred - looks for a name, NULL when it is not there
BzfEntry *BzfArchive::FindEntry(const char *name)
{
	BzfEntry *entry = m_entries;
	for (int i = 0; i < m_numEntries; i++, entry++)
	{
		if (strcmp(name, entry->m_name) == 0)
			return entry;
	}
	return NULL;
}

// FUNCTION: FLATOUT 0x004fa1c0
// name: inferred - deletes all archives
void CloseBzfArchives()
{
	for (BzfArchive **p = g_bzfArchives.m_begin; p != g_bzfArchives.m_end; p++)
		delete *p;
	g_bzfArchives.Clear();
}

// FUNCTION: FLATOUT 0x004fa240
// name: inferred - the archive with this path, opened when it is needed the first time; NULL when there is no such file
BzfArchive *GetBzfArchive(const char *name)
{
	if (g_lastBzfArchive && strcmp(g_lastBzfArchive->m_name, name) == 0)
		return g_lastBzfArchive;
	BzfArchive *archive = NULL;
	for (BzfArchive **p = g_bzfArchives.m_begin; p != g_bzfArchives.m_end; p++)
	{
		if (strcmp((*p)->m_name, name) == 0)
			return *p;
	}
	struct _stat status;
	if (_stat(name, &status) == 0)
		archive = new BzfArchive(name);
	return archive;
}

// FUNCTION: FLATOUT 0x004fa330
// name: inferred - true when the folder of the path is an archive that has the file
bool IsInBzfArchive(const char *name)
{
	char archiveName[MAX_PATH];
	char entryName[MAX_PATH];
	int slash = 0;
	archiveName[0] = 0;
	entryName[0] = 0;
	for (int i = 0; i < MAX_PATH; i++)
	{
		char c = name[i];
		if (c == '/' || c == '\\')
			slash = i;
		archiveName[i] = c;
		entryName[i] = c;
		if (!c)
			break;
	}
	if (slash)
	{
		archiveName[slash] = '.';
		archiveName[slash + 1] = 'b';
		archiveName[slash + 2] = 'z';
		archiveName[slash + 3] = 'f';
		archiveName[slash + 4] = 0;
		BzfArchive *archive = GetBzfArchive(archiveName);
		if (archive && archive->FindEntry(&entryName[slash + 1]))
			return true;
	}
	return false;
}

// FUNCTION: FLATOUT 0x004fa480
// name: inferred - opens a file of an archive, NULL when it is not there
Stream *OpenBzfStream(const char *name, int flags)
{
	char archiveName[MAX_PATH];
	char entryName[MAX_PATH];
	int slash = 0;
	archiveName[0] = 0;
	entryName[0] = 0;
	for (int i = 0; i < MAX_PATH; i++)
	{
		char c = name[i];
		if (c == '/' || c == '\\')
			slash = i;
		archiveName[i] = c;
		entryName[i] = c;
		if (!c)
			break;
	}
	if (slash)
	{
		archiveName[slash] = '.';
		archiveName[slash + 1] = 'b';
		archiveName[slash + 2] = 'z';
		archiveName[slash + 3] = 'f';
		archiveName[slash + 4] = 0;
		BzfArchive *archive = GetBzfArchive(archiveName);
		if (archive)
		{
			BzfEntry *entry = archive->FindEntry(&entryName[slash + 1]);
			if (entry)
				return new BzfStream(archive, entry, flags);
		}
	}
	return NULL;
}

// FUNCTION: FLATOUT 0x004ff980
// name: inferred - zalloc of the zlib stream in 0x4ff9b0
static void *BzfAllocate(void *opaque, unsigned int items, unsigned int size)
{
	return malloc(items * size);
}

// FUNCTION: FLATOUT 0x004ff9a0
// name: inferred - zfree of the zlib stream in 0x4ff9b0
static void BzfFree(void *opaque, void *address)
{
	free(address);
}

// FUNCTION: FLATOUT 0x004ff9b0
// name: inferred - constructor, starts to read a file, inflateInit for packed ones
BzfStream::BzfStream(BzfArchive *archive, BzfEntry *entry, int flags)
{
	Reset();
	m_flags = flags;
	m_archive = archive;
	m_entry = entry;
	archive->m_numOpen++;
	if (!archive->m_file)
	{
		archive->m_file = CreateFile(archive->m_name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_READONLY | FILE_FLAG_NO_BUFFERING, NULL);
		if (!archive->m_file)
			FatalError("Failed to open bzf archive: %s", archive->m_name);
		archive->m_filePosition = 0;
	}
	m_file = archive->m_file;
	m_size = entry->m_size;
	m_packedSize = entry->m_packedSize;
	if (m_packedSize != m_size)
	{
		m_zlib.zalloc = BzfAllocate;
		m_zlib.zfree = BzfFree;
		m_zlib.opaque = NULL;
		m_zlib.avail_in = 0;
		m_zlib.avail_out = 0;
		m_unk8068 = 0;
		inflateInit(&m_zlib);
	}
}

// FUNCTION: FLATOUT 0x004ffb00
// name: inferred - vtable slot 0x30
void BzfStream::Reset()
{
	Stream::Reset();
	m_outputLeft = 0;
	m_outputPosition = 0;
}

// FUNCTION: FLATOUT 0x004ffb40
// name: inferred - vtable slot 0x10, the file of the archive stays open until another archive is no longer used
void BzfStream::Close()
{
	if (m_file)
	{
		BzfArchive *archive = m_archive;
		if (--archive->m_numOpen == 0)
		{
			if (g_lastBzfArchive && g_lastBzfArchive != archive)
				g_lastBzfArchive->CloseFile();
			g_lastBzfArchive = archive;
		}
		m_file = NULL;
		if (m_packedSize != m_size)
			inflateEnd(&m_zlib);
	}
}

// FUNCTION: FLATOUT 0x004ffbb0
// name: inferred - vtable slot 0x04
int BzfStream::Read(void *buffer, int size)
{
	int start = m_position;
	if (m_position + size > m_size)
	{
		if (m_flags & STREAM_SHORT_READ)
		{
			size = m_size - m_position;
			if (size <= 0)
				return 0;
		}
		else
			FatalError("Read error: file boundary exceeded");
	}
	char *p = (char *)buffer;
	while (size)
	{
		if (!m_outputLeft)
			FillBuffer();
		int count = m_outputLeft;
		if (size < count)
			count = size;
		g_copyMemory(p, &m_output[m_outputPosition], count);
		m_outputPosition += count;
		size -= count;
		m_outputLeft -= count;
		m_position += count;
		p += count;
	}
	return m_position - start;
}

// FUNCTION: FLATOUT 0x004ffc80
// name: inferred - reads 16 KB from a multiple of 16 KB and returns how many of them belong to this file or follow it
int BzfStream::ReadInput()
{
	BzfArchive *archive = m_archive;
	int offset = m_entry->m_offset + m_filePosition;
	int start = (offset >> STREAM_BUFFER_SHIFT) * STREAM_BUFFER_SIZE;
	if (start != archive->m_filePosition)
	{
		SetFilePointer(m_file, start, NULL, FILE_BEGIN);
		archive->m_filePosition = start;
	}
	DWORD read = 0;
	ReadFile(m_file, m_buffer, STREAM_BUFFER_SIZE, &read, NULL);
	m_archive->m_filePosition = offset + read;
	int skip = offset - start;
	int count = read - skip;
	m_inputPosition = skip;
	m_filePosition += count;
	return count;
}

// FUNCTION: FLATOUT 0x004ffd20
// name: inferred - fills the 16 KB of output, with inflate for packed files
void BzfStream::FillBuffer()
{
	if (m_size != m_packedSize)
	{
		m_zlib.next_out = (unsigned char *)m_output;
		m_zlib.avail_out = STREAM_BUFFER_SIZE;
		if (m_zlib.avail_in <= 0)
		{
			m_zlib.avail_in = ReadInput();
			m_zlib.next_in = (unsigned char *)&m_buffer[m_inputPosition];
		}
		inflate(&m_zlib, Z_PARTIAL_FLUSH);
		m_outputLeft = STREAM_BUFFER_SIZE - m_zlib.avail_out;
		m_outputPosition = 0;
	}
	else
	{
		m_outputLeft = ReadInput();
		g_copyMemory(m_output, &m_buffer[m_inputPosition], m_outputLeft);
		m_outputPosition = 0;
	}
}

// FUNCTION: FLATOUT 0x004ffdd0
// name: inferred - vtable slot 0x08, "Write not supported in BZF codec"
int BzfStream::Write(const void *buffer, int size)
{
	FatalError("Write not supported in BZF codec");
	return 0;
}

// FUNCTION: FLATOUT 0x004ffdf0
// name: inferred - vtable slot 0x14, only forward: unpacks and skips
void BzfStream::Seek(int offset, int origin)
{
	switch (origin)
	{
	case 0:
		break;
	case 1:
		offset -= m_position;
		break;
	case 2:
		offset = m_size - m_position - offset;
		break;
	default:
		return;
	}
	if (offset == 0)
		return;
	if (offset < 0)
		FatalError("Trying to seek back bzf file<%s>", m_entry->m_name);
	int left = m_size - m_position;
	if (offset > left)
	{
		offset = left;
		FatalError("trying to seek over file boundary of bzf file<%s>", m_entry->m_name);
	}
	while (offset > 0)
	{
		if (!m_outputLeft)
			FillBuffer();
		int count = m_outputLeft;
		if (count > offset)
			count = offset;
		m_position += count;
		offset -= count;
		m_outputPosition += count;
		m_outputLeft -= count;
	}
}
