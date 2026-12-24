// Lights and the lists of what is drawn in a viewport.
// File name: inferred, see Light.h.
#include "Light.h"
#include <malloc.h>
#include "Material.h"
#include "RadixSort.h"
#include "RenderDevice.h"
#include "Shader.h"
#include "Tree.h"

float Tree::s_maxDistance[2];
float Tree::s_fadeEnd[2];
float Tree::s_fadeStart[2];
float Tree::s_fadeScale[2];
const float Tree::s_farDistance[2] = {1024.0f, 256.0f};

// FUNCTION: FLATOUT 0x004f3320
// name: inferred - a white light with the range 1000 at the origin
void Light::SetDefaults()
{
	m_unkC = 1;
	m_diffuse.Set(1.0f, 1.0f, 1.0f, 1.0f);
	m_specular.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_ambient.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_range = 1000.0f;
	m_falloff = 1.0f;
	m_attenuation0 = 0.0f;
	m_attenuation1 = 1.0f;
	m_attenuation2 = 0.0f;
	m_theta = 3.1415927f;
	m_phi = 3.1415927f;
	m_unk14C = 1.0f;
	m_worldMatrix.SetIdentity();
}

// FUNCTION: FLATOUT 0x004f3420
// name: inferred - constructor
Tree::Tree()
{
	m_type = 12;
	m_far = NULL;
	m_trunk = NULL;
	m_branches = NULL;
	m_leaves = NULL;
	m_unk68 = 0;
}

// FUNCTION: FLATOUT 0x004f3460
// name: inferred - the argument is the track detail of the settings
void Tree::SetDetail(int detail)
{
	switch (detail)
	{
	case 0:
		s_fadeEnd[0] = 1.0f;
		s_fadeEnd[1] = 1.0f;
		s_fadeStart[0] = 0.0f;
		s_fadeStart[1] = 0.0f;
		s_fadeScale[0] = 255.0f;
		s_fadeScale[1] = 255.0f;
		s_maxDistance[0] = 400.0f;
		s_maxDistance[1] = 200.0f;
		break;
	case 1:
		s_fadeEnd[0] = 85.0f;
		s_fadeEnd[1] = 60.0f;
		s_fadeStart[0] = 45.0f;
		s_fadeStart[1] = 30.0f;
		s_fadeScale[0] = 6.375f;
		s_fadeScale[1] = 8.5f;
		s_maxDistance[0] = 400.0f;
		s_maxDistance[1] = 200.0f;
		break;
	default:
		s_maxDistance[0] = 1024.0f;
		s_maxDistance[1] = 256.0f;
		s_fadeEnd[0] = 180.0f;
		s_fadeEnd[1] = 100.0f;
		s_fadeStart[0] = 120.0f;
		s_fadeStart[1] = 60.0f;
		s_fadeScale[0] = 4.25f;
		s_fadeScale[1] = 6.375f;
		break;
	}
}

// FUNCTION: FLATOUT 0x004f3550
// name: inferred - see DrawnObject::Draw
void Tree::Draw(const CameraView *view, int a, DrawList *lists)
{
	int kind = m_kind;
	float distance = GetDistance(view);
	if (distance > s_maxDistance[kind])
		return;
	unsigned int nearAlpha = 255;
	unsigned int farAlpha = 0;
	DrawCall *farCall = m_far;
	float fadeStart = s_fadeStart[kind];
	if (farCall && distance > fadeStart)
	{
		farAlpha = 255;
		if (distance > s_fadeEnd[kind])
			nearAlpha = 0;
		else
			nearAlpha -= (unsigned int)((distance - fadeStart) * s_fadeScale[kind]);
		farAlpha -= nearAlpha;
	}
	if (nearAlpha)
	{
		if (m_trunk)
		{
			DrawEntry entry;
			entry.m_call = m_trunk;
			entry.m_place = NULL;
			entry.m_distance = 0.0f;
			entry.m_unkC = 0;
			lists[TREE_LAYER_TRUNK].Add(entry);
		}
		if (m_branches)
		{
			DrawEntry entry;
			entry.m_call = m_branches;
			entry.m_place = NULL;
			entry.m_distance = distance;
			entry.m_unkC = (nearAlpha << 24) | 0xFFFFFF;
			lists[kind + TREE_LAYER_BRANCHES].Add(entry);
		}
		if (m_leaves)
		{
			DrawEntry entry;
			entry.m_call = m_leaves;
			entry.m_place = this;
			entry.m_distance = distance;
			entry.m_unkC = nearAlpha << 24;
			lists[kind + TREE_LAYER_LEAVES].Add(entry);
		}
	}
	if (farAlpha > 0)
	{
		DrawEntry entry;
		entry.m_call = farCall;
		entry.m_place = NULL;
		entry.m_distance = distance;
		entry.m_unkC = farAlpha << 24;
		lists[kind + TREE_LAYER_FAR].Add(entry);
	}
}

