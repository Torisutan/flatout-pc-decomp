// File name: inferred (functions 0x4f9510..0x4ff930).
#include "Bfs.h"
#include <string.h>
#include <sys/stat.h>

ReadCallback g_readCallback;
ReadCallback g_readErrorCallback;
unsigned int g_directoryKey[4] = { 0xFED41B76, 0x89D32BE0, 0x10DA7A5A, 0x67DD4ACC };
BfsManager *g_bfsManager;
BOOL g_useOverlapped;
char g_path[512];

// FUNCTION: FLATOUT 0x004f9510
// name: inferred - nothing to read ahead when the page follows itself
void BfsReadAhead::CancelIfSame()
{
	if (m_afterArchive == m_archive && m_afterPage == m_page)
	{
		m_afterArchive = NULL;
		m_wait = false;
	}
}

// FUNCTION: FLATOUT 0x004f9530
// name: inferred - constructor, two page buffers of 32 KB aligned to 64 bytes and two streams
BfsManager::BfsManager()
{
	m_readPending = false;
	memset(&m_overlapped, 0, sizeof(m_overlapped));
	m_requests.Reserve(4);
	m_requests.Clear();
	g_useOverlapped = FALSE;
	OSVERSIONINFO version;
	version.dwOSVersionInfoSize = sizeof(version);
	if (GetVersionEx(&version) && version.dwPlatformId == VER_PLATFORM_WIN32_NT && version.dwMajorVersion >= 5)
		g_useOverlapped = TRUE;
	m_pageSize = 0x8000;
	m_pageShift = 15;
	m_pageMask = 0x7fff;
	m_memory = new char[2 * 0x8000 + 63];
	m_page.m_archive = NULL;
	m_page.m_page = 0;
	m_page.m_data = (char *)(((unsigned int)m_memory + 63) & ~63);
	m_nextPage.m_archive = NULL;
	m_nextPage.m_page = 0;
	m_nextPage.m_data = m_page.m_data + 0x8000;
	m_numOpen = 0;
	for (int i = 0; i < BFS_MAX_STREAMS; i++)
		m_streams[i] = new BfsStream;
}

// FUNCTION: FLATOUT 0x004f9660
// name: inferred - destructor
BfsManager::~BfsManager()
{
	for (unsigned int i = 0; i < m_archives.GetCount(); i++)
		delete m_archives[i];
	for (int j = 0; j < BFS_MAX_STREAMS; j++)
		delete m_streams[j];
	delete[] m_memory;
}

// FUNCTION: FLATOUT 0x004f9700
// name: inferred - opens an archive and appends it to the list
void BfsManager::AddArchive(const char *name)
{
	m_archives.Add(new BfsArchive(name));
}

// FUNCTION: FLATOUT 0x004f9750
// name: inferred - opens a file of an archive with one of the two streams
BfsStream *BfsManager::Open(const char *name, int flags)
{
	BfsFile file;
	if (!FindFile(name, file))
		return NULL;
	for (int i = 0; i < BFS_MAX_STREAMS; i++)
	{
		if (!m_streams[i]->m_entry)
		{
			m_streams[i]->Open(file.m_archive, file.m_entry, flags);
			if (m_readAhead.m_wait)
			{
				m_readAhead.m_wait = false;
				m_readAhead.m_afterArchive = m_streams[i]->m_archive;
				m_readAhead.m_afterPage = (m_streams[i]->m_entry->m_packedSize + m_streams[i]->m_offset - 1) / m_pageSize;
				m_readAhead.CancelIfSame();
			}
			return m_streams[i];
		}
	}
	FatalError("BfsManager: exceeded the limit of open files.");
	return NULL;
}

