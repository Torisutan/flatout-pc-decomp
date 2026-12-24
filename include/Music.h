// Music streams and the playlist.
// File name: inferred (functions 0x410c80..0x4113f0 share the globals below).
#ifndef MUSIC_H
#define MUSIC_H

#include "Array.h"
#include "FMOD.h"
#include "GameString.h"
#include "Timer.h"

// name: inferred - 0x4112b0 (only used for the title music) passes 1, 0x411350 (next song of the playlist) passes 2
enum
{
	MUSIC_TITLE = 1,
	MUSIC_PLAYLIST = 2
};

// name: inferred - values of g_musicState, see 0x410da0
enum
{
	MUSIC_STOPPED = 0,
	MUSIC_PLAYING = 1,
	MUSIC_FADING = 2,
	MUSIC_OPENING = 3,
	MUSIC_PAUSED = 4	// see 0x452470
};

enum
{
	SONG_NONE = -2		// name: inferred - value of g_currentSong when nothing plays, 0x4112b0 sets -1 for the title music
};

// name: inferred - an entry of "Loop" in data/music/playlist_%i.bed, members are named after the fields that 0x410ed0 reads
struct Song
{
	String m_file;		// +0x00
	String m_artist;	// +0x1C
	String m_song;		// +0x38
};

// functions the compiler made for the struct
// INSTANCE: FLATOUT 0x00411470 ??0Song@@QAE@ABU0@@Z
// INSTANCE: FLATOUT 0x004111a0 ??1Song@@QAE@XZ

extern const char *g_playlistFile;	// 0x0068b6a0
extern int g_loadedPlaylist;	// 0x0068b690
extern int g_musicVolume;	// 0x0068b694
extern float g_musicFadeTime;	// 0x0068b69c, in ms
extern Timer g_musicTimer;	// 0x006c0138, runs while the music fades
extern int g_currentSong;	// 0x0068b698
extern int g_unk6BFF4C;	// 0x006bff4c
extern int g_titleMusicPlayed;	// 0x006bff50
extern int g_musicType;	// 0x006bff54
extern int g_unk6BFF58;	// 0x006bff58
extern FSOUND_STREAM *g_musicStream;	// 0x006bff5c
extern int g_musicChannel;	// 0x006bff60
extern int g_musicState;	// 0x006bff64
extern int g_unk6BFF68;	// 0x006bff68
extern void *g_musicData;	// 0x006bff6c
extern String g_playlistTitle;	// 0x00694ac4, 0x4112b0 plays the file of this name
extern Array<Song> g_playlist;	// 0x006c012c

int GetMusicVolume();
void StartMusic(const char *fileName, int type);
void LoadPlaylist();
const char *GetCurrentArtist();
const char *GetCurrentSong();
void UpdateMusic();
void StartTitleMusic();
void PlayPlaylist();
void CloseMusic();

// name: inferred - expanded in 0x452470, stops the music while the race is paused
inline void PauseMusic(int pause)
{
	if (g_musicState == MUSIC_PLAYING)
	{
		if (pause == 1)
		{
			FSOUND_SetPaused(g_musicChannel, true);
			g_musicState = MUSIC_PAUSED;
		}
	}
	else if (g_musicState == MUSIC_PAUSED)
	{
		if (pause == 0)
		{
			FSOUND_SetPaused(g_musicChannel, false);
			g_musicState = MUSIC_PLAYING;
		}
	}
}

#endif
