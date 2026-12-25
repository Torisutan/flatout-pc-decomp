// File name: inferred, see Texture.h.
#include <stdlib.h>
#include <string.h>
#include "Texture.h"
#include "File.h"
#include "Memory.h"
#include "RenderDevice.h"

TextureManager *g_textureManager;
char g_sharedTextureDirectory[MAX_PATH];
char g_textureDirectory[MAX_PATH];

// FUNCTION: FLATOUT 0x004efc70
// name: inferred - looks for the file itself, then with the extension dds
bool TextureFileExists(const char *name)
{
	if (FileExists(name, 0))
		return true;
	char path[MAX_PATH];
	strcpy(path, name);
	int length = strlen(path);
	if (length > 3)
	{
		path[length - 3] = 'd';
		path[length - 2] = 'd';
		path[length - 1] = 's';
		if (FileExists(path, 0))
			return true;
	}
	return false;
}

// FUNCTION: FLATOUT 0x004efce0
// name: inferred - empty groups, no directories
TextureManager::TextureManager()
{
	g_sharedTextureDirectory[0] = '\0';
	g_textureDirectory[0] = '\0';
}

// FUNCTION: FLATOUT 0x004efd10
// name: inferred - only the lists are cleared, the textures stay
TextureManager::~TextureManager()
{
}

// FUNCTION: FLATOUT 0x004efd60
// name: inferred - where Load looks first
void TextureManager::SetDirectory(const char *directory)
{
	if (directory)
	{
		int length;
		for (length = 0; length < MAX_PATH; length++)
		{
			char c = directory[length];
			if (!c)
				break;
			g_textureDirectory[length] = tolower(c);
		}
		if (length > 0)
		{
			if (g_textureDirectory[length - 1] != '/' && g_textureDirectory[length - 1] != '\\')
				g_textureDirectory[length++] = '/';
			g_textureDirectory[length] = '\0';
		}
		else
			g_textureDirectory[0] = '\0';
	}
	else
		g_textureDirectory[0] = '\0';
}

// FUNCTION: FLATOUT 0x004efdd0
// name: inferred - where Load looks second
void TextureManager::SetSharedDirectory(const char *directory)
{
	if (directory)
	{
		int length;
		for (length = 0; length < MAX_PATH; length++)
		{
			char c = directory[length];
			if (!c)
				break;
			g_sharedTextureDirectory[length] = tolower(c);
		}
		if (length > 0)
		{
			if (g_sharedTextureDirectory[length - 1] != '/' && g_sharedTextureDirectory[length - 1] != '\\')
				g_sharedTextureDirectory[length++] = '/';
			g_sharedTextureDirectory[length] = '\0';
		}
		else
			g_sharedTextureDirectory[0] = '\0';
	}
	else
		g_sharedTextureDirectory[0] = '\0';
}

