// Music streams and the playlist.
// File name: inferred (functions 0x410c80..0x4113f0 share the globals below).
#ifndef MUSIC_H
#define MUSIC_H

#include <string>
#include "Array.h"
#include "FMOD.h"

// name: inferred - 0x4112b0 (only used for the title music) passes 1, 0x411350 (next song of the playlist) passes 2
enum
{
	MUSIC_TITLE = 1,
	MUSIC_PLAYLIST = 2
};

enum
{
	SONG_NONE = -2		// name: inferred - value of g_currentSong when nothing plays, 0x4112b0 sets -1 for the title music
};

// name: inferred - an entry of "Loop" in data/music/playlist_%i.bed, members are named after the fields that 0x410ed0 reads
struct Song
{
	std::string m_file;		// +0x00
	std::string m_artist;	// +0x1C
	std::string m_song;		// +0x38
};

extern int g_currentSong;	// 0x0068b698
extern int g_musicType;	// 0x006bff54
extern int g_unk6BFF58;	// 0x006bff58
extern FSOUND_STREAM *g_musicStream;	// 0x006bff5c
extern int g_musicChannel;	// 0x006bff60
extern int g_musicState;	// 0x006bff64
extern void *g_musicData;	// 0x006bff6c
extern Array<Song> g_playlist;	// 0x006c012c

int GetMusicVolume();
const char *GetCurrentArtist();
const char *GetCurrentSong();
void UpdateMusic();	// 0x00410da0
void StartTitleMusic();	// 0x004112b0
void CloseMusic();

#endif
