// Plays AVI films with VP3 pictures: a RIFF reader, a queue of compressed frames and the player.
// File name: inferred (0x464310 PlayVideo opens "%s.avi" with these functions).
#ifndef VIDEOPLAYER_H
#define VIDEOPLAYER_H

#include "Material.h"
#include "Array.h"
#include "File.h"
#include "FMOD.h"
#include "GUI.h"
#include <mmreg.h>
#include <aviriff.h>

// The library that decodes VP3 pictures. Its headers are not among our assets: the names are descriptions of ours, from what the code does.
extern "C"
{
void InitColorConversion(int processor);	// 0x00618ec0, -1: finds out the processor and takes the functions for it
int InitVideoDecoder(int numDecoders, int numScreens);	// 0x00618590
int RegisterVp3Decoder();					// 0x0061a5b0, passes 'VP31' on
void CloseDecoder(void *decoder);			// 0x006185c0
void CloseScreen(void *screen);				// 0x006188f0
void *CreateDecoder(const char *data, unsigned int compression);	// 0x00618690
void *SetDecoderFormat(void *decoder, const char *data, unsigned int compression, int type, int width, int height);	// 0x00618830
void SetDecoderData(void *decoder, const char *data);	// 0x006185e0
void SetDecoderSize(void *decoder, int size);			// 0x006185b0
void SetDecoderParameter(void *decoder, int parameter, int value);	// 0x0061a5f0
void *CreateScreen(char *bits, int format, int pitch, int height);	// 0x006189d0
void SetScreen(void *screen, char *bits, int format, int pitch, int height);	// 0x00618920
void SetScreenView(void *screen, int x, int y, int width, int height);	// 0x00618970
void SetScreenMode(void *screen, int mode);				// 0x00618a70
void SetScreenQuality(void *screen, int quality);		// 0x00618c00
void DecodeToScreen(void *decoder, void *screen);		// 0x00618790
void CloseVideoDecoder();					// 0x00618a60
int CloseVp3Decoder();						// 0x0061a5e0
void CloseColorConversion();				// 0x0044b5a0, empty
}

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
		m_next = m_start;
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
	RiffFile(const char *fileName);
	~RiffFile();	// 0x0047a440
	RiffHeader *ReadHeader(int position);
	bool FindChunk(RiffChunk *parent, unsigned int id, bool list, RiffChunk *chunk);
	bool GetChunk(RiffChunk *chunk, RiffChunk *parent);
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
	RiffHeader m_riff;			// +0x10
	unsigned int m_type;		// +0x18, "AVI "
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
	VideoStream()
	{
		m_frameBuffer = NULL;
		m_allocated = false;
	}
	~VideoStream() { delete[] m_frameBuffer; }

	void AllocateFrames(int frameSize);
	void PushFrame(const void *data, unsigned int size);
	void PopFrame();
	VideoFrame *GetFirstFrame() { return &m_frames[m_firstFrame]; }

	bool m_valid;				// +0x000
	bool m_allocated;			// +0x001
	int m_index;				// +0x004
	AVISTREAMHEADER m_header;	// +0x008
	BITMAPINFOHEADER m_format;	// +0x048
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
	AudioStream() {}

	bool m_valid;				// +0x00
	int m_index;				// +0x04
	AVISTREAMHEADER m_header;	// +0x08
	WAVEFORMATEX m_format;		// +0x48
	int m_channel;				// +0x5C, -1: not started
	// The thread of the sound library changes these two. The write positions below, which only the game changes, are not read again like that
	// evidence: 0x0047b1f0 compares the new value in memory (0x47b29f) right after it stored it from a register
	volatile int m_samplesPlayed;	// +0x60
	// evidence: 0x0047b1f0 reads it at 0x47b22d and again at 0x47b238 without a store in between
	volatile int m_bytesPlayed;		// +0x64
	FSOUND_STREAM *m_stream;	// +0x68
	int m_blockAlign;			// +0x6C
	Array<char> m_buffer;		// +0x70
	int m_streamSize;			// +0x7C, bytes that the sound library asks for at once
	int m_unk80;				// +0x80
	int m_writePosition;		// +0x84
	int m_bytesWritten;			// +0x88
};