// FUNCTION: FLATOUT 0x004efe40
// name: inferred - from the two directories or by its own path, a texture of the group is used again
Texture *TextureManager::Load(const char *path, int group, int flags)
{
	char name[MAX_PATH];
	char texturePath[MAX_PATH];
	char sharedPath[MAX_PATH];
	GetFileName(path, name, true);
	texturePath[0] = '\0';
	sharedPath[0] = '\0';
	if (g_textureDirectory[0])
	{
		int length;
		for (length = 0; length < MAX_PATH; length++)
		{
			texturePath[length] = g_textureDirectory[length];
			if (!texturePath[length])
				break;
		}
		for (int i = 0; i < MAX_PATH; i++)
		{
			texturePath[length] = name[i];
			if (!texturePath[length])
				break;
			length++;
		}
	}
	if (g_sharedTextureDirectory[0])
	{
		int length;
		for (length = 0; length < MAX_PATH; length++)
		{
			sharedPath[length] = g_sharedTextureDirectory[length];
			if (!sharedPath[length])
				break;
		}
		for (int i = 0; i < MAX_PATH; i++)
		{
			sharedPath[length] = name[i];
			if (!sharedPath[length])
				break;
			length++;
		}
	}
	RenderDevice *device = g_renderDevice;
	if (texturePath[0])
	{
		Texture *texture = Find(group, texturePath);
		if (texture)
			return texture;
		if (TextureFileExists(texturePath))
		{
			texture = device->LoadTexture(texturePath, flags);
			m_groups[group].m_textures.Add(texture);
			return texture;
		}
	}
	if (sharedPath[0])
	{
		Texture *texture = Find(group, sharedPath);
		if (texture)
			return texture;
		if (TextureFileExists(sharedPath))
		{
			texture = device->LoadTexture(sharedPath, flags);
			m_groups[group].m_textures.Add(texture);
			return texture;
		}
	}
	for (int n = 0; n < MAX_PATH; n++)
	{
		name[n] = tolower(path[n]);
		if (!name[n])
			break;
	}
	Texture *texture = Find(group, name);
	if (texture)
		return texture;
	if (!TextureFileExists(name))
		FatalError("Cannot find texture %s", name);
	texture = device->LoadTexture(name, flags);
	m_groups[group].m_textures.Add(texture);
	m_groups[group].m_sorted = 0;
	return texture;
}

// FUNCTION: FLATOUT 0x004f0130
// name: inferred - compares the names without case
Texture *TextureManager::Find(int group, const char *name)
{
	LinkedList<Texture *> &textures = m_groups[group].m_textures;
	for (ListNode<Texture *> *node = textures.m_next; node != &textures; node = node->m_next)
	{
		if (!stricmp(name, node->m_item->m_name.c_str()))
			return node->m_item;
	}
	return NULL;
}

// FUNCTION: FLATOUT 0x004f0190
// name: inferred - loads the next texture of the group that is not loaded, the result is always 0
int TextureManager::UploadNext(int group)
{
	TextureGroup &textures = m_groups[group];
	if (!textures.m_sorted)
		SortGroup(group);
	int result = 0;
	for (ListNode<Texture *> *node = textures.m_textures.m_next; node != &textures.m_textures; node = node->m_next)
	{
		Texture *texture = node->m_item;
		if (!(texture->m_flags & 1))
		{
			RenderDevice *device = g_renderDevice;
			int flags = texture->m_loadFlags;
			device->ReloadTexture(texture, texture->m_name.c_str(), flags);
			break;
		}
	}
	return result;
}

// FUNCTION: FLATOUT 0x004f0200
// name: inferred - gives up all textures of a group
void TextureManager::ReleaseGroup(int group)
{
	for (ListNode<Texture *> *node = m_groups[group].m_textures.m_next; node != &m_groups[group].m_textures; node = node->m_next)
		node->m_item->Release();
	m_groups[group].m_textures.Clear();
	m_groups[group].m_sorted = 0;
}

// FUNCTION: FLATOUT 0x004f0270
// name: inferred - for qsort, by name without case
int __cdecl CompareTextures(const void *a, const void *b)
{
	const Texture *first = *(const Texture *const *)a;
	const Texture *second = *(const Texture *const *)b;
	return stricmp(first->m_name.c_str(), second->m_name.c_str());
}

// FUNCTION: FLATOUT 0x004f02c0
// name: inferred - by name
void TextureManager::SortGroup(int group)
{
	Texture *textures[MAX_GROUP_TEXTURES];
	int count = 0;
	TextureGroup &sorted = m_groups[group];
	for (ListNode<Texture *> *node = sorted.m_textures.m_next; node != &sorted.m_textures; node = node->m_next)
		textures[count++] = node->m_item;
	qsort(textures, count, sizeof(Texture *), CompareTextures);
	sorted.m_textures.Clear();
	for (int i = 0; i < count; i++)
		sorted.m_textures.Add(textures[i]);
	sorted.m_sorted = 1;
}