// FUNCTION: FLATOUT 0x004f3730
// name: inferred - only the part for great distances
void Tree::DrawFar(const CameraView *view, DrawList *lists) const
{
	float distance = GetDistance(view);
	if (distance > s_farDistance[m_kind])
		return;
	if (m_far)
	{
		DrawEntry entry;
		entry.m_call = m_far;
		entry.m_place = NULL;
		entry.m_distance = distance;
		entry.m_unkC = 0xFF000000;
		lists[m_kind + TREE_LAYER_FAR].Add(entry);
	}
}

// FUNCTION: FLATOUT 0x004f37f0
// name: inferred - constructor
DrawLists::DrawLists()
{
	for (int i = 0; i < NUM_DRAW_LAYERS; i++)
		m_lists[i].Allocate(8192);
	m_entries.Reserve(512);
}

// FUNCTION: FLATOUT 0x004f38a0
// name: inferred - empties all buffers
void DrawLists::Clear()
{
	for (int i = 0; i < NUM_DRAW_LAYERS; i++)
		m_lists[i].Clear();
}

// FUNCTION: FLATOUT 0x004f38c0
// name: inferred - sorts by distance, color, vertices and material, so that the material changes as seldom as possible
void DrawLists::DrawLayer(int layer)
{
	if (m_lists[layer].m_begin == m_lists[layer].m_end)
		return;
	m_place = this;
	m_entries.Clear();
	unsigned int count = m_lists[layer].GetCount();
	Material *current = NULL;
	DrawEntry **entries = (DrawEntry **)_alloca(count * sizeof(DrawEntry *));
	unsigned int *keys = (unsigned int *)_alloca(count * sizeof(unsigned int));
	float *distances = (float *)keys;
	DrawEntry *next = m_lists[layer].m_begin;
	unsigned int i;
	for (i = 0; i < count; i++)
	{
		entries[i] = next;
		distances[i] = next->m_distance;
		next++;
	}
	RadixSort(distances, (void **)entries, count, 0);

	Material *materials[MAX_SORTED_MATERIALS];
	unsigned int numMaterials = 0;
	for (i = 0; i < count; i++)
	{
		Material *material = entries[i]->m_call->m_material;
		if (!material->m_sortKey)
		{
			materials[numMaterials++] = material;
			unsigned int key = numMaterials & (MAX_SORTED_MATERIALS - 1);
			if (material->m_texture)
				key |= material->m_texture->m_unk18 << 10;
			if (material->m_shader)
				key |= material->m_shader->m_priority << 24;
			else
				key |= 2 << 24;
			material->m_sortKey = key;
		}
	}
	for (i = 0; i < count; i++)
		keys[i] = entries[i]->m_unkC & 0xFFFF0001;
	RadixSort(keys, (void **)entries, count, 0);
	for (i = 0; i < count; i++)
		keys[i] = (unsigned int)entries[i]->m_call->m_vertexBuffer;
	RadixSort(keys, (void **)entries, count, 0);
	for (i = 0; i < count; i++)
		keys[i] = entries[i]->m_call->m_material->m_sortKey;
	RadixSort(keys, (void **)entries, count, 0);
	for (i = 0; i < numMaterials; i++)
		materials[i]->m_sortKey = 0;

	for (i = 0; i < count; i++)
	{
		DrawEntry *entry = entries[i];
		DrawCall *call = entry->m_call;
		if (call->m_material != current)
		{
			if (m_entries.m_end != m_entries.m_begin)
			{
				DrawEntries(current);
				m_entries.Clear();
			}
			current = call->m_material;
		}
		m_entries.Add(entry);
	}
	if (m_entries.m_end != m_entries.m_begin)
		DrawEntries(current);
	m_entries.Clear();
	m_lists[layer].Clear();
}

