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

#define FSOUND_FREE -1	// name: sdk - picks any free channel

extern "C"
{
signed char F_API FSOUND_Stream_Close(FSOUND_STREAM *stream);	// 0x005fd983
signed char F_API FSOUND_StopSound(int channel);	// 0x005ff7ed
signed char F_API FSOUND_SetPaused(int channel, signed char paused);	// 0x005ffb20
signed char F_API FSOUND_SetReserved(int channel, signed char reserved);	// 0x005ffc05
signed char F_API FSOUND_SetVolume(int channel, int vol);	// 0x005fff6f
int F_API FSOUND_PlaySoundEx(int channel, FSOUND_SAMPLE *sptr, FSOUND_DSPUNIT *dsp, signed char startpaused);	// 0x006006cf
signed char F_API FSOUND_Sample_SetMinMaxDistance(FSOUND_SAMPLE *sptr, float min, float max);	// 0x00600e4f
void F_API FSOUND_Update();	// 0x00602140
void F_API FSOUND_SetSFXMasterVolume(int volume);	// 0x006022be
}

#endif
