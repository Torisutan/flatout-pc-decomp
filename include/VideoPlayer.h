// Plays AVI films with VP3 pictures: a RIFF reader, a queue of compressed frames and the player.
// File name: inferred (0x464310 PlayVideo opens "%s.avi" with these functions).
#ifndef VIDEOPLAYER_H
#define VIDEOPLAYER_H

#include "File.h"
#include "GUI.h"
#include <mmreg.h>

// name: inferred - header in front of every chunk of a RIFF file
struct RiffHeader
{
	unsigned int m_id;		// +0x00
	int m_size;				// +0x04
};

// name: inferred - a chunk or list that has been found, with the position reached in it
struct RiffChunk
{
	void Set(unsigned int id, int start, int size, unsigned int listType)
	{
		m_id = id;
		m_start = start;
		m_size = size;
		m_listType = listType;
		m_next = start;
	}
	int GetEnd() const { return m_start + m_size; }
	void SetNext(int position)
	{
		m_next = position;
		if (m_next & 1)		// chunks start at even positions
			m_next++;
	}

	unsigned int m_id;			// +0x00
	int m_start;				// +0x04
	int m_size;					// +0x08
	unsigned int m_listType;	// +0x0C
	int m_next;					// +0x10
};

// name: string - "RIFF file" in its error text 0x662928, 0x40 bytes, constructor 0x47a390
class RiffFile
{
public:
	~RiffFile();	// 0x0047a440
	RiffHeader *ReadHeader(int position);
	bool FindChunk(RiffChunk *parent, unsigned int id, bool list, RiffChunk *chunk);
	bool GetChunk(RiffChunk *parent, RiffChunk *chunk);
	bool SkipChunk(RiffChunk *parent, RiffChunk *chunk);
	void *ReadChunk(RiffChunk *chunk, RiffChunk *parent);

	void Read(void *buffer, int size)
	{
		m_file->Read(buffer, size);
		m_position += size;
	}

	File *m_file;				// +0x00
	int m_position;				// +0x04
	bool m_valid;				// +0x08
	int m_fileSize;				// +0x0C
	unsigned int m_unk10[3];	// +0x10
	RiffChunk m_root;			// +0x1C
	RiffHeader m_header;		// +0x30
	void *m_buffer;				// +0x38
	unsigned int m_bufferSize;	// +0x3C
};

// name: inferred - compressed frame in the queue of a video stream
struct VideoFrame
{
	char *m_data;			// +0x00
	int m_size;				// +0x04
};

enum
{
	MAX_VIDEO_FRAMES = 20		// name: inferred - number of frame buffers set in 0x47a730
};

// name: inferred - video stream of the film with a ring buffer of frames, member at +0x5C of the player
class VideoStream
{
public:
	void AllocateFrames(int frameSize);
	void PushFrame(const void *data, unsigned int size);
	void PopFrame();

	bool m_valid;				// +0x000
	bool m_allocated;			// +0x001
	int m_index;				// +0x004
	int m_unk8[26];				// +0x008
	int m_maxFrames;			// +0x070
	int m_numFrames;			// +0x074
	int m_firstFrame;			// +0x078
	VideoFrame m_frames[MAX_VIDEO_FRAMES];	// +0x07C
	int m_frameNumber;			// +0x11C
	unsigned int m_frameSize;	// +0x120
	char *m_frameBuffer;		// +0x124
};

// name: inferred - audio stream of the film with a ring buffer of samples, member at +0x184 of the player
struct AudioStream
{
	bool m_valid;				// +0x00
	int m_index;				// +0x04
	int m_unk8[16];				// +0x08
	WAVEFORMATEX m_format;		// +0x48
	int m_channel;				// +0x5C
	int m_unk60[2];				// +0x60
	void *m_stream;				// +0x68
	int m_blockAlign;			// +0x6C
	char *m_buffer;				// +0x70
	char *m_bufferEnd;			// +0x74
	char *m_bufferCapacity;		// +0x78
	int m_unk7C[2];				// +0x7C
	int m_writePosition;		// +0x84
	int m_bytesWritten;			// +0x88
};

// name: inferred - opened by 0x47bc00
// Incomplete: only members used by written functions have names.
class VideoPlayer
{
public:
	bool ReadFrames(int frameNumber);

	RiffFile *m_file;			// +0x000
	int m_unk4;					// +0x004
	RiffChunk m_movie;			// +0x008
	int m_unk1C[16];			// +0x01C
	VideoStream m_video;		// +0x05C
	AudioStream m_audio;		// +0x184
	Timer m_timer;				// +0x210
	bool m_playing;				// +0x230
	bool m_hasData;				// +0x231
};

int OpenVideo(VideoPlayer **player, const char *fileName, int unk);	// 0x0047bc00
int PlayVideo(VideoPlayer *player);										// 0x0047b350

#endif