// FUNCTION: FLATOUT 0x004f3c30
// name: inferred - the same as 0x4f38c0, the material is changed while it draws (0x4f6da0)
void DrawLists::DrawLayer2(int layer)
{
	if (m_lists[layer].m_begin == m_lists[layer].m_end)
		return;
	m_place = this;
	m_entries.Clear();
	unsigned int count = m_lists[layer].GetCount();
	Material *current = NULL;
	DrawEntry **entries = (DrawEntry **)_alloca(count * sizeof(DrawEntry *));
	unsigned int *keys = (unsigned int *)_alloca(count * sizeof(unsigned int));
	float *distances = (float *)keys;
	DrawEntry *next = m_lists[layer].m_begin;
	unsigned int i;
	for (i = 0; i < count; i++)
	{
		entries[i] = next;
		distances[i] = next->m_distance;
		next++;
	}
	RadixSort(distances, (void **)entries, count, 0);

	Material *materials[MAX_SORTED_MATERIALS];
	unsigned int numMaterials = 0;
	for (i = 0; i < count; i++)
	{
		Material *material = entries[i]->m_call->m_material;
		if (!material->m_sortKey)
		{
			materials[numMaterials++] = material;
			unsigned int key = numMaterials & (MAX_SORTED_MATERIALS - 1);
			if (material->m_texture)
				key |= material->m_texture->m_unk18 << 10;
			if (material->m_shader)
				key |= material->m_shader->m_priority << 24;
			else
				key |= 2 << 24;
			material->m_sortKey = key;
		}
	}
	for (i = 0; i < count; i++)
		keys[i] = entries[i]->m_unkC & 0xFFFF0001;
	RadixSort(keys, (void **)entries, count, 0);
	for (i = 0; i < count; i++)
		keys[i] = (unsigned int)entries[i]->m_call->m_vertexBuffer;
	RadixSort(keys, (void **)entries, count, 0);
	for (i = 0; i < count; i++)
		keys[i] = entries[i]->m_call->m_material->m_sortKey;
	RadixSort(keys, (void **)entries, count, 0);
	for (i = 0; i < numMaterials; i++)
		materials[i]->m_sortKey = 0;

	for (i = 0; i < count; i++)
	{
		DrawEntry *entry = entries[i];
		DrawCall *call = entry->m_call;
		if (call->m_material != current)
		{
			if (m_entries.m_end != m_entries.m_begin)
			{
				DrawEntries2(current);
				m_entries.Clear();
			}
			current = call->m_material;
		}
		m_entries.Add(entry);
	}
	if (m_entries.m_end != m_entries.m_begin)
		DrawEntries2(current);
	m_entries.Clear();
	m_lists[layer].Clear();
}

// FUNCTION: FLATOUT 0x004f3fa0
// name: inferred - from far to near, but the materials of a shader stay together; 0x4f6ed0 draws them
void DrawLists::DrawTransparent(int layer)
{
	if (m_lists[layer].m_begin == m_lists[layer].m_end)
		return;
	RenderDevice *device = g_renderDevice;
	unsigned int count = m_lists[layer].GetCount();
	DrawEntry **entries = (DrawEntry **)_alloca(count * sizeof(DrawEntry *));
	unsigned int *keys = (unsigned int *)_alloca(count * sizeof(unsigned int));
	float *distances = (float *)keys;
	DrawEntry *next = m_lists[layer].m_begin;
	unsigned int i;
	for (i = 0; i < count; i++)
	{
		entries[i] = next;
		distances[i] = next->m_distance;
		next++;
	}
	RadixSort(distances, (void **)entries, count, 1);

	Material *materials[MAX_SORTED_MATERIALS];
	unsigned int numMaterials = 0;
	for (i = 0; i < count; i++)
	{
		Material *material = entries[i]->m_call->m_material;
		unsigned int key = material->m_sortKey;
		if (!key)
		{
			materials[numMaterials++] = material;
			key = (material->m_unk88 << 24) | numMaterials;
			material->m_sortKey = key;
		}
		keys[i] = key;
	}
	RadixSort(keys, (void **)entries, count, 0);
	for (i = 0; i < numMaterials; i++)
		materials[i]->m_sortKey = 0;

	m_entries.Clear();
	Material *current = NULL;
	device->ResetWorldMatrix();
	m_place = NULL;
	for (i = 0; i < count; i++)
	{
		DrawEntry *entry = entries[i];
		DrawCall *call = entry->m_call;
		if (call->m_material != current)
		{
			if (m_entries.m_end != m_entries.m_begin)
			{
				DrawTransparentEntries(current);
				m_entries.Clear();
			}
			current = call->m_material;
		}
		m_entries.Add(entry);
	}
	if (m_entries.m_end != m_entries.m_begin)
		DrawTransparentEntries(current);
	m_entries.Clear();
	device->SetState(3, 4);
	m_lists[layer].Clear();
}

