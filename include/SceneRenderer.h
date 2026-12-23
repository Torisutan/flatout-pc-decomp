// Drawing of a scene with its light and shadows.
// File name: inferred (functions 0x47bf60..0x47e7d0 work on the object that a race and the menu make).
#ifndef SCENE_RENDERER_H
#define SCENE_RENDERER_H

#include "Light.h"

class CameraView;
class Scene;

// VTABLE: FLATOUT 0x00662968
// name: inferred - the vtable is stored after the constructor of the light and has no functions of its own
class SunLight : public Light
{
public:
	SunLight() { m_type = 1; }
};

// name: inferred - a race and the menu make one with buffers for each viewport. Its destructor is not in a vtable, so the light is a member
class SceneRenderer
{
public:
	SceneRenderer();						// 0x0047bf60
	~SceneRenderer();						// 0x0047bff0
	void SetNumViewports(int count);		// 0x0047c0b0
	void Draw(CameraView **views);			// 0x0047e080, one view for each viewport
	void SetScene(Scene *scene);			// 0x0047c200, copies the light of the scene

	SunLight m_light;						// +0x000
	Vector4 m_unk150[4];					// +0x150
	float m_shadowEnd;						// +0x190, name: inferred - see s_shadowScale
	float m_shadowStart;					// +0x194
	int m_unk198;							// +0x198
	ActiveNodes *m_nodes;					// +0x19C
	char *m_bufferCurrent;					// +0x1A0
	char *m_buffer;							// +0x1A4
	char *m_bufferEnd;						// +0x1A8
	ShadowBuffers *m_shadows;				// +0x1AC, one for each viewport
	int m_unk1B0;							// +0x1B0
	int m_numViewports;						// +0x1B4
	int m_unk1B8[38];						// +0x1B8

private:
	void InitShadows();						// 0x0047e5f0

	static int s_count;						// 0x006c001c, name: inferred - number of these objects
	static float s_shadowEnd;				// 0x0068bda8
	static float s_shadowStart;				// 0x0068bdac
	static float s_shadowScale;				// 0x0068bdb0, 1 / (end - start)
	static int s_unk68BDB8;					// 0x0068bdb8
	static int s_unk68BDBC;					// 0x0068bdbc
	static Vector2 s_circle[256];			// 0x006c3460, cosine and sine
	static DWORD s_vertexFormat;			// 0x00694c98, name: inferred - position, color and one texture coordinate
	static int s_vertexSize;				// 0x00694c9c
	static int s_unk694CA0;					// 0x00694ca0
};

#endif
