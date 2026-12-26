// Drawing of a scene with its light and shadows.
// File name: inferred, see SceneRenderer.h.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "SceneRenderer.h"
#include "Application.h"
#include "DeviceBuffers.h"
#include "Setup.h"
#include "Game.h"
#include "Race.h"
#include "RaceLoop.h"
#include "RadixSort.h"
#include "RenderDevice.h"
#include "Flares.h"
#include "CarLights.h"
#include "ParticleSystem.h"
#include "SkidMarks.h"
#include "TrackNodes.h"
#include "TrackObject.h"
#include "Tree.h"
#include "Settings.h"

int SceneRenderer::s_count;
float SceneRenderer::s_plantEnd = 60.0f;
float SceneRenderer::s_plantStart = 30.0f;
float SceneRenderer::s_plantScale = 1.0f / 30.0f;
int SceneRenderer::s_unk68BDB8 = 255;
int SceneRenderer::s_unk68BDBC = 1;
Vector2 SceneRenderer::s_circle[256];
DrawCall SceneRenderer::s_plantCall;
PlantSettings *SceneRenderer::s_plants;
float SceneRenderer::s_plantHeights[NUM_PLANT_KINDS][NUM_PLANT_SIZES];
float SceneRenderer::s_plantWidths[NUM_PLANT_KINDS][NUM_PLANT_SIZES];
float SceneRenderer::s_plantMaxWidth = 0.5f;
PlantRange SceneRenderer::s_plantX;
PlantRange SceneRenderer::s_plantY;
PlantRange SceneRenderer::s_plantZ;
Vector3 SceneRenderer::s_plantSways[16];
float SceneRenderer::s_plantCorners[5] = { 0.0f, 0.25f, 0.5f, 0.75f, 1.0f };

// FUNCTION: FLATOUT 0x0047bf60
// name: inferred - constructor
SceneRenderer::SceneRenderer()
{
	Tree::SetDetail(g_settings.m_trackDetail);
	m_nodes = NULL;
	m_unk198 = 1;
	InitPlants();
	m_numViewports = 1;
	m_drawLists = NULL;
	m_maxVisible = 0;
}

// FUNCTION: FLATOUT 0x0047bff0
// name: inferred - destructor
SceneRenderer::~SceneRenderer()
{
	s_count--;
	delete[] m_drawLists;
}

// FUNCTION: FLATOUT 0x0047c0b0
// name: inferred - makes the buffers for the shadows
void SceneRenderer::SetNumViewports(int count)
{
	m_numViewports = count;
	m_drawLists = new DrawLists[count];
}

// FUNCTION: FLATOUT 0x0047c120
// name: inferred - gives the device the viewport and the camera, but an angle of view of its own, nearly 83 degrees
void SceneRenderer::SetFixedView(int index, const CameraView *view)
{
	RenderDevice *device = g_renderDevice;
	float ratio = GetAspectRatio(device, m_numViewports);
	ViewVolume volume;
	volume.SetPerspective(1.4486198f, 1.0f / ratio, view->m_nearClipping, view->m_farClipping);
	const RaceViewport &viewport = g_race->m_viewports[index];
	device->SetViewport(viewport.m_x, viewport.m_y, viewport.m_width, viewport.m_height, index);
	device->SetCameraMatrix(view->m_worldMatrix);
	device->SetProjection(volume);
}

// FUNCTION: FLATOUT 0x0047c200
// name: inferred - takes the light, the colors, the nodes and the plants of the scene
void SceneRenderer::SetScene(Scene *scene)
{
	m_unk150[2] = scene->m_sunColor;
	m_unk150[0] = scene->m_ambientColor;
	m_unk150[1] = scene->m_ambientBlack;
	m_unk150[3] = scene->m_specularColor;
	m_light.m_diffuse.Set(m_unk150[2].x, m_unk150[2].y, m_unk150[2].z, 1.0f);
	m_light.m_ambient = Vector4(0.0f, 0.0f, 0.0f, 0.0f);
	m_light.m_specular = Vector4(0.0f, 0.0f, 0.0f, 0.0f);
	m_light.m_falloff = 1.0f;
	m_light.m_attenuation0 = 0.0f;
	m_light.m_attenuation1 = 1.0f;
	m_light.m_attenuation2 = 0.0f;
	m_light.m_unk14C = scene->m_sunIntensity;
	m_light.m_matrix = scene->m_lightMatrix;
	m_light.m_worldMatrix = scene->m_lightMatrix;
	m_light.m_range = 1000.0f;
	m_nodes = &scene->m_nodes;
	SetPlants(&scene->m_plants);
}