// FUNCTION: FLATOUT 0x004f4290
// name: inferred - from far to near
void DrawLists::DrawFarToNear(int layer)
{
	if (m_lists[layer].m_begin == m_lists[layer].m_end)
		return;
	m_place = this;
	m_entries.Clear();
	unsigned int count = m_lists[layer].GetCount();
	Material *current = NULL;
	DrawEntry **entries = (DrawEntry **)_alloca(count * sizeof(DrawEntry *));
	float *distances = (float *)_alloca(count * sizeof(float));
	DrawEntry *next = m_lists[layer].m_begin;
	unsigned int i;
	for (i = 0; i < count; i++)
	{
		entries[i] = next;
		distances[i] = next->m_distance;
		next++;
	}
	RadixSort(distances, (void **)entries, count, 1);
	for (i = 0; i < count; i++)
	{
		DrawEntry *entry = entries[i];
		DrawCall *call = entry->m_call;
		if (call->m_material != current)
		{
			if (m_entries.GetCount())
			{
				DrawEntries(current);
				m_entries.Clear();
			}
			current = call->m_material;
		}
		m_entries.Add(entry);
	}
	if (m_entries.GetCount())
		DrawEntries(current);
	m_entries.Clear();
	m_lists[layer].Clear();
}

// FUNCTION: FLATOUT 0x004f5680
// name: inferred - everything with the same material and without a matrix
void DrawLists::DrawWithMaterial(int layer, Material *material)
{
	if (m_lists[layer].m_begin == m_lists[layer].m_end)
		return;
	m_place = this;
	m_entries.Clear();
	unsigned int count = m_lists[layer].GetCount();
	DrawEntry **entries = (DrawEntry **)_alloca(count * sizeof(DrawEntry *));
	unsigned int *keys = (unsigned int *)_alloca(count * sizeof(unsigned int));
	DrawEntry *next = m_lists[layer].m_begin;
	unsigned int i;
	for (i = 0; i < count; i++)
	{
		entries[i] = next;
		keys[i] = (unsigned int)next->m_call->m_vertexBuffer;
		next++;
	}
	m_lists[layer].Clear();
	RadixSort(keys, (void **)entries, count, 0);
	RenderDevice *device = g_renderDevice;
	device->ResetWorldMatrix();
	device->BeginMaterial(material);
	device->BeginPass(0);
	for (i = 0; i < count; i++)
		device->Draw(entries[i]->m_call, 0);
	device->EndMaterial();
}

