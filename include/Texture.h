// The textures of the game, in groups that are loaded and freed together.
// File name: inferred (0x4efce0..0x4f02c0 work on the same object).
#ifndef TEXTURE_H
#define TEXTURE_H

#include <windows.h>
#include <ctype.h>
#include "Material.h"
#include "LinkedList.h"

enum
{
	NUM_TEXTURE_GROUPS = 16,
	MAX_GROUP_TEXTURES = 1024
};

extern "C" int tolower(int c);	// 0x005ea5c5

// name: inferred
struct TextureGroup
{
	LinkedList<Texture *> m_textures;	// +0x00
	int m_sorted;			// +0x10, 0x4f0190 sorts the group by name when it is 0
};

// name: inferred - UploadTextures 0x463ea0 calls UploadNext for every texture of group 0
class TextureManager
{
public:
	TextureManager();
	~TextureManager();
	Texture *Load(const char *path, int group, int flags);
	Texture *Find(int group, const char *name);
	int UploadNext(int group);
	void ReleaseGroup(int group);
	void SortGroup(int group);

	static void SetDirectory(const char *directory);
	static void SetSharedDirectory(const char *directory);

	TextureGroup m_groups[NUM_TEXTURE_GROUPS];	// +0x00
};

extern TextureManager *g_textureManager;	// 0x006c5234

// name: inferred - called only by 0x4ca150, which is compiled without optimization. The copy lies in Car.cpp, the first file that uses it
// INSTANCE: FLATOUT 0x0041ee40 ?GetTextureManager@@YAPAVTextureManager@@XZ
inline TextureManager *GetTextureManager() { return g_textureManager; }

extern char g_textureDirectory[MAX_PATH];		// 0x006bdbb8, searched first
extern char g_sharedTextureDirectory[MAX_PATH];	// 0x006bdcc0, searched second

#endif