// FUNCTION: FLATOUT 0x004f9830
// name: inferred - remembers the first page of a file so that it is read after the file that is open now
void BfsManager::ReadAhead(const char *name, int enable)
{
	if (m_numOpen > 1)
		return;
	BfsFile file;
	if (FindFile(name, file) && enable == 1)
	{
		m_readAhead.m_archive = file.m_archive;
		m_readAhead.m_page = file.m_entry->GetNearestOffset(m_nextPage.m_archive == file.m_archive ? m_nextPage.m_page * m_pageSize : 0) / m_pageSize;
		if (m_streams[0]->m_entry)
		{
			BfsStream *stream = m_streams[0];
			m_readAhead.m_afterArchive = stream->m_archive;
			m_readAhead.m_afterPage = (stream->m_entry->m_packedSize + stream->m_offset - 1) / m_pageSize;
			m_readAhead.m_wait = false;
			m_readAhead.CancelIfSame();
		}
		else
			m_readAhead.m_wait = true;
	}
}

// FUNCTION: FLATOUT 0x004f98d0
// name: inferred - looks in all archives, the last one first
bool BfsManager::FindFile(const char *name, BfsFile &file)
{
	for (int i = m_archives.GetCount() - 1; i >= 0; i--)
	{
		BfsArchive *archive = m_archives[i];
		BfsEntry *entry = archive->FindEntry(name);
		if (entry)
		{
			file.m_archive = archive;
			file.m_entry = entry;
			return true;
		}
	}
	file.m_archive = NULL;
	file.m_entry = NULL;
	return false;
}

// FUNCTION: FLATOUT 0x004f9930
// name: inferred - copies any part of an archive through the page buffers
void BfsManager::Read(BfsArchive *archive, void *buffer, unsigned int offset, unsigned int size)
{
	while (true)
	{
		unsigned int page = offset >> m_pageShift;
		unsigned int start = offset & m_pageMask;
		unsigned int left = m_pageSize - start;
		if (archive != m_page.m_archive || page != m_page.m_page)
			LoadPage(archive, page);
		const char *data = m_page.m_data + start;
		if (size <= left)
		{
			memcpy(buffer, data, size);
			break;
		}
		memcpy(buffer, data, left);
		buffer = (char *)buffer + left;
		offset += left;
		size -= left;
	}
}

// FUNCTION: FLATOUT 0x004f99c0
// name: inferred - makes a page the current one and starts to read the page after it
void BfsManager::LoadPage(BfsArchive *archive, unsigned int page)
{
	if (g_readCallback)
		g_readCallback();
	WaitForRead();
	if (archive != m_nextPage.m_archive || page != m_nextPage.m_page)
	{
		StartRead(archive, m_nextPage.m_data, page * m_pageSize, m_pageSize);
		WaitForRead();
		m_nextPage.m_archive = archive;
		m_nextPage.m_page = page;
	}
	BfsPage old = m_page;
	m_page = m_nextPage;
	m_nextPage = old;
	unsigned int next = page + 1;
	BfsArchive *nextArchive = archive;
	if (archive == m_readAhead.m_afterArchive && page == m_readAhead.m_afterPage)
	{
		nextArchive = m_readAhead.m_archive;
		next = m_readAhead.m_page;
		m_readAhead.m_afterArchive = NULL;
		m_readAhead.m_wait = false;
	}
	if (next * m_pageSize < nextArchive->m_size)
	{
		StartRead(nextArchive, m_nextPage.m_data, next * m_pageSize, m_pageSize);
		m_nextPage.m_archive = nextArchive;
		m_nextPage.m_page = next;
	}
}

// FUNCTION: FLATOUT 0x004f9aa0
// name: inferred - queues the read of a whole file, sizes are rounded up to sectors
void BfsManager::AddRequest(BfsStream *stream, unsigned int size, void *buffer, unsigned int offset)
{
	m_requests.Add(BfsRequest(stream, stream->m_archive, offset, (size + 2047) & ~2047, buffer));
	UpdateRequests();
}