// FUNCTION: FLATOUT 0x0047c390
// name: inferred - lists what the camera sees and tells the cars whether it looks at them from the inside
void SceneRenderer::FindVisible(int index, const CameraView *view)
{
	Race *race = g_race;
	if (race)
	{
		RaceScreen *screen = g_raceScreens->m_screens[index];
		ViewSelection *selection = screen->m_unk340;
		Car *car = NULL;
		if (selection->m_player)
			car = selection->m_player->m_unk33C ? NULL : selection->m_player->m_car;
		int type = -1;
		if (selection == screen->m_unk344 || selection == screen->m_unk348)
			type = selection->GetCamera()->m_position->GetType();
		m_insideCars[index] = type == 3 ? car : NULL;
		int i;
		for (i = 0; i < race->GetNumPlayers(); i++)
			m_unk1BC[index][i] = 0;
		for (i = 0; i < race->GetNumPlayers(); i++)
		{
			Car *other = race->GetPlayer(i)->m_car;
			if (other)
			{
				int mode = 1;
				if (other == car && type == 3)
					mode = 2;
				other->SetViewMode(mode);
			}
		}
	}
	m_visible.Clear();
	float scale = 256.0f;
	if (m_numViewports > 1)
		scale = 128.0f;
	m_nodes->FindAllVisible(view, (VisibleSector **)&m_visible.m_end, scale / (float)tan(view->m_fov * 0.5f));
	if (m_visible.GetCount() > m_maxVisible)
		m_maxVisible = m_visible.GetCount();
}

