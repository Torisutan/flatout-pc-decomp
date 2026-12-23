// The part of the FMOD 3 interface that written functions use.
// The FMOD headers are not among our assets: names and signatures are those of the public FMOD 3 API, each address was identified by
// what the code there does with its arguments and by the number of argument bytes it removes.
// File name: inferred.
#ifndef FMOD_H
#define FMOD_H

#define F_API __stdcall

typedef struct FSOUND_SAMPLE FSOUND_SAMPLE;
typedef struct FSOUND_STREAM FSOUND_STREAM;
typedef struct FSOUND_DSPUNIT FSOUND_DSPUNIT;
typedef struct FMUSIC_MODULE FMUSIC_MODULE;

#define F_CALLBACKAPI __stdcall

#define FSOUND_FREE -1	// name: sdk - picks any free channel
#define FSOUND_UNMANAGED -2	// name: sdk - a sample that FMOD does not free by itself
#define FSOUND_ALL -3	// name: sdk - all channels

// name: sdk - bits of the mode, 0x47b0a0 puts them together from the format of the sound
#define FSOUND_8BITS	0x00000008
#define FSOUND_16BITS	0x00000010
#define FSOUND_MONO		0x00000020
#define FSOUND_STEREO	0x00000040
#define FSOUND_SIGNED	0x00000100
#define FSOUND_LOOP_NORMAL	0x00000002
#define FSOUND_2D		0x00002000
#define FSOUND_LOADMEMORY	0x00008000
#define FSOUND_NONBLOCKING	0x01000000

typedef signed char (F_CALLBACKAPI *FSOUND_STREAMCALLBACK)(FSOUND_STREAM *stream, void *buff, int len, void *userdata);

extern "C"
{
FSOUND_STREAM * F_API FSOUND_Stream_Create(FSOUND_STREAMCALLBACK callback, int length, unsigned int mode, int samplerate, void *userdata);	// 0x005ff2fd
int F_API FSOUND_Stream_PlayEx(int channel, FSOUND_STREAM *stream, FSOUND_DSPUNIT *dsp, signed char startpaused);	// 0x005ff465
signed char F_API FSOUND_Stream_Stop(FSOUND_STREAM *stream);	// 0x005fd06c
signed char F_API FSOUND_Stream_Close(FSOUND_STREAM *stream);	// 0x005fd983
signed char F_API FSOUND_StopSound(int channel);	// 0x005ff7ed
signed char F_API FSOUND_SetPaused(int channel, signed char paused);	// 0x005ffb20
FSOUND_SAMPLE * F_API FSOUND_Sample_Load(int index, const char *name_or_data, unsigned int mode, int offset, int length);	// 0x00601d63
unsigned int F_API FSOUND_Sample_GetLength(FSOUND_SAMPLE *sptr);	// 0x0060132f
signed char F_API FSOUND_Sample_GetDefaults(FSOUND_SAMPLE *sptr, int *deffreq, int *defvol, int *defpan, int *defpri);	// 0x0060130f
signed char F_API FSOUND_Sample_SetMode(FSOUND_SAMPLE *sptr, unsigned int mode);	// 0x00601760
FMUSIC_MODULE * F_API FMUSIC_LoadSongEx(const char *name_or_data, int offset, int length, unsigned int mode, const int *samplelist, int samplelistnum);	// 0x006031e6
int F_API FMUSIC_GetOpenState(FMUSIC_MODULE *mod);	// 0x00602c9e
signed char F_API FMUSIC_FreeSong(FMUSIC_MODULE *mod);	// 0x00602e0c
FSOUND_SAMPLE * F_API FMUSIC_GetSample(FMUSIC_MODULE *mod, int sampno);	// 0x00602c0b
signed char F_API FSOUND_SetReserved(int channel, signed char reserved);	// 0x005ffc05
signed char F_API FSOUND_SetFrequency(int channel, int freq);	// 0x005ff898
signed char F_API FSOUND_SetCurrentPosition(int channel, unsigned int offset);	// 0x005ffd22
signed char F_API FSOUND_SetVolume(int channel, int vol);	// 0x005ffe78
signed char F_API FSOUND_SetVolumeAbsolute(int channel, int vol);	// 0x005fff6f
int F_API FSOUND_PlaySound(int channel, FSOUND_SAMPLE *sptr);	// 0x00600756
signed char F_API FSOUND_Sample_SetDefaults(FSOUND_SAMPLE *sptr, int deffreq, int defvol, int defpan, int defpri);	// 0x00601250
void F_API FSOUND_3D_Listener_SetAttributes(const float *pos, const float *vel, float fx, float fy, float fz, float tx, float ty, float tz);	// 0x0060321e
void F_API FSOUND_3D_Listener_SetCurrent(int current, int numlisteners);	// 0x0060335f
signed char F_API FSOUND_3D_SetAttributes(int channel, const float *pos, const float *vel);	// 0x0060338d
int F_API FSOUND_PlaySoundEx(int channel, FSOUND_SAMPLE *sptr, FSOUND_DSPUNIT *dsp, signed char startpaused);	// 0x006006cf
signed char F_API FSOUND_Sample_SetMinMaxDistance(FSOUND_SAMPLE *sptr, float min, float max);	// 0x00600e4f
FSOUND_STREAM * F_API FSOUND_Stream_Open(const char *name_or_data, unsigned int mode, int offset, int length);	// 0x005ff338
int F_API FSOUND_Stream_Play(int channel, FSOUND_STREAM *stream);	// 0x005ff709
signed char F_API FSOUND_IsPlaying(int channel);	// 0x005ffe32, 0x40fa10 compares the result with true
int F_API FSOUND_Stream_GetOpenState(FSOUND_STREAM *stream);	// 0x005fd22b
void F_API FSOUND_Close();	// 0x00601fab
signed char F_API FSOUND_SetOutput(int outputtype);	// 0x00601e0e
int F_API FSOUND_GetOutput();	// 0x006021b9
int F_API FSOUND_GetNumDrivers();	// 0x006021ef
const char * F_API FSOUND_GetDriverName(int id);	// 0x00602217
signed char F_API FSOUND_SetDriver(int driver);	// 0x00601e8d
void F_API FSOUND_SetSpeakerMode(unsigned int speakermode);	// 0x00602287
signed char F_API FSOUND_SetMinHardwareChannels(int min);	// 0x00601f17, stores +0xAE4
signed char F_API FSOUND_SetMaxHardwareChannels(int max);	// 0x00601f61, stores +0xAE8
signed char F_API FSOUND_SetHWND(void *hwnd);	// 0x00601eeb
signed char F_API FSOUND_Init(int mixrate, int maxsoftwarechannels, unsigned int flags);	// 0x00602343
signed char F_API FSOUND_Stream_SetBufferSize(int ms);	// 0x005fd2d4, at least 50
void F_API FSOUND_Update();	// 0x00602140
void F_API FSOUND_SetSFXMasterVolume(int volume);	// 0x006022be
}

#endif
