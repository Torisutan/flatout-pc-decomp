// AVI films with VP3 pictures.
// File name: inferred (0x464310 PlayVideo opens "%s.avi" with these functions).
#include "VideoPlayer.h"
#include "Application.h"
#include "Controller.h"
#include "Memory.h"
#include "RenderDevice.h"
#include "Setup.h"
#include "Sound.h"
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <string.h>

CopyPictureFunction g_copyPicture[3] = { CopyPicture555, CopyPicture565, CopyPicture8888 };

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

// FUNCTION: FLATOUT 0x0047a390
// name: inferred - opens the file and checks its header
RiffFile::RiffFile(const char *fileName) : m_file(NULL), m_valid(false)
{
	if (!FileExists(fileName, 0))
		return;
	m_file = new File(fileName, STREAM_READ | FILE_UNK8);
	m_file->Read(&m_riff, 12);
	if (m_riff.m_id != FCC('RIFF'))
		return;
	m_fileSize = m_riff.m_size + sizeof(RiffHeader);
	if (m_fileSize > m_file->GetSize())
		return;
	m_root.m_start = 12;
	m_root.m_size = m_fileSize;
	m_root.m_listType = 0;
	m_root.m_next = 12;
	m_bufferSize = 0x40000;
	m_buffer = new char[m_bufferSize];
	m_position = 12;
	m_valid = true;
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
	int position;
	while ((position = parent->m_next) < parent->GetEnd())
	{
		RiffHeader *header = ReadHeader(position);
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
bool RiffFile::GetChunk(RiffChunk *chunk, RiffChunk *parent)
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

// FUNCTION: FLATOUT 0x0047a880
// name: inferred - the sound library calls it when the stream needs samples
static signed char F_API FillStream(FSOUND_STREAM *stream, void *buffer, int size, void *player)
{
	return ((VideoPlayer *)player)->FillSound((char *)buffer, size);
}

// FUNCTION: FLATOUT 0x0047a8a0
// name: inferred - constructor, called where the GUI and 0x4a6cf0 make a player
VideoPlayer::VideoPlayer()
{
	m_file = NULL;
	m_playing = false;
	m_picture = NULL;
	m_audio.m_channel = -1;
}

// FUNCTION: FLATOUT 0x0047a8f0
// name: inferred - mono or stereo with 8 or 16 bits; a film without sound is fine as well
bool VideoPlayer::IsSoundSupported() const
{
	if (!m_audio.m_valid)
		return true;
	if ((m_audio.m_format.nChannels == 1 || m_audio.m_format.nChannels == 2) && (m_audio.m_format.wBitsPerSample == 8 || m_audio.m_format.wBitsPerSample == 16))
		return true;
	return false;
}

// FUNCTION: FLATOUT 0x0047a930
// name: inferred - cuts the picture into parts that fit into a texture, each has one to draw with and one in system memory
void VideoPlayer::CreateTiles(const BITMAPINFOHEADER *format)
{
	int textureFormat = g_renderDevice->FindTextureFormat(6, 2, 0, 10);
	unsigned int width = format->biWidth;
	unsigned int height = abs(format->biHeight);
	unsigned int maxWidth = width;
	unsigned int maxHeight = height;
	m_width = width;
	m_height = height;
	g_renderDevice->FitTextureSize(&maxWidth, &maxHeight, 0, 2);
	int numTiles = (width / maxWidth + (width % maxWidth != 0)) * (height / maxHeight + (height % maxHeight != 0));
	m_tiles = new VideoTile[numTiles];
	m_numTiles = numTiles;

	int index = 0;
	unsigned int y = 0;
	while (y < height)
	{
		unsigned int tileHeight = height - y;
		unsigned int x = 0;
		if (tileHeight > maxHeight)
			tileHeight = maxHeight;
		while (x < width)
		{
			VideoTile *tile = &m_tiles[index];
			unsigned int tileWidth = width - x;
			if (tileWidth > maxWidth)
				tileWidth = maxWidth;
			unsigned int textureWidth = tileWidth;
			unsigned int textureHeight = tileHeight;
			g_renderDevice->FitTextureSize(&textureWidth, &textureHeight, 0, 2);
			tile->m_material.m_texture = g_renderDevice->CreateTexture(NULL, textureWidth, textureHeight, 1, D3DUSAGE_DYNAMIC, textureFormat, 0, 14);
			tile->m_source = g_renderDevice->CreateTexture(NULL, textureWidth, textureHeight, 1, 0, textureFormat, 2, 14);
			tile->m_material.m_flags = 14;
			tile->m_left = x;
			tile->m_top = y;
			tile->m_right = x + tileWidth;
			tile->m_bottom = y + tileHeight;
			float scaleX = 1.0f / textureWidth;
			float scaleY = 1.0f / textureHeight;
			tile->m_coordinates[0].x = 0.5f * scaleX;
			tile->m_coordinates[0].y = 0.5f * scaleY;
			tile->m_coordinates[1].x = ((int)tileWidth + 0.5f) * scaleX;
			tile->m_coordinates[1].y = ((int)tileHeight + 0.5f) * scaleY;
			if (tile->m_source)
			{
				LockedTexture locked;
				tile->m_source->Lock(0, 0, &locked, NULL, D3DLOCK_NOSYSLOCK);
				if (locked.m_bits)
					memset(locked.m_bits, 0, tile->m_source->m_height * locked.m_pitch);
				tile->m_source->Unlock(0, 0);
			}
			x += tileWidth;
			index++;
		}
		y += tileHeight;
	}
}

// FUNCTION: FLATOUT 0x0047ac90
// name: inferred - memory for the pictures and the sound, ids of the chunks
void VideoPlayer::Prepare()
{
	if (m_video.m_valid)
	{
		m_video.AllocateFrames(m_video.m_header.dwSuggestedBufferSize);
		m_framesPerSecond = (float)m_video.m_header.dwRate / (float)m_video.m_header.dwScale;
		m_pictureFormat = m_video.m_format;
		m_pictureFormat.biSize = sizeof(m_pictureFormat);
		m_pictureFormat.biCompression = BI_RGB;
		m_pictureFormat.biBitCount = 24;
		m_pictureFormat.biPlanes = 1;
		m_pictureFormat.biSizeImage = m_pictureFormat.biWidth * m_pictureFormat.biHeight * 24 / 8;
		unsigned int size = m_pictureFormat.biSizeImage + 0x1000;
		m_picture = new char[size];
		memset(m_picture, 0, size);
	}
	if (m_audio.m_valid)
	{
		int bufferSize = 0x80000;
		if (m_audio.m_header.dwSuggestedBufferSize)
			bufferSize = m_audio.m_header.dwSuggestedBufferSize * 3;
		int numParts = (unsigned int)m_framesPerSecond;
		int partSize = (bufferSize / numParts + 3) & ~3;
		m_audio.m_buffer.Resize(partSize * numParts);
		m_audio.m_writePosition = 0;
		m_audio.m_bytesWritten = 0;
		m_audio.m_blockAlign = m_audio.m_format.nBlockAlign;
		m_audio.m_streamSize = partSize;
	}
	char pictureId[8];
	char frameId[8];
	char soundId[8];
	sprintf(pictureId, "%02ddb", m_video.m_index);
	sprintf(frameId, "%02ddc", m_video.m_index);
	sprintf(soundId, "%02dwb", m_audio.m_index);
	memcpy(&m_pictureId, pictureId, sizeof(m_pictureId));
	memcpy(&m_frameId, frameId, sizeof(m_frameId));
	memcpy(&m_soundId, soundId, sizeof(m_soundId));
	m_hasData = true;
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
		if (!m_file->GetChunk(&chunk, &m_movie))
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
			const void *data = m_file->ReadChunk(&chunk, &m_movie);
			m_video.PushFrame(data, chunk.m_size);
		}
		else if (id[0] == '0' && id[1] == m_audio.m_index + '0')
		{
			int bufferSize = m_audio.m_buffer.GetCount();
			int space = bufferSize - m_audio.m_writePosition;
			const char *data = (const char *)m_file->ReadChunk(&chunk, &m_movie);
			int size = chunk.m_size;
			if (size < space)
			{
				if (size > 0)
				{
					memcpy(m_audio.m_buffer.m_begin + m_audio.m_writePosition, data, size);
					m_audio.m_writePosition += size;
				}
			}
			else
			{
				memcpy(m_audio.m_buffer.m_begin + m_audio.m_writePosition, data, space);
				size -= space;
				m_audio.m_writePosition = 0;
				m_audio.m_bytesWritten += bufferSize;
				if (size > 0)
				{
					memcpy(m_audio.m_buffer.m_begin, data + space, size);
					m_audio.m_writePosition = size;
				}
			}
		}
		else
			m_file->SkipChunk(&m_movie, &chunk);
	}
	return true;
}

