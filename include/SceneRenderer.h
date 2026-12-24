// Drawing of a scene with its light and shadows.
// File name: inferred (functions 0x47bf60..0x47e7d0 work on the object that a race and the menu make).
#ifndef SCENE_RENDERER_H
#define SCENE_RENDERER_H

#include "Camera.h"
#include "Light.h"
#include "Plant.h"
#include "Race.h"
#include "RenderDevice.h"

class CameraView;
class RenderDevice;
class Car;
class Scene;

// VTABLE: FLATOUT 0x00662968
// name: inferred - the vtable is stored after the constructor of the light and has no functions of its own
class SunLight : public Light
{
public:
	SunLight() { m_type = 1; }
};

// name: inferred - place for 64 KB of visible sectors and nodes, the constructor and destructor are expanded in those of the SceneRenderer
struct VisibleList
{
	VisibleList()
	{
		char *memory = (char *)malloc(0x10000);
		m_limit = memory + 0x10000;
		m_begin = memory;
		m_end = memory;
	}
	~VisibleList() { free(m_begin); }

	void Clear() { m_end = m_begin; }
	unsigned int GetCount() const { return (m_end - m_begin) / sizeof(VisibleSector); }

	char *m_end;		// +0x0
	char *m_begin;		// +0x4
	char *m_limit;		// +0x8
};

// name: inferred - a race and the menu make one with buffers for each viewport. Its destructor is not in a vtable, so the light is a member
class SceneRenderer
{
public:
	SceneRenderer();						// 0x0047bf60
	~SceneRenderer();						// 0x0047bff0
	void SetNumViewports(int count);		// 0x0047c0b0
	void Draw(CameraView **views);			// 0x0047e080, one view for each viewport
	void DrawRace(CameraView **views, int drawArrows, const float *fovScales);	// 0x0047c570, drawArrows: 0x450b20 for the players
	void SetScene(Scene *scene);			// 0x0047c200, copies the light of the scene
	void SetFixedView(int index, const CameraView *view);	// 0x0047c120
	void FindVisible(int index, const CameraView *view);	// 0x0047c390

	SunLight m_light;						// +0x000
	Vector4 m_unk150[4];					// +0x150
	float m_plantEnd;						// +0x190, name: inferred - farthest plants, 0x47e7d0 fades them from the next distance on
	float m_plantStart;						// +0x194
	int m_unk198;							// +0x198
	ActiveNodes *m_nodes;					// +0x19C
	VisibleList m_visible;					// +0x1A0, ActiveNodes fills it
	DrawLists *m_drawLists;				// +0x1AC, one for each viewport
	unsigned int m_maxVisible;				// +0x1B0, name: inferred - most entries of the list so far
	int m_numViewports;						// +0x1B4
	int m_viewport;							// +0x1B8, name: inferred - the one that is drawn, -1 before the first
	int m_unk1BC[4][8];						// +0x1BC, for each viewport and driver, 0x47c390 clears it
	Car *m_insideCars[4];					// +0x23C, name: inferred - the car that a camera of type 3 sits in, for each viewport
	int m_unk24C;							// +0x24C

private:
	// name: inferred - expanded in 0x47c120, 0x47c570 and 0x47e080, two viewports lie one above the other
	static float GetAspectRatio(RenderDevice *device, int numViewports)
	{
		float width;
		float height;
		device->GetAspectRatio(&width, &height);
		float ratio = width / height;
		switch (numViewports)
		{
		case 2:
			return ratio * 2.0f;
		}
		return ratio;
	}
	// name: inferred - expanded in 0x47c570 for every layer, does nothing for the viewport that is set
	void SetViewport(int index, const CameraView *view)
	{
		if (index != m_viewport)
		{
			m_viewport = index;
			RenderDevice *device = g_renderDevice;
			const RaceViewport &viewport = g_race->m_viewports[index];
			device->SetViewport(viewport.m_x, viewport.m_y, viewport.m_width, viewport.m_height, index);
			device->SetCameraMatrix(view->m_worldMatrix);
			device->SetProjection(view->m_volume);
		}
	}
	void InitPlants();						// 0x0047e5f0
	void SetPlants(PlantSettings *plants);	// 0x0047e6d0
	void DrawPlants(CameraView *view, RenderDevice *device, float nearDistance);	// 0x0047e7d0

	static int s_count;						// 0x006c001c, name: inferred - number of these objects
	static float s_plantEnd;				// 0x0068bda8
	static float s_plantStart;				// 0x0068bdac
	static float s_plantScale;				// 0x0068bdb0, 1 / (end - start)
	static int s_unk68BDB8;					// 0x0068bdb8
	static int s_unk68BDBC;					// 0x0068bdbc
	static Vector2 s_circle[256];			// 0x006c3460, cosine and sine
	static DrawCall s_plantCall;			// 0x00694c8c
	static PlantSettings *s_plants;			// 0x006b3208
	static float s_plantHeights[NUM_PLANT_KINDS][NUM_PLANT_SIZES];	// 0x006b1208
	static float s_plantWidths[NUM_PLANT_KINDS][NUM_PLANT_SIZES];	// 0x006b2208
	static float s_plantMaxWidth;			// 0x0068bdb4
	static PlantRange s_plantX;				// 0x006c3c60, name: inferred - here the second one is the width of a step
	static PlantRange s_plantY;				// 0x006c3c68
	static PlantRange s_plantZ;				// 0x006c3c70
	static Vector3 s_plantSways[16];		// 0x006c3c78
	static float s_plantCorners[5];			// 0x0068bdc0, the texture has 4 x 4 pictures
};

#endif