// FUNCTION: FLATOUT 0x004f9b20
// name: inferred - removes the finished request and starts the next one
void BfsManager::UpdateRequests()
{
	if (m_requests.GetCount())
	{
		if (m_requests[0].m_state == 1 && IsReadDone())
		{
			BfsStream *stream = m_requests[0].m_stream;
			m_requests.Remove(&m_requests[0]);
			if (stream)
				stream->m_readState = BFS_READ_DONE;
		}
	}
	if (m_requests.GetCount())
	{
		BfsRequest &request = m_requests[0];
		if (request.m_state == 0 && IsReadDone())
		{
			if (StartRead(request.m_archive, request.m_buffer, request.m_offset, request.m_size))
				request.m_state = 1;
		}
	}
}

// FUNCTION: FLATOUT 0x004f9be0
// name: inferred - forgets the request of a stream, a read that is running keeps its place without the stream
void BfsManager::RemoveRequest(BfsStream *stream)
{
	for (BfsRequest *p = m_requests.m_begin; p != m_requests.m_end; p++)
	{
		if (p->m_stream == stream)
		{
			switch (p->m_state)
			{
			case 0:
				m_requests.Remove(p);
				return;
			case 1:
				p->m_stream = NULL;
				return;
			}
		}
	}
}

// FUNCTION: FLATOUT 0x004f9c40
// name: inferred - address of a part of an archive in the page buffer and how much of it is there
char *BfsManager::GetData(BfsArchive *archive, unsigned int offset, unsigned int *available)
{
	unsigned int page = offset >> m_pageShift;
	unsigned int start = offset & m_pageMask;
	*available = m_pageSize - start;
	if (archive != m_page.m_archive || page != m_page.m_page)
		LoadPage(archive, page);
	return m_page.m_data + start;
}

// FUNCTION: FLATOUT 0x004f9c80
// name: inferred - ReadFile, overlapped where Windows has it. "BFS: Fatal I/O error" when it fails
bool BfsManager::StartRead(BfsArchive *archive, void *buffer, unsigned int offset, unsigned int size)
{
	HANDLE file = archive->m_file;
	m_readSize = size;
	m_overlapped.Offset = offset;
	m_overlapped.OffsetHigh = 0;
	m_readFile = file;
	if (g_useOverlapped)
	{
		if (ReadFile(file, buffer, size, NULL, &m_overlapped))
		{
			m_readPending = false;
			return true;
		}
		if (GetLastError() == ERROR_IO_PENDING)
		{
			m_readPending = true;
			return true;
		}
	}
	else
	{
		DWORD read;
		if (SetFilePointer(file, offset, NULL, FILE_BEGIN) == INVALID_SET_FILE_POINTER)
			GetLastError();	// the exe calls it here and does not use the result
		else if (ReadFile(file, buffer, size, &read, NULL) >= 0)
		{
			m_readPending = false;
			return true;
		}
	}
	if (g_readErrorCallback)
		g_readErrorCallback();
	FatalError("BFS: Fatal I/O error (%d) when reading %d bytes from offset %d.", GetLastError(), m_readSize, m_overlapped.Offset);
	return false;
}

// FUNCTION: FLATOUT 0x004f9d30
// name: inferred - waits until the overlapped read is finished
void BfsManager::WaitForRead()
{
	if (m_readPending)
	{
		DWORD read;
		while (true)
		{
			if (GetOverlappedResult(m_readFile, &m_overlapped, &read, FALSE))
			{
				m_readPending = false;
				return;
			}
			if (GetLastError() != ERROR_IO_INCOMPLETE)
				break;
			if (g_readCallback)
				g_readCallback();
		}
		if (g_readErrorCallback)
			g_readErrorCallback();
		DWORD error = GetLastError();
		FatalError("BFS: Fatal read I/O error (%d) when reading %d bytes from offset %d (overlapped result).", error, m_readSize, m_overlapped.Offset);
	}
}

