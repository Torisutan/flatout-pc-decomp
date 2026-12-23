// File name: inferred (functions 0x410c80..0x4113f0 in address order).
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "Music.h"
#include "LuaTable.h"
#include "Settings.h"
#include "Sound.h"

int g_loadedPlaylist = -1;
int g_currentSong = SONG_NONE;
int g_unk6BFF4C;
int g_musicType;
int g_unk6BFF58;
FSOUND_STREAM *g_musicStream;
int g_musicChannel;
int g_musicState;
int g_unk6BFF68;
void *g_musicData;
String g_playlistTitle;
Array<Song> g_playlist;

// FUNCTION: FLATOUT 0x00410c80
// name: inferred - scales the volume setting of the current kind of music from percent to FMOD's 0..255
int GetMusicVolume()
{
	if (g_musicType == MUSIC_TITLE)
		return g_settings.m_interfaceMusicVolume * 255 / 100;
	return g_settings.m_ingameMusicVolume * 255 / 100;
}

// FUNCTION: FLATOUT 0x00410ed0
// name: inferred - reads "Title" and the songs of "Loop" from data/music/playlist_0.bed
void LoadPlaylist()
{
	const int playlist = 0;
	if (g_unk6BFF4C && g_loadedPlaylist != playlist)
	{
		char fileName[MAX_PATH];
		g_loadedPlaylist = playlist;
		sprintf(fileName, "data/music/playlist_%i.bed", playlist);
		LuaState lua("unnamed");
		lua.RunFile(fileName, 0);
		g_playlistTitle = lua.GetString("Title");
		g_playlist.Clear();
		LuaValue loop = lua.GetGlobal("Loop");
		int count = loop.GetInt("Count");
		for (int i = 0; i < count; i++)
		{
			Song song;
			song.m_file = loop[i + 1].GetString("File");
			song.m_artist = loop[i + 1].GetString("Artist");
			song.m_song = loop[i + 1].GetString("Song");
			g_playlist.Add(song);
		}
		g_currentSong = SONG_NONE;
		g_unk6BFF68 = 0;
		lua.Close();
	}
}

// FUNCTION: FLATOUT 0x00411210
// name: inferred - "Artist" of the playing song, empty when the title music or nothing plays
const char *GetCurrentArtist()
{
	if (g_currentSong < g_playlist.GetCount())
		return g_playlist[g_currentSong].m_artist.c_str();
	return "";
}

// FUNCTION: FLATOUT 0x00411260
// name: inferred - "Song" of the playing song, empty when the title music or nothing plays
const char *GetCurrentSong()
{
	if (g_currentSong < g_playlist.GetCount())
		return g_playlist[g_currentSong].m_song.c_str();
	return "";
}

// FUNCTION: FLATOUT 0x004113f0
// name: inferred - closes the stream and frees the file it plays from
void CloseMusic()
{
	if (g_musicStream)
	{
		FSOUND_SetReserved(g_musicChannel, false);
		while (!FSOUND_Stream_Close(g_musicStream))
			;
		g_musicChannel = 0;
		g_musicState = 0;
		g_musicType = 0;
		g_unk6BFF58 = 0;
		g_musicStream = 0;
		g_currentSong = SONG_NONE;
		if (g_musicData)
		{
			free(g_musicData);
			g_musicData = 0;
		}
	}
}