// FUNCTION: FLATOUT 0x0047c570
// name: inferred - draws a race, every layer for each viewport before the next layer
void SceneRenderer::DrawRace(CameraView **views, int drawArrows, const float *fovScales)
{
	int numViewports = m_numViewports;
	RenderDevice *device = g_renderDevice;
	m_viewport = -1;
	float ratio = GetAspectRatio(device, numViewports);
	float fovs[4];
	int i;
	for (i = 0; i < numViewports; i++)
	{
		CameraView *view = views[i];
		if (fovScales)
		{
			fovs[i] = view->m_fov;
			view->m_fov *= fovScales[i];
			view->m_aspectRatio = ((fovScales[i] - 1.0f) * 0.5f + 1.0f) * ratio;
		}
		else
			view->m_aspectRatio = ratio;
		view->m_unk11C = atanf(view->m_fov * 0.5f) * 1.2820513f;
		view->m_volume.SetPerspective(view->m_fov, 1.0f / view->m_aspectRatio, view->m_nearClipping, view->m_farClipping);
	}
	device->Unk80();
	device->SetSun(&m_light, 0);
	device->SetLight(m_unk150[1], m_unk150[0]);
	device->SetUnk6C4B40(m_unk150[3]);
	device->SetState(8, 0);
	device->SaveRenderTarget();
	device->SetState(2, 0);
	device->SetState(3, 8);
	for (CarShadow **shadow = g_carShadows.Begin(); shadow != g_carShadows.End(); shadow++)
		(*shadow)->DrawTexture();
	if (g_scene->m_flares)
		g_scene->m_flares->Unk4c7500(views[0], m_drawLists, &m_visible);
	device->RestoreRenderTarget();
	g_displayAdapter->Clear(0, 1.0f, CLEAR_DEPTH);
	device->SetState(2, 1);
	device->SetState(3, 4);
	device->ResetWorldMatrix();
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		g_scene->DrawSky(views[i], g_race->GetTime());
	}

	Scene *scene = g_scene;
	Image *shadowMap = scene->m_shadowMap;
	TrackCollision *collision = scene->m_collision;
	for (i = 0; i < numViewports; i++)
	{
		CameraView *view = views[i];
		SetViewport(i, view);
		FindVisible(i, view);
		DrawLists *lists = &m_drawLists[i];
		lists->Clear();
		VisibleSector *visible = (VisibleSector *)m_visible.m_begin;
		int count = m_visible.GetCount();
		for (int j = 0; j < count; j++)
		{
			SceneNode *node = visible->m_node;
			if (node->m_unk4 == 1)
			{
				ObjectNode *object = (ObjectNode *)node;
				ObjectState *state = object->m_state;
				if (state)
				{
					if (state->m_unk0 && shadowMap)
						state->FindShadow(collision, shadowMap);
					object->m_unkC = (state->m_unk2 << 8 | state->m_unk1) << 16 | 1;
				}
			}
			else if (node->m_unk4 == 6)
			{
				TrackModel *drawn = (TrackModel *)node;
				ObjectState *state = drawn->m_state;
				if (state)
				{
					if (state->m_unk0 && shadowMap)
						state->FindShadow(collision, shadowMap);
					drawn->m_unkC = (state->m_unk2 << 8 | state->m_unk1) << 16 | 1;
				}
			}
			node->Draw(view, visible->m_planes, lists->m_lists);
			visible++;
		}
	}
	for (i = 0; i < numViewports; i++)
	{
		CameraView *view = views[i];
		SetViewport(i, view);
		for (CarShadow **shadow = g_carShadows.Begin(); shadow != g_carShadows.End(); shadow++)
			(*shadow)->Draw(view, 63, m_drawLists[i].m_lists);
	}
	device->SetState(2, 1);
	device->SetState(3, 4);
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawLayer(3);
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawLayer(0);
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawWithMaterial(10, scene->m_objects->m_trunkMaterials[0]);
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawLayer(2);
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawLayer(1);
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawSkins(SKIN_LAYER);
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		DrawSkidMarks(&scene->m_unkDE0, views[i]);
	}
	device->ResetWorldMatrix();
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawLayer(4);
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		DrawList &list = m_drawLists[i].m_lists[18];
		if (list.m_begin != list.m_end)
			list.Clear();
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawLayer(5);
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawTransparent(19);
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawFarTrees(16, scene->m_objects->m_farTreeMaterials[1]);
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawFarTrees(15, scene->m_objects->m_farTreeMaterials[0]);
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawTransparentWithMaterial(scene->m_objects->m_branchMaterials[1], 12);
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawTransparentWithMaterial(scene->m_objects->m_branchMaterials[0], 11);
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawLeaves(14, scene->m_objects->m_leafMaterials[1]);
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawLeaves(13, scene->m_objects->m_leafMaterials[0]);
	}
	for (i = 0; i < numViewports; i++)
	{
		CameraView *view = views[i];
		SetViewport(i, view);
		if (m_unk198)
			m_drawLists[i].DrawTransparent(6);
		else
			m_drawLists[i].DrawLayer2(6);
	}
	for (i = 0; i < numViewports; i++)
	{
		CameraView *view = views[i];
		SetViewport(i, view);
		TrackObjects *objects = scene->m_objects;
		if (objects && !objects->m_wires.IsEmpty())
			DrawWires(objects->m_wires, view, &scene->m_unkF20);
	}
	for (i = 0; i < numViewports; i++)
	{
		CameraView *view = views[i];
		SetViewport(i, view);
		m_drawLists[i].DrawFarToNear(7);
	}
	for (i = 0; i < numViewports; i++)
	{
		CameraView *view = views[i];
		SetViewport(i, view);
		DrawLamps(view);
	}
	for (i = 0; i < numViewports; i++)
	{
		CameraView *view = views[i];
		SetViewport(i, view);
		DrawPlants(view, device, view->m_nearClipping);
	}
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawLayer(8);
	}
	for (i = 0; i < numViewports; i++)
	{
		CameraView *view = views[i];
		SetViewport(i, view);
		g_particleRenderer.Draw(view, &scene->m_unkE80, view->m_nearClipping, m_insideCars[i]);
	}
	g_particleRenderer.ChooseDetail();
	for (i = 0; i < numViewports; i++)
	{
		SetViewport(i, views[i]);
		m_drawLists[i].DrawLayer(9);
	}
	device->DrawLines();
	device->SetState(2, 0);
	device->SetState(3, 8);
	device->SetState(8, 0);
	for (i = 0; i < numViewports; i++)
	{
		CameraView *view = views[i];
		SetViewport(i, view);
		if (scene->m_flares)
			scene->m_flares->Draw(view);
	}
	device->Flush(3);
	device->ResetWorldMatrix();
	if (drawArrows)
	{
		for (i = 0; i < numViewports; i++)
		{
			SetFixedView(i, views[i]);
			g_race->m_viewports[i].m_player->DrawArrow();
		}
	}
	if (fovScales)
	{
		for (i = 0; i < numViewports; i++)
		{
			views[i]->m_fov = fovs[i];
			views[i]->m_aspectRatio = ratio;
		}
	}
	device->SetViewport(0, 0, device->m_width, device->m_height, -1);
}