// FUNCTION: FLATOUT 0x004f9dc0
// name: inferred - asks for the overlapped read without waiting
bool BfsManager::IsReadDone()
{
	if (!m_readPending)
		return true;
	DWORD read;
	if (GetOverlappedResult(m_readFile, &m_overlapped, &read, FALSE))
	{
		m_readPending = false;
		return true;
	}
	if (GetLastError() != ERROR_IO_INCOMPLETE)
	{
		if (g_readErrorCallback)
			g_readErrorCallback();
		DWORD error = GetLastError();
		FatalError("BFS: Fatal async I/O error (%d) when reading %d bytes from offset %d (overlapped result).", error, m_readSize, m_overlapped.Offset);
	}
	return false;
}

// FUNCTION: FLATOUT 0x004fa5f0
// name: inferred - constructor
Stream::Stream()
{
	m_bufferPage = -1;
	m_position = 0;
	m_filePosition = 0;
	m_file = NULL;
	m_key = NULL;
	m_crc = 0;
}

// FUNCTION: FLATOUT 0x004fa670
// name: inferred - vtable slot 0x30, forgets the position and the file
void Stream::Reset()
{
	m_bufferPage = -1;
	m_position = 0;
	m_filePosition = 0;
	m_file = NULL;
	m_key = NULL;
	m_crc = 0;
}

// FUNCTION: FLATOUT 0x004fa6a0
// name: inferred - opens a file outside of the archives, the size is only known when it is read
Stream *OpenStream(const char *name, int flags)
{
	Stream *stream = NULL;
	if (flags & STREAM_READ)
	{
		struct _stat status;
		if (_stat(name, &status) == 0)
		{
			stream = new Stream;
			stream->Open(name, flags);
			stream->m_size = status.st_size;
		}
	}
	else
	{
		stream = new Stream;
		stream->Open(name, flags);
	}
	return stream;
}

// FUNCTION: FLATOUT 0x004fa740
// name: inferred - vtable slot 0x0C, CreateFile with the access of the two lowest flags
void Stream::Open(const char *name, int flags)
{
	DWORD access = 0;
	DWORD share = 0;
	DWORD creation = 0;
	DWORD attributes = 0;
	if (flags & STREAM_READ)
	{
		attributes = FILE_ATTRIBUTE_READONLY;
		access = GENERIC_READ;
		creation = OPEN_EXISTING;
		share = FILE_SHARE_READ;
	}
	if (flags & STREAM_WRITE)
	{
		access |= GENERIC_WRITE;
		creation |= CREATE_ALWAYS;
		attributes |= FILE_ATTRIBUTE_NORMAL;
		share |= FILE_SHARE_READ;
	}
	m_file = CreateFile(name, access, share, NULL, creation, attributes, NULL);
	m_flags = flags;
	if (!m_file && g_readErrorCallback)
		g_readErrorCallback();
}

// FUNCTION: FLATOUT 0x004fa7c0
// name: inferred - vtable slot 0x10, CloseHandle
void Stream::Close()
{
	if (m_file)
	{
		CloseHandle(m_file);
		m_file = NULL;
	}
}

// FUNCTION: FLATOUT 0x004fa7e0
// name: inferred - vtable slot 0x04, copies out of the buffered page and reads the next ones
int Stream::Read(void *buffer, int size)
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
		else if (g_readErrorCallback)
			g_readErrorCallback();
	}
	char *p = (char *)buffer;
	int page = m_position >> STREAM_BUFFER_SHIFT;
	if (m_bufferPage != page)
		ReadPage(page);
	int left = STREAM_BUFFER_SIZE - (m_position & (STREAM_BUFFER_SIZE - 1));
	while (size > left)
	{
		g_copyMemory(p, &m_buffer[m_position & (STREAM_BUFFER_SIZE - 1)], left);
		p += left;
		m_position += left;
		size -= left;
		page++;
		left = ReadPage(page);
	}
	g_copyMemory(p, &m_buffer[m_position & (STREAM_BUFFER_SIZE - 1)], size);
	m_position += size;
	return m_position - start;
}