// FUNCTION: FLATOUT 0x0047b050
// name: inferred - starts the stream on a free channel
void VideoPlayer::StartSound()
{
	if (m_audio.m_valid && m_audio.m_channel == -1)
	{
		m_audio.m_channel = FSOUND_Stream_PlayEx(FSOUND_FREE, m_audio.m_stream, NULL, TRUE);
		FSOUND_SetVolume(m_audio.m_channel, 255);
		FSOUND_SetPaused(m_audio.m_channel, FALSE);
	}
}

// FUNCTION: FLATOUT 0x0047b0a0
// name: inferred - prepares the decoder and starts the sound
void VideoPlayer::Start()
{
	if (m_playing)
		return;
	ReadFrames(18);
	m_timer.Reset();
	m_frame = -1;
	if (m_video.m_valid)
	{
		InitColorConversion(-1);
		InitVideoDecoder(64, 64);
		RegisterVp3Decoder();
		m_decoder = NULL;
		m_screen = NULL;
	}
	if (m_audio.m_valid)
	{
		m_audio.m_samplesPlayed = 0;
		m_audio.m_bytesPlayed = 0;
		unsigned int mode = m_audio.m_format.nChannels == 2 ? FSOUND_STEREO | FSOUND_SIGNED : FSOUND_MONO | FSOUND_SIGNED;
		if (m_audio.m_format.wBitsPerSample == 8)
			mode |= FSOUND_8BITS;
		else
			mode |= FSOUND_16BITS;
		m_audio.m_stream = FSOUND_Stream_Create(FillStream, m_audio.m_streamSize, mode, m_audio.m_format.nSamplesPerSec, this);
	}
	m_timer.Reset();
	StartSound();
	m_playing = true;
}

