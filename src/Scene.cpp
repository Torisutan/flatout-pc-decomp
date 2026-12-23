// File name: inferred (functions of the class with vtable 0x6641c4).
#include "Camera.h"
#include "DynamicObject.h"
#include "Flares.h"
#include "RenderDevice.h"
#include "TrackCollision.h"
#include "TrackObject.h"
#include "Water.h"

// FUNCTION: FLATOUT 0x004b8eb0
// name: inferred - see SceneContents
SceneContents::SceneContents()
{
}

// FUNCTION: FLATOUT 0x004b8f40
// name: inferred - see SceneContents
SceneContents::~SceneContents()
{
}

// FUNCTION: FLATOUT 0x004b9000
// name: inferred - see Scene
Scene::~Scene()
{
	if (m_unk0)
		m_unk0->Release();
	if (m_unk4)
		m_unk4->Release();
	if (m_unk8)
		m_unk8->Release();
	delete m_unkC;
	delete m_collision;
	delete m_water;
	delete m_objects;
	delete m_flares;
	delete[] m_unk10FC;
	delete[] m_unk10F8;
}

// FUNCTION: FLATOUT 0x004b91e0
// name: inferred - folders of the files, 0x465320 gives "data/Tracks/Menu/", "data/Tracks/Menu/Menu1/" and "data/Tracks/Menu/Menu1/A/"
void Scene::SetFolders(const char *a, const char *b, const char *c)
{
	m_unk1100 = a;
	m_unk111C = b;
	m_path = c;
}

// FUNCTION: FLATOUT 0x004bc7f0
// name: inferred - "geometry/track_cdb.gen" in the folder of the track
void Scene::LoadCollision()
{
	String name = m_path + "geometry/track_cdb.gen";
	m_collision = new TrackCollision;
	m_collision->Load(name.c_str());
}

// FUNCTION: FLATOUT 0x004c6860
// name: inferred - moves the wires of the track, each with its own time step
void Scene::UpdateWires()
{
	if (!m_objects)
		return;
	float time = m_physics->m_seconds;
	Wire **end = m_objects->m_wires.End();
	for (Wire **wire = m_objects->m_wires.Begin(); wire != end; wire++)
	{
		if ((*wire)->m_unk340)
			(*wire)->Update(time);
	}
}

// FUNCTION: FLATOUT 0x004c68b0
// name: inferred - the sky and the sun, afterwards the volume of the view is set again
void Scene::DrawSky(CameraView *view, int time)
{
	m_sky.Draw(view, time, view->m_aspectRatio, 0xFFFF);
	RenderDevice *device = g_renderDevice;
	device->SetState(2, 0);
	device->SetState(3, 8);
	if (m_flares)
		m_flares->DrawSun(view);
	device->SetState(2, 1);
	device->SetState(3, 4);
	g_renderDevice->SetProjection(view->m_volume);
}