// FUNCTION: FLATOUT 0x0047e080
// name: inferred - draws the scene for the menu: the first camera looks, every viewport gets its lists
void SceneRenderer::Draw(CameraView **views)
{
	int time = g_application->m_timer.m_time;
	int numViewports = m_numViewports;
	m_viewport = -1;
	RenderDevice *device = g_renderDevice;
	float ratio = GetAspectRatio(device, numViewports);
	CameraView *view = views[0];
	view->m_aspectRatio = ratio;
	view->m_unk11C = atanf(view->m_fov * 0.5f) * 1.2820513f;
	view->m_volume.SetPerspective(view->m_fov, 1.0f / view->m_aspectRatio, view->m_nearClipping, view->m_farClipping);
	device->Unk80();
	device->SetSun(&m_light, 0);
	device->SetLight(m_unk150[1], m_unk150[0]);
	device->SetUnk6C4B40(m_unk150[3]);
	device->SetState(8, 0);
	device->SaveRenderTarget();
	device->SetState(2, 0);
	device->SetState(3, 8);
	for (CarShadow **shadow = g_carShadows.Begin(); shadow != g_carShadows.End(); shadow++)
		(*shadow)->DrawTexture();
	device->RestoreRenderTarget();
	g_displayAdapter->Clear(0, 1.0f, CLEAR_COLOR | CLEAR_DEPTH);
	device->SetState(2, 1);
	device->SetState(3, 4);
	device->ResetWorldMatrix();
	m_viewport = 0;
	device->SetViewport(0, 0, device->m_width, device->m_height, -1);
	device->SetCameraMatrix(view->m_worldMatrix);
	device->SetProjection(view->m_volume);
	g_scene->DrawSky(view, time);

	Scene *scene = g_scene;
	Image *shadowMap = scene->m_shadowMap;
	TrackCollision *collision = scene->m_collision;
	for (int i = 0; i < numViewports; i++)
	{
		FindVisible(i, view);
		DrawLists *lists = &m_drawLists[i];
		lists->Clear();
		VisibleSector *visible = (VisibleSector *)m_visible.m_begin;
		int count = m_visible.GetCount();
		for (int j = 0; j < count; j++)
		{
			SceneNode *node = visible->m_node;
			if (node->m_unk4 == 1)
			{
				ObjectNode *object = (ObjectNode *)node;
				ObjectState *state = object->m_state;
				if (state)
				{
					if (state->m_unk0 && shadowMap)
						state->FindShadow(collision, shadowMap);
					object->m_unkC = (state->m_unk2 << 8 | state->m_unk1) << 16 | 1;
				}
			}
			else if (node->m_unk4 == 6)
			{
				TrackModel *drawn = (TrackModel *)node;
				ObjectState *state = drawn->m_state;
				if (state)
				{
					if (state->m_unk0 && shadowMap)
						state->FindShadow(collision, shadowMap);
					drawn->m_unkC = (state->m_unk2 << 8 | state->m_unk1) << 16 | 1;
				}
			}
			node->Draw(view, visible->m_planes, lists->m_lists);
			visible++;
		}
	}

	DrawLists *lists = m_drawLists;
	for (CarShadow **next = g_carShadows.Begin(); next != g_carShadows.End(); next++)
		(*next)->Draw(view, 63, lists->m_lists);
	device->SetState(2, 1);
	device->SetState(3, 4);
	lists->DrawLayer(3);
	lists->DrawLayer(0);
	lists->DrawWithMaterial(10, scene->m_objects->m_trunkMaterials[0]);
	lists->DrawLayer(2);
	lists->DrawLayer(1);
	lists->DrawSkins(SKIN_LAYER);
	DrawSkidMarks(&scene->m_unkDE0, view);
	device->ResetWorldMatrix();
	lists->DrawLayer(4);
	lists->DrawLayer(5);
	lists->DrawTransparent(19);
	lists->DrawFarTrees(16, scene->m_objects->m_farTreeMaterials[1]);
	lists->DrawFarTrees(15, scene->m_objects->m_farTreeMaterials[0]);
	lists->DrawTransparentWithMaterial(scene->m_objects->m_branchMaterials[1], 12);
	lists->DrawTransparentWithMaterial(scene->m_objects->m_branchMaterials[0], 11);
	lists->DrawLeaves(14, scene->m_objects->m_leafMaterials[1]);
	lists->DrawLeaves(13, scene->m_objects->m_leafMaterials[0]);
	if (m_unk198)
		lists->DrawTransparent(6);
	else
		lists->DrawLayer2(6);
	if (scene->m_objects && !scene->m_objects->m_wires.IsEmpty())
		DrawWires(scene->m_objects->m_wires, view, &scene->m_unkF20);
	lists->DrawFarToNear(7);
	DrawPlants(view, device, view->m_nearClipping);
	lists = m_drawLists;
	lists->DrawLayer(8);
	g_particleRenderer.Draw(view, &scene->m_unkE80, view->m_nearClipping, NULL);
	g_particleRenderer.ChooseDetail();
	lists->DrawLayer(9);
	device->DrawLines();
	device->SetState(2, 0);
	device->SetState(3, 8);
	device->SetState(8, 0);
	device->Flush(3);
	device->SetViewport(0, 0, device->m_width, device->m_height, -1);
}