// name: inferred - a part of the picture with the textures it is drawn from, made by 0x47a930
// INSTANCE: FLATOUT 0x004519b0 ??0Vector2@@QAE@XZ
struct VideoTile
{
	Material m_material;		// +0x00
	Texture *m_source;			// +0xA0, in system memory, the picture is copied into it
	Vector2 m_coordinates[2];	// +0xA4, corners inside of the texture
	int m_left;					// +0xB4, place inside of the picture
	int m_top;					// +0xB8
	int m_right;				// +0xBC
	int m_bottom;				// +0xC0
};

// name: inferred - opened by 0x47bc00
// Incomplete: only members used by written functions have names.
class VideoPlayer
{
public:
	VideoPlayer();	// 0x0047a8a0
	~VideoPlayer() { delete[] m_picture; }

	void CloseFile()
	{
		if (m_file)
		{
			delete m_file;
			m_file = NULL;
		}
	}
	bool ReadFrames(int frameNumber);
	bool IsSoundSupported() const;
	void Prepare();
	void CreateTiles(const BITMAPINFOHEADER *format);
	void StartSound();
	void Start();
	void Stop();
	bool FillSound(char *buffer, int size);
	unsigned int GetFrame() const
	{
		float seconds = m_timer.m_time * 0.001f;
		return (unsigned int)(seconds * m_framesPerSecond);
	}
	int Update();
	int DecodeFrame();
	int ShowFrame(int frame);
	void Draw();
	int Play();

	RiffFile *m_file;			// +0x000
	int m_unk4;					// +0x004
	RiffChunk m_movie;			// +0x008
	AVIMAINHEADER m_header;		// +0x01C
	VideoStream m_video;		// +0x05C
	AudioStream m_audio;		// +0x184
	Timer m_timer;				// +0x210
	bool m_playing;				// +0x230
	bool m_hasData;				// +0x231
	int m_unk234;				// +0x234
	int m_unk238;				// +0x238
	void *m_decoder;			// +0x23C
	void *m_screen;				// +0x240
	BITMAPINFOHEADER m_pictureFormat;	// +0x244
	char *m_picture;			// +0x26C
	unsigned int m_pictureId;	// +0x270, "00db"
	unsigned int m_frameId;		// +0x274, "00dc"
	unsigned int m_soundId;		// +0x278, "01wb"
	float m_framesPerSecond;	// +0x27C
	int m_frame;				// +0x280
	VideoTile *m_tiles;			// +0x284
	int m_numTiles;				// +0x288
	int m_width;				// +0x28C
	int m_height;				// +0x290
	int m_unk294;				// +0x294
	int m_unk298;				// +0x298, 0x47ba70 draws the picture upside down if it is not 0
	int m_unk29C;				// +0x29C
};


void CopyPicture555(unsigned char *destination, int destinationPitch, const unsigned char *source, int sourcePitch, int width, int height);
void CopyPicture565(unsigned char *destination, int destinationPitch, const unsigned char *source, int sourcePitch, int width, int height);
void CopyPicture8888(unsigned char *destination, int destinationPitch, const unsigned char *source, int sourcePitch, int width, int height);

// name: inferred - 0x47b8c0 takes the function for the format of the texture from the table
typedef void (*CopyPictureFunction)(unsigned char *destination, int destinationPitch, const unsigned char *source, int sourcePitch, int width, int height);
extern CopyPictureFunction g_copyPicture[3];	// 0x0068bd9c

// name: inferred - expanded in the constructor of the GUI 0x43cfa0
inline Video::Video()
{
	VideoPlayer *player = new VideoPlayer;
	m_player = player;
}

#endif
