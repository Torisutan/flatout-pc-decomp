// File name: inferred (functions 0x410c80..0x4113f0 in address order).
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include "Music.h"
#include "File.h"
#include "LuaTable.h"
#include "Settings.h"
#include "Sound.h"

const char *g_playlistFile = "data/music/playlist_0.bed";
int g_loadedPlaylist = -1;
int g_musicVolume = 255;
float g_musicFadeTime = 1.0f;
Timer g_musicTimer;
int g_currentSong = SONG_NONE;
int g_unk6BFF4C;
int g_titleMusicPlayed;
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

// FUNCTION: FLATOUT 0x00410cb0
// name: inferred - loads the whole file and plays it as a stream from memory
void StartMusic(const char *fileName, int type)
{
	g_musicType = type;
	File file(fileName, 9);
	int size = file.GetSize();
	char *data = (char *)malloc(size);
	file.Read(data, size);
	file.Close();
	g_musicStream = FSOUND_Stream_Open(data, 0x88002, 0, size);
	g_musicData = data;
	g_musicChannel = FSOUND_Stream_Play(FSOUND_FREE, g_musicStream);
	FSOUND_SetReserved(g_musicChannel, true);
	g_musicVolume = GetMusicVolume();
	FSOUND_SetVolumeAbsolute(g_musicChannel, g_musicVolume);
	g_musicState = MUSIC_PLAYING;
}

// FUNCTION: FLATOUT 0x00410da0
// name: inferred - called once per frame: follows the volume setting, fades out or waits for a stream that is still being opened
void UpdateMusic()
{
	switch (g_musicState)
	{
	case MUSIC_PLAYING:
		g_musicVolume = GetMusicVolume();
		FSOUND_SetVolumeAbsolute(g_musicChannel, g_musicVolume);
		FSOUND_IsPlaying(g_musicChannel);
		break;
	case MUSIC_FADING:
		g_musicTimer.Update();
		if ((int)g_musicTimer.m_time > 0)
		{
			float volume = 1.0f - (int)g_musicTimer.m_time / g_musicFadeTime;
			if (volume >= 0.0f)
				FSOUND_SetVolumeAbsolute(g_musicChannel, (int)(g_musicVolume * volume));
			else
				CloseMusic();
		}
		break;
	case MUSIC_OPENING:
		{
			int state = FSOUND_Stream_GetOpenState(g_musicStream);
			if (state == -1 || state == -3)
				CloseMusic();
			else if (state == 0)
			{
				g_musicChannel = FSOUND_Stream_Play(FSOUND_FREE, g_musicStream);
				FSOUND_SetReserved(g_musicChannel, true);
				g_musicVolume = GetMusicVolume();
				FSOUND_SetVolumeAbsolute(g_musicChannel, g_musicVolume);
				g_musicState = MUSIC_PLAYING;
			}
		}
		break;
	}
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

// FUNCTION: FLATOUT 0x004112b0
// name: inferred - plays the title music, the first time it also picks the song the playlist starts with
void StartTitleMusic()
{
	if (g_unk6BFF4C && g_currentSong != -1)
	{
		CloseMusic();
		StartMusic(g_playlistTitle.c_str(), MUSIC_TITLE);
		g_currentSong = -1;
		if (!g_titleMusicPlayed)
		{
			g_titleMusicPlayed = 1;
			unsigned int random = time(NULL) & 0xFFFF;
			g_unk6BFF68 = random % g_playlist.GetCount();
		}
	}
}

// FUNCTION: FLATOUT 0x00411350
// name: inferred - plays the next song of the playlist
void PlayPlaylist()
{
	if (g_unk6BFF4C)
	{
		if ((unsigned int)g_unk6BFF68 >= g_playlist.GetCount())
			g_unk6BFF68 = 0;
		const char *fileName = g_playlist[g_unk6BFF68].m_file.c_str();
		CloseMusic();
		StartMusic(fileName, MUSIC_PLAYLIST);
		g_currentSong = g_unk6BFF68;
		g_unk6BFF68 = (g_unk6BFF68 + 1) % g_playlist.GetCount();
	}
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