// FUNCTION: FLATOUT 0x004f5780
// name: inferred - everything with the same material in two passes, the first one from far to near with other values of the material
void DrawLists::DrawTransparentWithMaterial(Material *material, int layer)
{
	if (m_lists[layer].m_begin == m_lists[layer].m_end)
		return;
	m_place = this;
	m_entries.Clear();
	unsigned int count = m_lists[layer].GetCount();
	DrawEntry **entries = (DrawEntry **)_alloca(count * sizeof(DrawEntry *));
	float *distances = (float *)_alloca(count * sizeof(float));
	DrawEntry *next = m_lists[layer].m_begin;
	unsigned int i;
	for (i = 0; i < count; i++)
	{
		entries[i] = next;
		distances[i] = next->m_distance;
		next++;
	}
	m_lists[layer].Clear();
	RadixSort(distances, (void **)entries, count, 0);
	RenderDevice *device = g_renderDevice;
	device->ResetWorldMatrix();
	int unk18 = material->m_unk18;
	int unk14 = material->m_unk14;
	material->m_unk18 = 0xC0;
	material->m_unk14 = 0;
	material->m_flags = (material->m_flags & ~2) | 0x40;
	device->SetState(3, 4);
	device->BeginMaterial(material);
	device->BeginPass(0);
	for (i = 0; i < count; i++)
		device->Draw(entries[i]->m_call, entries[i]->m_unkC);
	device->EndMaterial();
	material->m_unk18 = unk18;
	material->m_unk14 = unk14;
	material->m_flags |= 2;
	device->SetState(3, 2);
	device->BeginMaterial(material);
	device->BeginPass(0);
	for (i = count; i > 0; i--)
		device->Draw(entries[i - 1]->m_call, entries[i - 1]->m_unkC);
	device->EndMaterial();
	device->SetState(3, 4);
}

// FUNCTION: FLATOUT 0x004f59e0
// name: inferred - the same as 0x4f38c0 for parts with bones
void DrawLists::DrawSkins(int layer)
{
	if (m_lists[layer].m_begin == m_lists[layer].m_end)
		return;
	m_entries.Clear();
	unsigned int count = m_lists[layer].GetCount();
	Material *current = NULL;
	DrawEntry **entries = (DrawEntry **)_alloca(count * sizeof(DrawEntry *));
	unsigned int *keys = (unsigned int *)_alloca(count * sizeof(unsigned int));
	float *distances = (float *)keys;
	DrawEntry *next = m_lists[layer].m_begin;
	unsigned int i;
	for (i = 0; i < count; i++)
	{
		entries[i] = next;
		distances[i] = next->m_distance;
		next++;
	}
	RadixSort(distances, (void **)entries, count, 0);

	Material *materials[MAX_SORTED_MATERIALS];
	unsigned int numMaterials = 0;
	for (i = 0; i < count; i++)
	{
		Material *material = entries[i]->m_call->m_material;
		if (!material->m_sortKey)
		{
			materials[numMaterials++] = material;
			unsigned int key = numMaterials & (MAX_SORTED_MATERIALS - 1);
			if (material->m_texture)
				key |= material->m_texture->m_unk18 << 10;
			if (material->m_shader)
				key |= material->m_shader->m_priority << 24;
			else
				key |= 2 << 24;
			material->m_sortKey = key;
		}
	}
	for (i = 0; i < count; i++)
		keys[i] = entries[i]->m_unkC & 0xFFFF0001;
	RadixSort(keys, (void **)entries, count, 0);
	for (i = 0; i < count; i++)
		keys[i] = (unsigned int)entries[i]->m_call->m_vertexBuffer;
	RadixSort(keys, (void **)entries, count, 0);
	for (i = 0; i < count; i++)
		keys[i] = entries[i]->m_call->m_material->m_sortKey;
	RadixSort(keys, (void **)entries, count, 0);
	for (i = 0; i < numMaterials; i++)
		materials[i]->m_sortKey = 0;

	for (i = 0; i < count; i++)
	{
		DrawEntry *entry = entries[i];
		DrawCall *call = entry->m_call;
		if (call->m_material != current)
		{
			if (m_entries.m_end != m_entries.m_begin)
			{
				DrawSkinEntries(current);
				m_entries.Clear();
			}
			current = call->m_material;
		}
		m_entries.Add(entry);
	}
	if (m_entries.m_end != m_entries.m_begin)
		DrawSkinEntries(current);
	m_entries.Clear();
	m_lists[layer].Clear();
}