// FUNCTION: FLATOUT 0x004fa8f0
// name: inferred - vtable slot 0x38, reads 16 KB into the buffer, decrypts and checksums them if asked to
int Stream::ReadPage(int page)
{
	if (g_readCallback)
		g_readCallback();
	DWORD read = 0;
	if (page != m_bufferPage)
	{
		m_bufferPage = page;
		SetFilePosition(page << STREAM_BUFFER_SHIFT);
		if (!ReadFile(m_file, m_buffer, STREAM_BUFFER_SIZE, &read, NULL) && g_readErrorCallback)
			g_readErrorCallback();
		m_filePosition += read;
		if (read < STREAM_BUFFER_SIZE && m_filePosition < m_size && !(m_flags & STREAM_SHORT_READ) && g_readErrorCallback)
			g_readErrorCallback();
		if ((m_flags & STREAM_ENCRYPTED) && read >= 4)
			DecryptBlock((unsigned int *)m_buffer, m_key, read / 4);
		if (m_flags & STREAM_CRC)
			Crc32(m_buffer, read, &m_crc);
	}
	return read;
}

// FUNCTION: FLATOUT 0x004fa9e0
// name: inferred - vtable slot 0x08, WriteFile without the buffer
int Stream::Write(const void *buffer, int size)
{
	DWORD written;
	WriteFile(m_file, buffer, size, &written, NULL);
	m_position += size;
	m_filePosition += size;
	return written;
}

// FUNCTION: FLATOUT 0x004faa30
// name: inferred - vtable slot 0x34, SetFilePointer when the position differs
void Stream::SetFilePosition(int position)
{
	if (m_filePosition != position)
	{
		m_filePosition = position;
		SetFilePointer(m_file, position, NULL, FILE_BEGIN);
	}
}

// FUNCTION: FLATOUT 0x004faa60
// name: inferred - vtable slot 0x14, origins: 0 current position, 1 start, 2 end
void Stream::Seek(int offset, int origin)
{
	switch (origin)
	{
	case 0:
		if (!(m_flags & STREAM_NO_SEEK_READ))
		{
			int last = (m_position + offset) >> STREAM_BUFFER_SHIFT;
			for (int page = m_bufferPage; page < last; page++)
			{
				if (page >= 0)
					ReadPage(page);
			}
		}
		m_position += offset;
		break;
	case 1:
		m_position = offset;
		break;
	case 2:
		m_position = m_size - offset;
		break;
	}
}

// FUNCTION: FLATOUT 0x004faaf0
// name: inferred - vtable slot 0x18, an empty position counts as not at the end
int Stream::IsAtEnd()
{
	int atEnd = 0;
	if (m_position > 0 && m_position >= m_size)
		atEnd = 1;
	return atEnd;
}

// FUNCTION: FLATOUT 0x004fab10
// name: inferred - vtable slot 0x1C, the position when the size is unknown
int Stream::GetSize()
{
	if (m_size == -1)
		return m_position;
	return m_size;
}

// FUNCTION: FLATOUT 0x004fab30
// name: inferred - vtable slot 0x20
int Stream::GetPosition()
{
	return m_position;
}

// FUNCTION: FLATOUT 0x004fab40
// name: inferred - vtable slot 0x24, reads the whole file at once
void Stream::ReadAll(void *buffer)
{
	Read(buffer, GetSize());
}

// FUNCTION: FLATOUT 0x004fee20
// name: inferred - zalloc of the zlib stream in 0x4ff010
static void *ZlibAllocate(void *opaque, unsigned int items, unsigned int size)
{
	return ((BfsStream *)opaque)->AllocateZlib(items * size);
}

// FUNCTION: FLATOUT 0x004fee40
// name: inferred - zfree of the zlib stream in 0x4ff010
static void ZlibFree(void *opaque, void *address)
{
	((BfsStream *)opaque)->FreeZlib(address);
}

// FUNCTION: FLATOUT 0x004fee50
// name: inferred - constructor, allocates the 64 KB zlib works in
BfsStream::BfsStream()
{
	m_zlibMemory = new char[BFS_ZLIB_MEMORY];
	m_zlibBlocks.Reserve(64);
	Reset();
}

