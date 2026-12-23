// AVI films with VP3 pictures.
// File name: inferred (0x464310 PlayVideo opens "%s.avi" with these functions).
#include "VideoPlayer.h"
#include "Memory.h"
#include <windows.h>
#include <mmsystem.h>
#include <string.h>

// FUNCTION: FLATOUT 0x0047a340
// name: inferred - returns the id and size at a position
RiffHeader *RiffFile::ReadHeader(int position)
{
	if (position < m_position)
	{
		FatalError("Cannot seek back in RIFF file (trying to seek from %d to %d)!", m_position, position);
		return NULL;
	}
	if (position > m_position)
	{
		m_file->Seek(position);
		m_position = position;
	}
	Read(&m_header, sizeof(m_header));
	return &m_header;
}

// FUNCTION: FLATOUT 0x0047a440
// name: inferred - destructor, closes the file
RiffFile::~RiffFile()
{
	free(m_buffer);
	m_buffer = NULL;
	delete m_file;
	m_file = NULL;
}

// FUNCTION: FLATOUT 0x0047a4a0
// name: inferred - looks for the next chunk with an id, or the next list with that type
bool RiffFile::FindChunk(RiffChunk *parent, unsigned int id, bool list, RiffChunk *chunk)
{
	if (!parent)
		parent = &m_root;
	while (parent->m_next < parent->GetEnd())
	{
		RiffHeader *header = ReadHeader(parent->m_next);
		if (list)
		{
			if (header->m_id == FOURCC_LIST)
			{
				unsigned int type;
				Read(&type, sizeof(type));
				if (type == id)
				{
					chunk->Set(type, parent->m_next + 12, header->m_size - 4, type);
					return true;
				}
			}
		}
		else if (header->m_id == id)
		{
			chunk->Set(header->m_id, parent->m_next + 8, header->m_size, 0);
			return true;
		}
		parent->SetNext(parent->m_next + header->m_size + 8);
	}
	return false;
}

// FUNCTION: FLATOUT 0x0047a5c0
// name: inferred - describes the chunk at the current position of the parent
bool RiffFile::GetChunk(RiffChunk *parent, RiffChunk *chunk)
{
	if (!parent)
		parent = &m_root;
	if (parent->m_next >= parent->GetEnd())
		return false;
	RiffHeader *header = ReadHeader(parent->m_next);
	if (header->m_id == FOURCC_LIST)
	{
		unsigned int type;
		Read(&type, sizeof(type));
		chunk->Set(type, parent->m_next + 12, header->m_size - 4, type);
	}
	else
	{
		chunk->Set(header->m_id, parent->m_next + 8, header->m_size, 0);
	}
	return true;
}

// FUNCTION: FLATOUT 0x0047a660
// name: inferred - moves the parent behind a chunk, false at the end
bool RiffFile::SkipChunk(RiffChunk *parent, RiffChunk *chunk)
{
	if (!parent)
		parent = &m_root;
	if (parent->m_next >= parent->GetEnd())
		return false;
	parent->SetNext(chunk->GetEnd());
	return parent->m_next < parent->GetEnd();
}

// FUNCTION: FLATOUT 0x0047a6b0
// name: inferred - loads a chunk into the buffer and moves the parent behind it
void *RiffFile::ReadChunk(RiffChunk *chunk, RiffChunk *parent)
{
	unsigned int size = chunk->m_size;
	if (size > m_bufferSize)
	{
		delete[] (char *)m_buffer;
		m_bufferSize *= 4;
		m_buffer = new char[m_bufferSize];
	}
	if (size > 0)
		Read(m_buffer, size);
	SkipChunk(parent, chunk);
	return m_buffer;
}

// FUNCTION: FLATOUT 0x0047a730
// name: inferred - creates the frame queue
void VideoStream::AllocateFrames(int frameSize)
{
	if (m_allocated)
		return;
	m_maxFrames = MAX_VIDEO_FRAMES;
	m_numFrames = 0;
	m_firstFrame = 0;
	m_frameNumber = -1;
	m_frameSize = frameSize;
	if (!frameSize)
		m_frameSize = 0x20000;
	m_frameBuffer = new char[m_frameSize * MAX_VIDEO_FRAMES];
	for (int i = 0; i < m_maxFrames; i++)
	{
		m_frames[i].m_data = m_frameBuffer + m_frameSize * i;
		m_frames[i].m_size = 0;
	}
	m_allocated = true;
}

// FUNCTION: FLATOUT 0x0047a7d0
// name: string - "PushFrame() exceeded buffer limit" 0x662904
void VideoStream::PushFrame(const void *data, unsigned int size)
{
	if (m_numFrames >= m_maxFrames)
		FatalError("PushFrame() exceeded buffer limit");
	if (size > m_frameSize)
		FatalError("PushFrame() exceeded allocated frame buffer size");
	int frame = (m_firstFrame + m_numFrames) % m_maxFrames;
	if (size > 0)
		memcpy(m_frames[frame].m_data, data, size);
	m_frames[frame].m_size = size;
	m_numFrames++;
	m_frameNumber++;
}

// FUNCTION: FLATOUT 0x0047a850
// name: inferred - counterpart of PushFrame
void VideoStream::PopFrame()
{
	m_numFrames--;
	m_frames[m_firstFrame].m_size = 0;
	m_firstFrame++;
	if (m_firstFrame >= m_maxFrames)
		m_firstFrame = 0;
}

// FUNCTION: FLATOUT 0x0047ae80
// name: inferred - reads chunks until the queue holds a frame, sound goes to the ring buffer
bool VideoPlayer::ReadFrames(int frameNumber)
{
	if (!m_hasData)
		return false;
	while (frameNumber > m_video.m_frameNumber)
	{
		RiffChunk chunk;
		if (!m_file->GetChunk(&m_movie, &chunk))
		{
			m_hasData = false;
			return false;
		}
		const char *id = (const char *)&chunk.m_id;		// "00dc": two digits with the stream number, then the kind
		if (id[0] == '0' && id[1] == m_video.m_index + '0')
		{
			if (m_video.m_numFrames >= MAX_VIDEO_FRAMES - 1)
			{
				m_hasData = false;
				return false;
			}
			m_video.PushFrame(m_file->ReadChunk(&chunk, &m_movie), chunk.m_size);
		}
		else if (id[0] == '0' && id[1] == m_audio.m_index + '0')
		{
			int bufferSize = m_audio.m_bufferEnd - m_audio.m_buffer;
			int space = bufferSize - m_audio.m_writePosition;
			const char *data = (const char *)m_file->ReadChunk(&chunk, &m_movie);
			int size = chunk.m_size;
			if (size < space)
			{
				if (size > 0)
				{
					memcpy(m_audio.m_buffer + m_audio.m_writePosition, data, size);
					m_audio.m_writePosition += size;
				}
			}
			else
			{
				memcpy(m_audio.m_buffer + m_audio.m_writePosition, data, space);
				size -= space;
				m_audio.m_writePosition = 0;
				m_audio.m_bytesWritten += bufferSize;
				if (size > 0)
				{
					memcpy(m_audio.m_buffer, data + space, size);
					m_audio.m_writePosition = size;
				}
			}
		}
		else
			m_file->SkipChunk(&m_movie, &chunk);
	}
	return true;
}