// FUNCTION: FLATOUT 0x004f5d50
// name: inferred - one of four materials in place of that of the part, selected by its type
void DrawLists::DrawWithMaterials(int layer, Material *materials)
{
	if (m_lists[layer].m_begin == m_lists[layer].m_end)
		return;
	unsigned int count = m_lists[layer].GetCount();
	DrawEntry **entries = (DrawEntry **)_alloca(count * sizeof(DrawEntry *));
	unsigned int *keys = (unsigned int *)_alloca(count * sizeof(unsigned int));
	DrawEntry *next = m_lists[layer].m_begin;
	unsigned int i;
	for (i = 0; i < count; i++)
	{
		entries[i] = next;
		keys[i] = (next->m_call->m_material->m_unk8C << 26) | ((unsigned int)next->m_place >> 6);
		next++;
	}
	RadixSort(keys, (void **)entries, count, 0);
	m_place = this;
	m_entries.Clear();
	Material *material = NULL;
	int type = 40;
	for (i = 0; i < count; i++)
	{
		DrawEntry *entry = entries[i];
		DrawCall *call = entry->m_call;
		if (call->m_material->m_unk8C != type)
		{
			if (m_entries.m_end != m_entries.m_begin)
			{
				DrawEntries(material);
				m_entries.Clear();
			}
			type = call->m_material->m_unk8C;
			switch (type)
			{
			case 0:
				material = &materials[0];
				break;
			case 3:
			case 4:
				material = &materials[1];
				break;
			case 1:
				material = &materials[2];
				break;
			case 2:
				material = &materials[3];
				break;
			}
		}
		m_entries.Add(entry);
	}
	if (m_entries.m_end != m_entries.m_begin)
		DrawEntries(material);
	m_entries.Clear();
	m_lists[layer].Clear();
}

// FUNCTION: FLATOUT 0x004f5f80
// name: inferred - one of two materials with the texture of the part
void DrawLists::DrawWithTextures(int layer, Material *materials)
{
	if (m_lists[layer].m_begin == m_lists[layer].m_end)
		return;
	unsigned int count = m_lists[layer].GetCount();
	DrawEntry **entries = (DrawEntry **)_alloca(count * sizeof(DrawEntry *));
	unsigned int *keys = (unsigned int *)_alloca(count * sizeof(unsigned int));
	DrawEntry *next = m_lists[layer].m_begin;
	unsigned int i;
	for (i = 0; i < count; i++)
	{
		entries[i] = next;
		keys[i] = (unsigned int)next->m_place;
		next++;
	}
	RadixSort(keys, (void **)entries, count, 0);
	for (i = 0; i < count; i++)
		keys[i] = (unsigned int)entries[i]->m_call->m_material->m_texture;
	RadixSort(keys, (void **)entries, count, 0);
	m_entries.Clear();
	m_place = this;
	Texture *texture = NULL;
	Material *material = NULL;
	int type = 40;
	for (i = 0; i < count; i++)
	{
		DrawEntry *entry = entries[i];
		DrawCall *call = entry->m_call;
		if (call->m_material->m_texture != texture || call->m_material->m_unk8C != type)
		{
			if (m_entries.m_end != m_entries.m_begin)
			{
				DrawEntries(material);
				m_entries.Clear();
			}
			Material *source = call->m_material;
			texture = source->m_texture;
			type = source->m_unk8C;
			switch (type)
			{
			case 0:
				material = &materials[0];
				break;
			case 3:
			case 4:
				material = &materials[1];
				break;
			}
			material->m_texture = texture;
			if (source->m_flags & 1)
				material->m_flags |= 1;
			else
				material->m_flags &= ~1;
		}
		m_entries.Add(entry);
	}
	if (m_entries.m_end != m_entries.m_begin)
		DrawEntries(material);
	m_entries.Clear();
	m_lists[layer].Clear();
}

// FUNCTION: FLATOUT 0x004f6c10
// name: inferred - draws the collected entries with one material
void DrawLists::DrawEntries(Material *material)
{
	RenderDevice *device = g_renderDevice;
	int numPasses = device->BeginMaterial(material);
	for (int pass = 0; pass < numPasses; pass++)
	{
		device->BeginPass(pass);
		for (DrawEntry **next = m_entries.Begin(); next != m_entries.End(); next++)
		{
			DrawEntry *entry = *next;
			if (entry->m_place != m_place)
			{
				m_place = entry->m_place;
				if (m_place)
					device->SetWorldMatrix(*(const Matrix *)m_place);
				else
					device->ResetWorldMatrix();
			}
			device->Draw(entry->m_call, entry->m_unkC & 0xFFFF0001);
		}
	}
	device->EndMaterial();
}