// FUNCTION: FLATOUT 0x004fef20
// name: inferred - destructor
BfsStream::~BfsStream()
{
	Close();
	delete[] m_zlibMemory;
}

// FUNCTION: FLATOUT 0x004fefb0
// name: inferred - vtable slot 0x30
void BfsStream::Reset()
{
	m_archive = NULL;
	m_entry = NULL;
	Stream::Reset();
	m_bufferLeft = 0;
	m_bufferPosition = 0;
	m_readState = BFS_READ_NONE;
	m_zlibUsed = 0;
	m_zlibBlocks.Clear();
}

// FUNCTION: FLATOUT 0x004ff010
// name: inferred - starts to read a file, inflateInit for packed ones
void BfsStream::Open(BfsArchive *archive, BfsEntry *entry, int flags)
{
	Reset();
	m_flags = flags;
	m_archive = archive;
	m_entry = entry;
	m_size = entry->m_size;
	m_packedSize = entry->m_packedSize;
	m_packed = (entry->m_flags & 1) == 1;
	m_offset = entry->GetNearestOffset(g_bfsManager->m_nextPage.m_archive == archive ? g_bfsManager->m_nextPage.m_page * g_bfsManager->m_pageSize : 0);
	if (m_packed)
	{
		m_zlib.zalloc = ZlibAllocate;
		m_zlib.zfree = ZlibFree;
		m_zlib.opaque = this;
		m_zlib.avail_in = 0;
		m_zlib.avail_out = 0;
		m_unk406C = 0;
		int result = inflateInit(&m_zlib);
		if (result != Z_OK)
			FatalError("inflateInit() failed: %s (%d)", m_zlib.msg, result);
	}
	g_bfsManager->m_numOpen++;
}

// FUNCTION: FLATOUT 0x004ff100
// name: inferred - vtable slot 0x10, gives the stream back to the manager
void BfsStream::Close()
{
	if (m_entry)
	{
		if (m_readState == BFS_READ_QUEUED)
			CancelReadAll();
		m_entry = NULL;
		if (m_packed)
			inflateEnd(&m_zlib);
		g_bfsManager->m_numOpen--;
	}
}

// FUNCTION: FLATOUT 0x004ff150
// name: inferred - vtable slot 0x04
int BfsStream::Read(void *buffer, int size)
{
	if (size > m_size - m_position)
		size = m_size - m_position;
	char *p = (char *)buffer;
	while (size > 0)
	{
		if (!m_bufferLeft)
			FillBuffer();
		int count = size > m_bufferLeft ? m_bufferLeft : size;
		g_copyMemory(p, &m_buffer[m_bufferPosition], count);
		p += count;
		m_bufferPosition += count;
		m_bufferLeft -= count;
		m_position += count;
		size -= count;
	}
	return p - (char *)buffer;
}

// FUNCTION: FLATOUT 0x004ff1f0
// name: inferred - vtable slot 0x14, only forward: unpacks and skips
void BfsStream::Seek(int offset, int origin)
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
	if (offset > m_size - m_position)
		offset = m_size - m_position;
	while (offset > 0)
	{
		if (!m_bufferLeft)
			FillBuffer();
		int count = offset;
		if (count > m_bufferLeft)
			count = m_bufferLeft;
		offset -= count;
		m_bufferPosition += count;
		m_bufferLeft -= count;
		m_position += count;
	}
}