// FUNCTION: FLATOUT 0x0047b170
// name: inferred - closes the decoder and the sound
void VideoPlayer::Stop()
{
	if (!m_playing)
		return;
	if (m_video.m_valid)
	{
		if (m_decoder)
		{
			CloseDecoder(m_decoder);
			m_decoder = NULL;
		}
		if (m_screen)
		{
			CloseScreen(m_screen);
			m_screen = NULL;
		}
		CloseVideoDecoder();
		CloseVp3Decoder();
		CloseColorConversion();
	}
	if (m_audio.m_valid)
	{
		FSOUND_Stream_Stop(m_audio.m_stream);
		FSOUND_Stream_Close(m_audio.m_stream);
		m_audio.m_stream = NULL;
	}
	m_playing = false;
}

// FUNCTION: FLATOUT 0x0047b1f0
// name: inferred - gives the samples that have been read, silence if there are not enough
bool VideoPlayer::FillSound(char *buffer, int size)
{
	bool playing = true;
	int samplesLeft = m_audio.m_header.dwLength - m_audio.m_samplesPlayed;
	int numSamples = size / m_audio.m_format.nBlockAlign;
	if (samplesLeft < numSamples)
		numSamples = samplesLeft;
	int bufferSize = m_audio.m_buffer.GetCount();
	int position = m_audio.m_bytesPlayed % bufferSize;
	int numBytes = numSamples * m_audio.m_blockAlign;
	int end = m_audio.m_bytesPlayed + numBytes;
	if (end > m_audio.m_bytesWritten + m_audio.m_writePosition)
		numBytes = 0;
	else
	{
		memcpy(buffer, m_audio.m_buffer.m_begin + position, numBytes);
		m_audio.m_bytesPlayed += size;
		m_audio.m_samplesPlayed += numSamples;
		if (m_audio.m_samplesPlayed >= m_audio.m_header.dwLength)
			playing = false;
	}
	if (numBytes != size)
		memset(buffer + numBytes, 0, size - numBytes);
	return playing;
}

// FUNCTION: FLATOUT 0x0047b2e0
// name: inferred - shows the next picture, returns 0 behind the last one
int VideoPlayer::Update()
{
	m_timer.Update();
	if (GetFrame() >= m_video.m_header.dwLength)
		return 0;
	ShowFrame(++m_frame);
	return 1;
}