// FUNCTION: FLATOUT 0x0047e5f0
// name: inferred - distances of the plants by the track detail; the first object also fills the tables
void SceneRenderer::InitPlants()
{
	if (s_count == 0)
	{
		if (g_settings.m_trackDetail >= 0 && g_settings.m_trackDetail <= 1)
		{
			m_plantEnd = 80.0f;
			m_plantStart = 50.0f;
		}
		else
		{
			m_plantEnd = 150.0f;
			m_plantStart = 100.0f;
		}
		s_plantEnd = m_plantEnd;
		s_plantStart = m_plantStart;
		s_unk68BDB8 = 255;
		s_plantScale = 1.0f / (s_plantEnd - s_plantStart);
		s_unk68BDBC = 1;
		for (int i = 0; i < 256; i++)
		{
			float angle = i * (6.2831855f / 256.0f);
			s_circle[i].x = cosf(angle);
			s_circle[i].y = sinf(angle);
		}
		s_plantCall.m_format = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
		s_plantCall.m_vertexSize = sizeof(SpriteVertex);
		s_plantCall.m_primitiveType = D3DPT_TRIANGLELIST;
	}
	s_count++;
}

// FUNCTION: FLATOUT 0x0047e6d0
// name: inferred - sizes and steps for the plants of a scene
void SceneRenderer::SetPlants(PlantSettings *plants)
{
	s_plantMaxWidth = 0.0f;
	s_plants = plants;
	s_plantCall.m_material = &plants->m_material;
	for (int kind = 0; kind < NUM_PLANT_KINDS; kind++)
	{
		if (s_plantMaxWidth < plants->m_maxSizes[kind].x)
			s_plantMaxWidth = plants->m_maxSizes[kind].x;
		float rangeX = plants->m_maxSizes[kind].x - plants->m_minSizes[kind].x;
		float rangeY = plants->m_maxSizes[kind].y - plants->m_minSizes[kind].y;
		float minX = plants->m_minSizes[kind].x;
		float minY = plants->m_minSizes[kind].y;
		for (int size = 0; size < NUM_PLANT_SIZES; size++)
		{
			float part = size * (1.0f / 255.0f);
			s_plantWidths[kind][size] = part * rangeX + minX;
			s_plantHeights[kind][size] = part * rangeY + minY;
		}
	}
	s_plantX.m_min = plants->m_x.m_min;
	s_plantX.m_max = (plants->m_x.m_max - plants->m_x.m_min) * (1.0f / 4095.0f);
	s_plantY.m_min = plants->m_y.m_min;
	s_plantY.m_max = (plants->m_y.m_max - plants->m_y.m_min) * (1.0f / 65535.0f);
	s_plantZ.m_min = plants->m_z.m_min;
	s_plantZ.m_max = (plants->m_z.m_max - plants->m_z.m_min) * (1.0f / 4095.0f);
}