// FUNCTION: FLATOUT 0x004f6cf0
// name: inferred - the same with the matrices of bones
void DrawLists::DrawSkinEntries(Material *material)
{
	RenderDevice *device = g_renderDevice;
	int numPasses = device->BeginMaterial(material);
	for (int pass = 0; pass < numPasses; pass++)
	{
		device->BeginPass(pass);
		for (DrawEntry **next = m_entries.Begin(); next != m_entries.End(); next++)
		{
			DrawEntry *entry = *next;
			entry->m_call->m_bones = (const BoneMatrices *)entry->m_place;
			device->Draw(entry->m_call, entry->m_unkC & 0xFFFF0001);
		}
	}
	device->EndMaterial();
}

// FUNCTION: FLATOUT 0x004f6da0
// name: inferred - the same as 0x4f6c10, a material with the flag 0x2000 gets other values meanwhile
void DrawLists::DrawEntries2(Material *material)
{
	int unk14 = material->m_unk14;
	int flags = material->m_flags;
	int unk18 = material->m_unk18;
	if (flags & 0x2000)
	{
		material->m_unk14 = 0;
		material->m_flags = (flags & ~2) | 0x40;
		material->m_unk18 = 0x40;
	}
	RenderDevice *device = g_renderDevice;
	int numPasses = device->BeginMaterial(material);
	for (int pass = 0; pass < numPasses; pass++)
	{
		device->BeginPass(pass);
		for (DrawEntry **next = m_entries.Begin(); next != m_entries.End(); next++)
		{
			DrawEntry *entry = *next;
			if (entry->m_place != m_place)
			{
				m_place = entry->m_place;
				if (m_place)
					device->SetWorldMatrix(*(const Matrix *)m_place);
				else
					device->ResetWorldMatrix();
			}
			device->Draw(entry->m_call, entry->m_unkC & 0xFFFF0001);
		}
	}
	device->EndMaterial();
	material->m_unk14 = unk14;
	material->m_flags = flags;
	material->m_unk18 = unk18;
}

// FUNCTION: FLATOUT 0x004f6ed0
// name: inferred - see 0x4f5780, for the collected entries
void DrawLists::DrawTransparentEntries(Material *material)
{
	RenderDevice *device = g_renderDevice;
	int unk18 = material->m_unk18;
	int unk14 = material->m_unk14;
	material->m_unk18 = 0xC0;
	material->m_unk14 = 0;
	material->m_flags = (material->m_flags & ~2) | 0x40;
	device->SetState(3, 4);
	int numPasses = device->BeginMaterial(material);
	int pass;
	for (pass = 0; pass < numPasses; pass++)
	{
		device->BeginPass(pass);
		for (int i = m_entries.GetCount() - 1; i >= 0; i--)
		{
			DrawEntry *entry = m_entries[i];
			if (entry->m_place != m_place)
			{
				m_place = entry->m_place;
				if (m_place)
					device->SetWorldMatrix(*(const Matrix *)m_place);
				else
					device->ResetWorldMatrix();
			}
			device->Draw(entry->m_call, entry->m_unkC & 0xFFFF0001);
		}
	}
	device->EndMaterial();
	material->m_unk18 = unk18;
	material->m_unk14 = unk14;
	material->m_flags |= 2;
	device->SetState(3, 2);
	numPasses = device->BeginMaterial(material);
	for (pass = 0; pass < numPasses; pass++)
	{
		device->BeginPass(pass);
		for (DrawEntry **next = m_entries.Begin(); next != m_entries.End(); next++)
		{
			DrawEntry *entry = *next;
			if (entry->m_place != m_place)
			{
				m_place = entry->m_place;
				if (m_place)
					device->SetWorldMatrix(*(const Matrix *)m_place);
				else
					device->ResetWorldMatrix();
			}
			device->Draw(entry->m_call, entry->m_unkC & 0xFFFF0001);
		}
	}
	device->EndMaterial();
}
