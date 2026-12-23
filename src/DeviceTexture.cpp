// File name: inferred, see DeviceTexture.h.
#include "DeviceTexture.h"

BlockList<DeviceTexture *> g_deviceTextures;
int g_textureMemory;

// FUNCTION: FLATOUT 0x0050adc0
// name: inferred - releases the Direct3D objects of all textures and empties the list
void ReleaseTextures()
{
	if (g_deviceTextures.m_count)
	{
		for (ListNode<DeviceTexture *> *node = g_deviceTextures.m_next; node != &g_deviceTextures; node = node->m_next)
		{
			DeviceTexture *texture = node->m_item;
			if (texture->m_texture)
			{
				switch (texture->m_unk8)
				{
				case TEXTURE_FLAT:
					texture->m_texture->Release();
					break;
				case TEXTURE_UNK2:
				case TEXTURE_UNK3:
				case TEXTURE_CUBE:
					texture->m_texture->Release();
					break;
				}
				texture->m_texture = NULL;
				g_textureMemory -= texture->m_size;
			}
		}
		g_deviceTextures.Clear();
	}
}
