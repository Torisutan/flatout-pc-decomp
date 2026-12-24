// The 3D scene behind the menu: a car, a camera and a fade, controlled by the menu scripts.
// File name: string - "MenuScene" 0x661eb8 is the name under which 0x464f90 registers the class for Lua.
#ifndef MENUSCENE_H
#define MENUSCENE_H

#include "LuaObject.h"
#include "MenuCar.h"
#include "LuaScript.h"
#include "Spline.h"
#include "VectorMath.h"
#include "LuaTable.h"

class GUI;
class LoadingScreen;
class CameraView;
class ObjectNode;
class ExhaustParticleSystem;
class SceneRenderer;
class PhysicsWorld;
class Scene;

// name: string - "MenuScene" 0x661eb8, registered in 0x464f90
// Incomplete: only members used by written functions have names. The scripts set a value with a flag beside it, the scene takes it over later.
class MenuScene : public ScriptObject<MenuScene>
{
public:
	static const char *s_className;	// 0x006c5264

	MenuScene();					// 0x00465040
	~MenuScene();					// 0x00465290
	void Register(lua_State *L);	// 0x00464f90
	void Load(GUI *gui, LoadingScreen *loadingScreen);	// 0x00465320
	void Unload();					// 0x00465910
	void Update(float frameTime);	// 0x00465a50
	void Draw();					// 0x00466430
	void LoadCar(int car, int skin);	// 0x00466620
	void StartFadeOff();
	void StartFadeOn();
	void SetSplinePoint(int point, const Vector3 &position)
	{
		m_newSpline.SetPoint(point, position);
		m_unk1EEC = 1;
	}

	Scene *m_scene;					// +0x0000, also g_scene while it is loaded
	SceneRenderer *m_renderer;		// +0x0004
	PhysicsWorld *m_world;				// +0x0008, the physics of the scene
	CameraView *m_camera;			// +0x000C
	int m_unk10;					// +0x0010, a copy of Menu::m_unk24
	float m_fade;					// +0x0014
	int m_fading;					// +0x0018
	int m_unk1C;					// +0x001C
	MenuCar m_car;					// +0x0020
	float m_fadeTime;				// +0x1ED0, name: inferred - grows by the time of the frame while it fades
	float m_fadeStart;				// +0x1ED4
	float m_fadeTarget;				// +0x1ED8
	float m_unk1EDC;				// +0x1EDC, seconds since m_fadeOnRequested was set
	int m_fadeOnRequested;			// +0x1EE0
	int m_unk1EE4;					// +0x1EE4
	int m_loaded;					// +0x1EE8
	int m_unk1EEC;					// +0x1EEC, set together with a spline point
	Spline<Vector3> m_spline;		// +0x1EF0, the camera runs along it
	Spline<Vector3> m_newSpline;	// +0x1F5C, the points the scripts set
	int m_carNumber;				// +0x1FC8
	int m_carSkin;					// +0x1FCC
	Vector3 m_cameraTargetOffset;	// +0x1FD0
	Vector3 m_cameraPositionOffset;	// +0x1FDC
	Vector3 m_targetPosition;		// +0x1FE8
	int m_unk1FF4[3];				// +0x1FF4
	Matrix m_targetMatrix;			// +0x2000, what the camera offsets are given in
	int m_setCameraTarget;			// +0x2040
	Vector3 m_newTargetPosition;	// +0x2044
	Matrix m_newTargetMatrix;		// +0x2050
	int m_resetCar;					// +0x2090
	int m_unk2094[3];				// +0x2094
	Matrix m_newCarMatrix;			// +0x20A0
	Vector3 m_newCarPosition;		// +0x20E0
	int m_setCameraFov;				// +0x20EC
	float m_newCameraFov;			// +0x20F0
	float m_cameraFov;				// +0x20F4
	int m_moveCameraFov;			// +0x20F8
	float m_moveFovStart;			// +0x20FC
	float m_moveFovEnd;				// +0x2100
	float m_moveFovTime;			// +0x2104
	int m_moveTargetOffset;			// +0x2108
	int m_unk210C;					// +0x210C, the same request while the coordinate mode is 1
	Vector3 m_moveOffsetStart;		// +0x2110
	Vector3 m_moveOffsetEnd;		// +0x211C
	float m_moveOffsetTime;			// +0x2128
	int m_setPositionOffset;		// +0x212C
	int m_setTargetOffset;			// +0x2130
	Vector3 m_newPositionOffset;	// +0x2134
	Vector3 m_newTargetOffset;		// +0x2140
	int m_setCoordinateMode;		// +0x214C
	unsigned int m_newCoordinateMode;	// +0x2150
	int m_coordinateMode;			// +0x2154
	int m_setSmoke;					// +0x2158
	int m_newSmoke;					// +0x215C
	int m_smoke;					// +0x2160
	Vector3 m_smokePosition;		// +0x2164
	int m_unk2170;					// +0x2170
	ObjectNode *m_carNode;			// +0x2174, the car that is in the scene
	GUI *m_gui;						// +0x2178
	ExhaustParticleSystem *m_particles;	// +0x217C, smoke of the exhaust
};

// name: inferred - given to the menu track in 0x465320, makes nothing. The linker has put it together with other functions that only return 0
struct MaterialRecord;
class Material;
Material *MakeMenuMaterial(const MaterialRecord *record, void *object);	// 0x00618e80

// name: inferred - passed to luaL_openlib in 0x464f90
extern const luaL_reg g_menuSceneFunctions[];	// 0x00659b70

#endif