// FUNCTION: FLATOUT 0x0047b350
// name: inferred - shows the film until it ends or a button is pressed, returns 1 for the button
int VideoPlayer::Play()
{
	g_renderDevice->SetState(2, 0);
	g_renderDevice->SetState(3, 8);
	g_renderDevice->SetState(1, 1);
	bool playing = true;
	int stopped = 0;
	Start();
	while (g_application->PumpMessages(0) && playing)
	{
		m_timer.Update();
		unsigned int frame = GetFrame();
		if (frame >= m_video.m_header.dwLength)
			break;
		if (frame != m_frame)
		{
			ShowFrame(m_frame + 1);
			g_controllerManager->Poll();
			if (g_renderDevice->BeginFrame(0.0f))
			{
				Draw();
				g_renderDevice->EndFrame();
				g_renderDevice->Present();
			}
			if (g_controllerManager->IsActionPressed(CONTROLLER_BUTTON_A) || g_controllerManager->IsActionPressed(CONTROLLER_BUTTON_START)
				|| g_controllerManager->IsActionPressed(CONTROLLER_BUTTON_EXTRA3))
			{
				playing = false;
				stopped = 1;
			}
			g_controllerManager->ClearPressed();
		}
		else
			Sleep(1);
		UpdateSound();
	}
	Stop();
	return stopped;
}

// FUNCTION: FLATOUT 0x0047b550
// name: inferred - decodes the oldest frame of the queue into m_picture, returns 0 if there is none
int VideoPlayer::DecodeFrame()
{
	m_unk238 = 1;
	if (m_video.m_numFrames < 1)
		return 0;
	VideoFrame *frame = m_video.GetFirstFrame();
	int size = frame->m_size;
	if (!size)
	{
		m_video.PopFrame();
		return 0;
	}
	BITMAPINFOHEADER format = m_video.m_format;
	char *data = frame->m_data;
	int height = abs(format.biHeight);
	if (!m_decoder)
	{
		m_decoder = CreateDecoder(data, format.biCompression);
		if (!m_decoder)
		{
			m_video.PopFrame();
			return 1;
		}
		m_decoder = SetDecoderFormat(m_decoder, data, format.biCompression, 0, abs(format.biWidth), height);
		if (!m_decoder)
		{
			m_video.PopFrame();
			return 1;
		}
		SetDecoderData(m_decoder, data);
		SetDecoderParameter(m_decoder, 1, 1);
	}
	else
		SetDecoderData(m_decoder, data);
	void *decoder = m_decoder;
	SetDecoderSize(decoder, size);

	int pixelSize = m_pictureFormat.biBitCount / 8;
	int width = m_pictureFormat.biWidth;
	int screenHeight = m_pictureFormat.biHeight;
	int start;
	if (screenHeight > 0)
	{
		start = (screenHeight - 1) * width;
		width = -width;
	}
	else
	{
		screenHeight = -screenHeight;
		start = (screenHeight - height) * width;
	}
	start *= pixelSize;
	if (!m_screen)
	{
		screenHeight = abs(screenHeight);
		m_screen = CreateScreen(m_picture + start, 3, width * pixelSize, screenHeight);
		if (!m_screen)
			return 1;
		SetScreenMode(m_screen, 0);
		SetScreenView(m_screen, 0, 0, abs(width), screenHeight);
	}
	else
	{
		SetScreen(m_screen, m_picture + start, 3, width * pixelSize, abs(screenHeight));
		SetScreenMode(m_screen, 0);
	}
	if (m_screen && decoder)
	{
		SetScreenQuality(m_screen, 0);
		DecodeToScreen(decoder, m_screen);
	}
	m_video.PopFrame();
	return 1;
}

// FUNCTION: FLATOUT 0x0047b770
// name: inferred - rows of 24 bit colors to 16 bit colors with 5 bits each
void CopyPicture555(unsigned char *destination, int destinationPitch, const unsigned char *source, int sourcePitch, int width, int height)
{
	do
	{
		unsigned short *pixel = (unsigned short *)destination;
		const unsigned char *color = source;
		int x = width;
		do
		{
			*pixel = ((((color[2] & 0xf8) << 5) + (color[1] & 0xf8)) << 2) + (color[0] >> 3);
			color += 3;
			pixel++;
		}
		while (--x);
		destination += destinationPitch;
		source += sourcePitch;
	}
	while (--height);
}