// FUNCTION: FLATOUT 0x0047e7d0
// name: inferred - draws the plants of the visible sectors, from far to near; they sway and fade with the distance
void SceneRenderer::DrawPlants(CameraView *view, RenderDevice *device, float nearDistance)
{
	if (!g_settings.m_trackDetail)
		return;
	m_visible.Clear();
	m_nodes->FindVisibleInTree(view, (VisibleSector **)&m_visible.m_end, m_plantEnd);
	int numSectors = m_visible.GetCount();
	if (numSectors == 0)
		return;
	float distances[1024];
	Sector *sectors[1024];
	int i;
	for (i = 0; i < numSectors; i++)
	{
		sectors[i] = ((VisibleSector *)m_visible.m_begin)[i].m_sector;
		distances[i] = sectors[i]->m_distance;
	}
	RadixSort(distances, (void **)sectors, numSectors, 1);

	float turn;
	if (g_race)
		turn = (g_race->GetTime() & 4095) * (6.2831855f / 4096.0f);
	else
		turn = (g_application->m_timer.m_time & 4095) * (6.2831855f / 4096.0f);
	for (i = 0; i < 16; i++)
	{
		float angle = i * (6.2831855f / 16.0f) + turn;
		float sway = sinf(angle) * 0.27925268f;
		s_plantSways[i].x = sinf(sway);
		s_plantSways[i].y = cosf(sway);
		s_plantSways[i].z = cosf(angle) * 0.1f;
	}

	const Matrix &matrix = view->m_worldMatrix;
	const Vector3 &front = *(const Vector3 *)matrix.m[2];
	Vector4 plane;
	plane.x = front.x;
	plane.y = front.y;
	plane.z = front.z;
	plane.w = -front.Dot(*(const Vector3 *)matrix.m[3]) - m_plantStart;
	float scale = 255.0f / (m_plantEnd - m_plantStart);
	Vector4 fade;
	fade.x = -(scale * plane.x);
	fade.y = -(scale * plane.y);
	fade.z = -(scale * plane.z);
	fade.w = 255.0f - scale * plane.w;
	int maxAlpha = (int)((m_plantEnd - nearDistance) * scale);

	VertexBuffer *vertexBuffer = device->GetDynamicVertexBuffer(s_plantCall.m_format, s_plantCall.m_vertexSize);
	IndexBuffer *indexBuffer = device->GetQuadIndices();
	s_plantCall.m_indexBuffer = indexBuffer;
	s_plantCall.m_vertexBuffer = vertexBuffer;
	if (!vertexBuffer || !indexBuffer)
		return;
	device->ResetWorldMatrix();
	device->BeginMaterial(&s_plants->m_material);
	device->BeginPass(0);
	char memory[64 + 4 * sizeof(SpriteVertex)];
	SpriteVertex *corners = (SpriteVertex *)(((unsigned int)memory + 63) & ~63);
	SpriteVertex *vertices;
	int numFree = 0;
	int capacity = 0;
	for (i = 0; i < numSectors; i++)
	{
		int numPlants = sectors[i]->m_numPlants;
		if (numPlants > numFree)
		{
			if (numFree < capacity)
			{
				int count = capacity - numFree;
				s_plantCall.m_numVertices = count * 4;
				s_plantCall.m_numPrimitives = count * 2;
				s_plantCall.m_numIndices = count * 6;
				s_plantCall.m_firstVertex = vertexBuffer->m_firstVertex;
				s_plantCall.m_unk20 = 0;
				vertexBuffer->Unlock();
				device->Draw(&s_plantCall, 0);
			}
			vertices = (SpriteVertex *)vertexBuffer->Lock(2048 * 4 * sizeof(SpriteVertex));
			capacity = 2048;
			numFree = 2048;
		}
		const Plant *plant = sectors[i]->m_plants;
		for (int j = 0; j < numPlants; j++)
		{
			int place = plant->m_place & 0xFFFFFF;
			Vector3 position;
			position.x = (place & 4095) * s_plantX.m_max + s_plantX.m_min;
			position.z = (place >> 12) * s_plantZ.m_max + s_plantZ.m_min;
			position.y = plant->m_y * s_plantY.m_max + s_plantY.m_min;
			int alpha = (int)(position.x * fade.x + position.y * fade.y + position.z * fade.z + fade.w);
			if (alpha >= 0 && alpha <= maxAlpha)
			{
				if (alpha >= 255)
					alpha = 255;
				int kind = (plant->m_bits & 12) >> 2;
				int size = plant->m_size;
				unsigned char angle = plant->m_angle;
				int sway = plant->m_bits >> 4;
				float width = s_circle[angle].x * s_plantWidths[kind][size];
				float depth = s_circle[angle].y * s_plantWidths[kind][size];
				corners[0].m_position = Vector3(position.x + width, position.y, position.z + depth);
				corners[1].m_position = Vector3(position.x - width, position.y, position.z - depth);
				float bend = s_plantSways[sway].x * s_plantHeights[kind][size];
				float topX = bend * s_circle[angle].y + width * s_plantSways[sway].z;
				float topZ = depth * s_plantSways[sway].z - bend * s_circle[angle].x;
				DWORD color = (plant->m_color & 0xFFFFFF) | (alpha << 24);
				corners[0].m_color = corners[1].m_color = corners[2].m_color = corners[3].m_color = color;
				corners[2].m_position.y = corners[3].m_position.y = position.y + s_plantSways[sway].y * s_plantHeights[kind][size];
				corners[2].m_position.x = corners[1].m_position.x + topX;
				corners[2].m_position.z = corners[1].m_position.z + topZ;
				corners[3].m_position.x = corners[0].m_position.x + topX;
				corners[3].m_position.z = corners[0].m_position.z + topZ;
				int column = plant->m_bits & 3;
				int row = (plant->m_bits >> 2) & 3;
				corners[0].m_u = s_plantCorners[column + 1];
				corners[0].m_v = s_plantCorners[row + 1];
				corners[1].m_u = s_plantCorners[column];
				corners[1].m_v = s_plantCorners[row + 1];
				corners[2].m_u = s_plantCorners[column];
				corners[2].m_v = s_plantCorners[row];
				corners[3].m_u = s_plantCorners[column + 1];
				corners[3].m_v = s_plantCorners[row];
				memcpy(vertices, corners, 4 * sizeof(SpriteVertex));
				vertices += 4;
				numFree--;
			}
			plant++;
		}
	}
	if (numFree < capacity)
	{
		int count = capacity - numFree;
		s_plantCall.m_numVertices = count * 4;
		s_plantCall.m_numPrimitives = count * 2;
		s_plantCall.m_numIndices = count * 6;
		s_plantCall.m_firstVertex = vertexBuffer->m_firstVertex;
		s_plantCall.m_unk20 = 0;
		vertexBuffer->Unlock();
		device->Draw(&s_plantCall, 0);
	}
	else
		vertexBuffer->Unlock();
	device->EndMaterial();
}