// FUNCTION: FLATOUT 0x004ff2a0
// name: inferred - fills the 16 KB buffer, with inflate for packed files
void BfsStream::FillBuffer()
{
	if (m_packed)
	{
		unsigned int available;
		unsigned char *data = (unsigned char *)g_bfsManager->GetData(m_archive, m_filePosition + m_offset, &available);
		m_zlib.next_out = (unsigned char *)m_buffer;
		m_zlib.avail_out = STREAM_BUFFER_SIZE;
		m_zlib.next_in = data;
		m_zlib.avail_in = available;
		int result = inflate(&m_zlib, Z_PARTIAL_FLUSH);
		unsigned int used = available - m_zlib.avail_in;
		m_filePosition += used;
		if (result < 0)
		{
			if (m_zlib.msg)
				FatalError("ZLib error (%d): %s\n", result, m_zlib.msg);
			else
				FatalError("ZLib error (%d)\n", result);
		}
		if (result != Z_STREAM_END && m_zlib.avail_out > 0 && used == available)
		{
			m_zlib.next_in = (unsigned char *)g_bfsManager->GetData(m_archive, m_filePosition + m_offset, &available);
			m_zlib.avail_in = available;
			inflate(&m_zlib, Z_PARTIAL_FLUSH);
			m_filePosition += available - m_zlib.avail_in;
		}
		m_bufferLeft = STREAM_BUFFER_SIZE - m_zlib.avail_out;
	}
	else
	{
		int size = STREAM_BUFFER_SIZE;
		g_bfsManager->Read(m_archive, m_buffer, m_filePosition + m_offset, size);
		m_filePosition += size;
		m_bufferLeft = size;
	}
	m_bufferPosition = 0;
}

// FUNCTION: FLATOUT 0x004ff460
// name: inferred - vtable slot 0x24, queues the read of the whole file
void BfsStream::ReadAll(void *buffer)
{
	if (m_readState != BFS_READ_NONE && m_readState != BFS_READ_CANCELLED)
		g_bfsManager->RemoveRequest(this);
	g_bfsManager->AddRequest(this, m_size, buffer, m_offset);
	m_readState = BFS_READ_QUEUED;
}

// FUNCTION: FLATOUT 0x004ff4b0
// name: inferred - vtable slot 0x28
void BfsStream::CancelReadAll()
{
	g_bfsManager->RemoveRequest(this);
	m_readState = BFS_READ_CANCELLED;
}

// FUNCTION: FLATOUT 0x004ff4d0
// name: inferred - vtable slot 0x2C
bool BfsStream::IsReadAllDone()
{
	g_bfsManager->UpdateRequests();
	switch (m_readState)
	{
	case BFS_READ_QUEUED:
		return false;
	case BFS_READ_DONE:
		return true;
	}
	return false;
}

// FUNCTION: FLATOUT 0x004ff4f0
// name: inferred - takes the next part of the 64 KB, rounded up to four bytes
void *BfsStream::AllocateZlib(unsigned int size)
{
	unsigned int offset = m_zlibUsed;
	unsigned int end = offset + size;
	if (end > BFS_ZLIB_MEMORY)
		FatalError("Out of ZLIB memory.");
	end = (end + 3) & ~3;
	m_zlibBlocks.Add(ZlibBlock(offset, size));
	m_zlibUsed = end;
	return m_zlibMemory + offset;
}

// FUNCTION: FLATOUT 0x004ff560
// name: inferred - forgets a block, only the last one gives its memory back
void BfsStream::FreeZlib(void *memory)
{
	unsigned int offset = (char *)memory - m_zlibMemory;
	if (offset == m_zlibBlocks[m_zlibBlocks.GetCount() - 1].m_offset)
	{
		m_zlibBlocks.RemoveLast();
		ZlibBlock &last = m_zlibBlocks[m_zlibBlocks.GetCount() - 1];
		m_zlibUsed = (last.m_offset + last.m_size + 3) & ~3;
		return;
	}
	for (ZlibBlock *p = m_zlibBlocks.m_begin; p != m_zlibBlocks.m_end; p++)
	{
		if (p->m_offset == offset)
		{
			m_zlibBlocks.Remove(p);
			return;
		}
	}
}

// FUNCTION: FLATOUT 0x004ff660
// name: inferred - the string hash of Lua 5.0 (luaS_newlstr), modulo the size of the archive's hash table
static unsigned int HashName(const char *name)
{
	unsigned int length = strlen(name);
	unsigned int hash = length;
	int step = (length >> 5) + 1;
	for (int i = length; i >= step; i -= step)
		hash = hash ^ ((hash << 5) + (hash >> 2) + (unsigned char)name[i - 1]);
	return hash % BFS_HASH_SIZE;
}