// FUNCTION: FLATOUT 0x0047b7e0
// name: inferred - as 0x47b770 with 6 bits for green
void CopyPicture565(unsigned char *destination, int destinationPitch, const unsigned char *source, int sourcePitch, int width, int height)
{
	do
	{
		unsigned short *pixel = (unsigned short *)destination;
		const unsigned char *color = source;
		int x = width;
		do
		{
			*pixel = ((((color[2] & 0xf8) << 5) + (color[1] & 0xfc)) << 3) + (color[0] >> 3);
			color += 3;
			pixel++;
		}
		while (--x);
		destination += destinationPitch;
		source += sourcePitch;
	}
	while (--height);
}

// FUNCTION: FLATOUT 0x0047b850
// name: inferred - rows of 24 bit colors to 32 bit colors
void CopyPicture8888(unsigned char *destination, int destinationPitch, const unsigned char *source, int sourcePitch, int width, int height)
{
	for (int y = 0; y < height; y++)
	{
		const unsigned char *color = source;
		unsigned char *pixel = destination;
		for (int x = 0; x < width; x++)
		{
			pixel[0] = color[0];
			pixel[1] = color[1];
			pixel[2] = color[2];
			pixel[3] = 0xff;
			color += 3;
			pixel += 4;
		}
		source += sourcePitch;
		destination += destinationPitch;
	}
}

// FUNCTION: FLATOUT 0x0047b8c0
// name: inferred - decodes a picture and copies it into the textures
int VideoPlayer::ShowFrame(int frame)
{
	m_frame = frame;
	if (!m_numTiles)
		return 0;
	ReadFrames(frame + 18);
	DecodeFrame();
	const unsigned char *picture = (const unsigned char *)m_picture;
	m_unk298 = 1;
	VideoTile *tile = m_tiles;
	int copy;
	if (tile->m_source)
	{
		switch (tile->m_source->m_format)
		{
		case 3:
		case 16:
			copy = 0;
			break;
		case 4:
			copy = 1;
			break;
		case 6:
		case 18:
			copy = 2;
			break;
		default:
			return 0;
		}
	}
	CopyPictureFunction copyPicture = g_copyPicture[copy];
	int pitch = m_pictureFormat.biWidth * 3;
	for (int i = 0; i < m_numTiles; i++, tile++)
	{
		if (tile->m_source && tile->m_material.m_texture)
		{
			int left = tile->m_left;
			int top = tile->m_top;
			int width = tile->m_right - left;
			int height = tile->m_bottom - top;
			RECT rect = { 0, 0, width, height };
			LockedTexture locked;
			tile->m_source->Lock(0, 0, &locked, &rect, 0);
			if (locked.m_bits)
				copyPicture(locked.m_bits, locked.m_pitch, picture + top * pitch + tile->m_left * 3, pitch, width, height);
			tile->m_source->Unlock(0, 0);
			tile->m_material.m_texture->Update(tile->m_source);
		}
	}
	return 1;
}

// FUNCTION: FLATOUT 0x0047ba70
// name: inferred - draws the picture over the whole screen
void VideoPlayer::Draw()
{
	Quad quad;
	quad.m_color.m_value = 0xffffffff;
	g_renderDevice->Unk40();
	float scaleX = (float)g_renderDevice->m_width / m_width;
	float scaleY = (float)g_renderDevice->m_height / m_height;
	float height = (float)g_renderDevice->m_height;
	for (int i = 0; i < m_numTiles; i++)
	{
		const VideoTile &tile = m_tiles[i];
		g_renderDevice->SetMaterial(&m_tiles[i].m_material);
		quad.m_sourceLeft = tile.m_coordinates[0].x;
		quad.m_sourceTop = tile.m_coordinates[0].y;
		quad.m_sourceRight = tile.m_coordinates[1].x;
		quad.m_sourceBottom = tile.m_coordinates[1].y;
		quad.m_left = tile.m_left * scaleX;
		quad.m_right = tile.m_right * scaleX;
		if (!m_unk298)
		{
			quad.m_top = tile.m_top * scaleY;
			quad.m_bottom = tile.m_bottom * scaleY;
		}
		else
		{
			quad.m_top = height - tile.m_top * scaleY;
			quad.m_bottom = height - tile.m_bottom * scaleY;
		}
		g_renderDevice->DrawQuad(quad);
	}
	g_renderDevice->Unk44();
}

// FUNCTION: FLATOUT 0x0047bb80
// name: inferred - destructor, closes the film and frees the player
Video::~Video()
{
	CloseFile();
	delete m_player;
	m_player = NULL;
}