// FUNCTION: FLATOUT 0x004ff6b0
// name: inferred - constructor, opens the archive and reads its directory
BfsArchive::BfsArchive(const char *name)
{
	strcpy(m_name, name);
	m_base = 0;
	HANDLE file;
	if (g_useOverlapped)
		file = m_file = CreateFile(name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_OVERLAPPED | FILE_ATTRIBUTE_NORMAL, NULL);
	else
		file = m_file = CreateFile(name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (!file)
	{
		if (g_readErrorCallback)
			g_readErrorCallback();
		FatalError("Failed to open BFS archive: %s", name);
	}
	unsigned int fileSize = GetFileSize(file, NULL);
	if (fileSize == INVALID_FILE_SIZE)
		FatalError("Could not query file size for BFS archive: %s", name);
	m_size = fileSize;

	BfsHeader header;
	g_bfsManager->Read(this, &header, 0, sizeof(header));
	if (header.m_id != 0x31736662)
		FatalError("BFS archive <%s> has invalid id", name);
	unsigned int size = header.m_directorySize & 0x7fffffff;
	m_directorySize = size;
	size = (size + 3) & ~3;
	m_numEntries = header.m_numEntries;
	m_directory = new char[size];
	g_bfsManager->Read(this, m_directory, m_base, size);
	unsigned int *p = (unsigned int *)(m_directory + sizeof(BfsHeader));
	unsigned char flags = header.m_directorySize >> 31;
	if (flags & 1)
		DecryptBlock(p, g_directoryKey, (size - sizeof(BfsHeader)) / 4);
	m_entryOffsets = p;
	p += m_numEntries;
	unsigned int hashSize = *p++;
	if (hashSize != BFS_HASH_SIZE)
		FatalError("BFS archive <%s> has invalid hash size (%d)", name, hashSize);
	m_hashTable = p;
	if (m_base)
	{
		for (unsigned int i = 0; i < m_numEntries; i++)
		{
			BfsEntry *entry = (BfsEntry *)(m_directory + m_entryOffsets[i]);
			entry->m_offset += m_base;
			if (entry->m_numCopies > 0)
			{
				unsigned int *copies = (unsigned int *)(entry->m_name + entry->m_nameLength);
				for (int j = 0; j < entry->m_numCopies; j++)
					copies[j] += m_base;
			}
		}
	}
}

// FUNCTION: FLATOUT 0x004ff890
// name: inferred - finds a name with the hash table of the archive: count in the high half, first index in the low half
BfsEntry *BfsArchive::FindEntry(const char *name)
{
	int length = NormalizePath(g_path, name, 0);
	unsigned int slot = m_hashTable[HashName(g_path)];
	unsigned int first = slot & 0xffff;
	unsigned int count = slot >> 16;
	for (unsigned int i = 0; i < count; i++)
	{
		BfsEntry *entry = (BfsEntry *)(m_directory + m_entryOffsets[first + i]);
		if (length == entry->m_nameLength && memcmp(g_path, entry->m_name, length) == 0)
			return entry;
	}
	return NULL;
}

// FUNCTION: FLATOUT 0x004ff930
// name: inferred - a file can be in the archive several times, takes the copy with the shortest way from a position
unsigned int BfsEntry::GetNearestOffset(unsigned int position)
{
	unsigned int nearest = m_offset;
	if (m_numCopies)
	{
		unsigned int distance = nearest - position;
		unsigned int *copies = (unsigned int *)(m_name + m_nameLength);
		for (int i = 0; i < m_numCopies; i++)
		{
			unsigned int d = copies[i] - position;
			if (d < distance)
			{
				nearest = copies[i];
				distance = d;
			}
		}
	}
	return nearest;
}