// FUNCTION: FLATOUT 0x0047bc00
// name: inferred - opens a film with VP3 pictures. The list "hdrl" describes the streams, the pictures and the sound are in "movi"
int Video::Open(const char *fileName, int unk)
{
	if (!g_unk6C0018)
		return 0;
	RiffChunk headers;
	RiffChunk chunk;
	VideoPlayer *film;
	const void *data;
	unsigned int i;
	RiffFile *file = new RiffFile(fileName);
	if (!file->m_valid || file->m_type != FCC('AVI '))
		goto failed;	// evidence: all checks, also those in the loop, jump to one copy of these lines at 0x47bdce
	if (!file->FindChunk(NULL, FCC('hdrl'), true, &headers))
		goto failed;	// evidence: all checks, also those in the loop, jump to one copy of these lines at 0x47bdce
	if (!file->FindChunk(&headers, ckidMAINAVIHEADER, false, &chunk))
		goto failed;	// evidence: all checks, also those in the loop, jump to one copy of these lines at 0x47bdce
	data = file->ReadChunk(&chunk, &headers);
	film = m_player;
	film->m_header.fcc = chunk.m_id;
	film->m_header.cb = chunk.m_size;
	memcpy(&film->m_header.dwMicroSecPerFrame, data, sizeof(film->m_header) - sizeof(RiffHeader));
	film->m_video.m_valid = false;
	film->m_audio.m_valid = false;
	for (i = 0; i < film->m_header.dwStreams; i++)
	{
		RiffChunk headerChunk;
		RiffChunk formatChunk;
		AVISTREAMHEADER header;
		if (!file->FindChunk(&headers, ckidSTREAMLIST, true, &chunk))
			goto failed;	// evidence: all checks, also those in the loop, jump to one copy of these lines at 0x47bdce
		if (!file->FindChunk(&chunk, ckidSTREAMHEADER, false, &headerChunk))
			goto failed;	// evidence: all checks, also those in the loop, jump to one copy of these lines at 0x47bdce
		header.fcc = headerChunk.m_id;
		header.cb = headerChunk.m_size;
		memcpy(&header.fccType, file->ReadChunk(&headerChunk, &chunk), sizeof(header) - sizeof(RiffHeader));
		if (!file->FindChunk(&chunk, ckidSTREAMFORMAT, false, &formatChunk))
			goto failed;	// evidence: all checks, also those in the loop, jump to one copy of these lines at 0x47bdce
		if (header.fccType == streamtypeVIDEO)
		{
			film->m_video.m_index = i;
			film->m_video.m_header = header;
			film->m_video.m_valid = true;
			film->m_video.m_format = *(const BITMAPINFOHEADER *)file->ReadChunk(&formatChunk, &chunk);
			if (film->m_video.m_format.biCompression != FCC('vp31') && film->m_video.m_format.biCompression != FCC('VP31'))
				goto failed;	// evidence: all checks, also those in the loop, jump to one copy of these lines at 0x47bdce
		}
		else if (header.fccType == streamtypeAUDIO)
		{
			if (header.fccHandler)
				goto failed;	// evidence: all checks, also those in the loop, jump to one copy of these lines at 0x47bdce
			film->m_audio.m_index = i;
			film->m_audio.m_header = header;
			film->m_audio.m_valid = true;
			film->m_audio.m_format = *(const WAVEFORMATEX *)file->ReadChunk(&formatChunk, &chunk);
		}
		file->SkipChunk(&headers, &chunk);
	}
	if (file->m_root.m_next < file->m_root.GetEnd())
		file->m_root.SetNext(headers.GetEnd());
	if (!film->IsSoundSupported())
		goto failed;	// evidence: all checks, also those in the loop, jump to one copy of these lines at 0x47bdce
	film->Prepare();
	if (!file->FindChunk(NULL, FCC('movi'), true, &film->m_movie))
		goto failed;	// evidence: all checks, also those in the loop, jump to one copy of these lines at 0x47bdce
	film = m_player;
	if (film->m_video.m_valid)
		film->CreateTiles(&film->m_video.m_format);
	film->m_file = file;
	film->m_unk4 = unk;
	return 1;

failed:
	delete file;
	m_player->m_file = NULL;
	return 0;
}

// FUNCTION: FLATOUT 0x0047bf30
// name: inferred - closes only the file
void Video::CloseFile()
{
	m_player->CloseFile();
}
