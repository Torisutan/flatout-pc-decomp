// Map of the places that belong to the track, one bit for each.
// File name: inferred (0x468360).
#include <stdio.h>
#include "Bfs.h"
#include "ConfigRegistry.h"
#include "DebrisParticles.h"
#include "DriverList.h"
#include "File.h"
#include "FloatToInt.h"
#include "Game.h"
#include "LoadingScreen.h"
#include "LuaTable.h"
#include "Material.h"
#include "ParticleSystem.h"
#include "Race.h"
#include "Ragdoll.h"
#include "RenderDevice.h"
#include "Settings.h"
#include "Texture.h"
#include "TrackMap.h"
#include "VectorMath.h"
#include "Water.h"

Bounds g_debrisBounds;
float g_debrisHitScale;
int g_debrisMinCountPerHit;
int g_debrisMaxCountPerHit;
Vector2 g_debrisSize;
int g_glassCount;
Vector2 g_glassSize;
Vector2 g_glassSpeed;
float g_glassSpread;
Vector3 g_glassAngleSpeed;
Vector2 g_glassLife;
int g_sparkMaxIterations;
float g_sparkScaleIterations;
float g_sparkScaleHitIterations;
float g_sparkRandomPos;
Vector3 g_sparkNormalVelocityMul;
Vector2 g_sparkNormalVelocity;
Vector2 g_sparkUpVelocity;
Vector2 g_sparkBackwards;
float g_sparkFollow;
Vector2 g_sparkSize;
Vector2 g_sparkLife;
float g_sparkGravity;
float g_sphereSparkRandomLoc;
float g_sphereSparkVelocity;
Vector2 g_sphereSparkSize;
Vector2 g_sphereSparkLife;

// FUNCTION: FLATOUT 0x00468360
// name: inferred - looks up the bit for the place of the point
int TrackMap::Contains(const Vector3 &point) const
{
	Vector2 size(m_bottomRight.x - m_topLeft.x, m_bottomRight.y - m_topLeft.y);
	Vector2 scale(1.0f / size.x, 1.0f / size.y);
	Vector2 place(point.x - m_topLeft.x, point.z - m_topLeft.y);
	place.x *= scale.x;
	place.y *= scale.y;
	if (place.x < 0.0f || place.x >= 1.0f || place.y < 0.0f || place.y > 1.0f)
		return 0;
	int index = (FloatToInt(place.y * m_depth) << 9) + FloatToInt(place.x * m_width);
	if (index < 0 || index >= 512 * 512)
		return 0;
	return !(m_outside[index >> 3] & (1 << (index & 7)));
}

// FUNCTION: FLATOUT 0x004684d0
// name: inferred - reads the picture "resetmap.raw", one byte or one bit for each place, and its corners from "resetmap.bed"
void TrackMap::Load(const char *path)
{
	char name[256];
	memset(m_outside, 0, sizeof(m_outside));
	m_topLeft = Vector2(-1000.0f, 1000.0f);
	m_bottomRight = Vector2(1000.0f, -1000.0f);
	sprintf(name, "%s/resetmap.raw", path);
	if (FileExists(name, 0))
	{
		File file(name, STREAM_READ | FILE_UNK8);
		if (file.GetSize() == 512 * 512)
		{
			int index = 0;
			for (int y = 0; y < 512; y++)
			{
				char row[512];
				file.Read(row, sizeof(row));
				for (int x = 0; x < 512; x++, index++)
				{
					if (!row[x])
						m_outside[index >> 3] |= (unsigned char)(1 << (index & 7));
				}
			}
		}
		else
			file.Read(m_outside, sizeof(m_outside));
		file.Close();
		LuaState lua("unnamed");
		sprintf(name, "%s/resetmap.bed", path);
		lua.RunFile(name, 0);
		m_topLeft = lua["ResetMapTopLeft"].ToVector2();
		m_bottomRight = lua["ResetMapBottomRight"].ToVector2();
	}
}

// FUNCTION: FLATOUT 0x004686f0
// name: inferred - callback for the materials of the track file, only the water gets one of its own
Material *MakeWaterMaterial(const MaterialRecord *record, void *object)
{
	if (record->m_name == "water")
	{
		Material *material = new Material;
		material->m_name = record->m_name;
		material->m_flags = record->m_flags;
		material->m_unk8C = record->m_type;
		material->m_unk88 = record->m_unk7C[2];
		material->m_unk14 = 7;
		material->m_unk50.x = record->m_unk90[0];
		material->m_unk50.y = record->m_unk90[1];
		material->m_unk50.z = record->m_unk90[2];
		material->m_unk50.w = record->m_unk90[3];
		material->m_unk20.x = record->m_unkA0[0];
		material->m_unk20.y = record->m_unkA0[1];
		material->m_unk20.z = record->m_unkA0[2];
		material->m_unk20.w = record->m_unkA0[3];
		material->m_unk40.x = record->m_unkB0[0];
		material->m_unk40.y = record->m_unkB0[1];
		material->m_unk40.z = record->m_unkB0[2];
		material->m_unk40.w = record->m_unkB0[3];
		material->m_unk30.x = record->m_unkC0[0];
		material->m_unk30.y = record->m_unkC0[1];
		material->m_unk30.z = record->m_unkC0[2];
		material->m_unk30.w = record->m_unkC0[3];
		material->m_unk60 = record->m_unkD0;
		material->m_flags |= 0xF0002;
		material->m_shader = g_renderDevice->GetShader(25);
		material->m_unk8C = 25;
		material->m_unk90 = g_renderDevice->GetUnk2CC(25);
		material->m_unk20.Set(0.0f, 0.0f, 0.0f, 0.0f);
		material->m_unk40.Set(0.0f, 0.0f, 0.0f, 0.0f);
		material->m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
		material->m_texture = g_textureManager->Load("data/global/water/water_normal.tga", 1, 0);
		material->m_unk4 = (int)g_textureManager->Load("data/global/water/water_normal.tga", 1, 0);
		RaceTrack *track = (RaceTrack *)object;
		Texture *texture = track->m_unk8;
		material->m_unk8 = texture;
		material->m_unkC = texture;
		if (track->m_water)
			track->m_water->AddMaterial(material);
		return material;
	}
	return NULL;
}

// FUNCTION: FLATOUT 0x004688d0
// name: inferred - constructor, loads the whole track. The first two arguments are the level and the stage
RaceTrack::RaceTrack(int a, int b, int c, int d, LoadingScreen *screen)
{
	if (g_bfsManager)
		g_bfsManager->ReadAhead("data/global/dynamics/surfaces.bed", 0);
	g_scene = this;
	m_loadingScreen = screen;
	m_ingameMap = NULL;
	m_startPlaces[0].m_position = Vector3(0.0f, 5.0f, -7.5f);
	m_startPlaces[1].m_position = Vector3(1.5f, 5.0f, 3.0f);
	m_startPlaces[2].m_position = Vector3(-1.5f, 5.0f, 1.0f);
	m_startPlaces[3].m_position = Vector3(1.5f, 5.0f, -1.0f);
	m_startPlaces[4].m_position = Vector3(-1.5f, 5.0f, -3.0f);
	m_startPlaces[5].m_position = Vector3(1.5f, 5.0f, -5.0f);
	m_startPlaces[6].m_position = Vector3(-1.5f, 5.0f, -7.0f);
	m_startPlaces[0].m_matrix.SetIdentity();
	m_startPlaces[1].m_matrix.SetIdentity();
	m_startPlaces[2].m_matrix.SetIdentity();
	m_startPlaces[3].m_matrix.SetIdentity();
	m_startPlaces[4].m_matrix.SetIdentity();
	m_startPlaces[5].m_matrix.SetIdentity();
	m_startPlaces[6].m_matrix.SetIdentity();
	m_numCheckpoints = 0;
	m_level = a;
	m_stage = b;
	m_path = g_game->GetLevelStagePath(a);

	char text[1024];
	sprintf(text, "%sdata/stage%d.ini", m_path.c_str(), m_stage);
	String stage(text);
	int noSunFlare = 0;
	if (!g_settings.m_sunFlare)
		noSunFlare = 1;
	Game *game = g_game;
	SetFolders(game->GetLevelGfxSetPath(m_level), game->GetLevelTrackPath(m_level), game->GetLevelStagePath(m_level));
	Load(stage.c_str(), "data/global/dynamics/surfaces.bed", "data/global/dynamics/tiredynamics.bed", c, d, screen, 0.2f, noSunFlare);
	if (g_bfsManager)
		g_bfsManager->ReadAhead("data/particle/dirtsystem_default.ini", 1);
	InitSurfaceTypes("data/particle/surfacesystem_default.ini");
	screen->AddProgress(0.02f);
	InitDirtParticles("data/particle/dirtsystem_default.ini");
	InitSurfaceParticles();
	InitExhaustParticles();
	InitWaterParticles();
	InitDebrisParticles();

	sprintf(text, "stage%d", m_stage);
	m_makeMaterial = MakeWaterMaterial;
	m_makeMaterialObject = this;
	LoadObjects(text, "data/global/dynamics/dynamic_objects.bed", 0.5f, g_settings.m_trackDetail, screen);
	LoadCollision();
	screen->AddProgress(0.05f);
	LoadPlants();
	screen->AddProgress(0.1f);

	String name = m_path + "data/startpoints.bed";
	if (FileExists(name.c_str(), 0))
	{
		LuaState lua("unnamed");
		lua.RunFile(name.c_str(), 0);
		LuaValue places = lua["Startpoints"];
		for (int i = 0; i < lua["Count"].ToInt(); i++)
		{
			int top = lua_gettop(lua.m_state);
			LuaValue place = places[i + 1]["Position"];
			Vector3 position;
			position.x = place[1].ToFloat();
			position.y = place[2].ToFloat();
			position.z = place[3].ToFloat();
			LuaValue orientation = places[i + 1]["Orientation"];
			Matrix matrix;
			matrix.SetIdentity();
			matrix.m[0][0] = orientation["x"][1].ToFloat();
			matrix.m[0][1] = orientation["x"][2].ToFloat();
			matrix.m[0][2] = orientation["x"][3].ToFloat();
			matrix.m[1][0] = orientation["y"][1].ToFloat();
			matrix.m[1][1] = orientation["y"][2].ToFloat();
			matrix.m[1][2] = orientation["y"][3].ToFloat();
			matrix.m[2][0] = orientation["z"][1].ToFloat();
			matrix.m[2][1] = orientation["z"][2].ToFloat();
			matrix.m[2][2] = orientation["z"][3].ToFloat();
			m_startPlaces[i].m_position = position;
			m_startPlaces[i].m_matrix = matrix;
			lua_settop(lua.m_state, top);
		}
	}
	screen->AddProgress(0.02f);

	m_map = new TrackMap;
	name = m_path + "data";
	m_map->Load(name.c_str());
	screen->AddProgress(0.02f);

	name = m_path + "data/map.bed";
	if (FileExists(name.c_str(), 0))
	{
		LuaState lua("unnamed");
		lua.RunFile(name.c_str(), 0);
		LuaValue globals(lua.m_state, LUA_GLOBALSINDEX);
		m_ingameMap = new IngameMap;
		TextureManager *textures = g_textureManager;
		textures->SetDirectory((m_path + "textures/").c_str());
		g_sharedTextureDirectory[0] = '\0';
		m_ingameMap->m_map.m_texture = textures->Load(lua.GetString("MapTexture"), 1, 2);
		m_ingameMap->m_icons.m_texture = textures->Load("data/global/overlay/MapIcons.tga", 1, 2);
		m_ingameMap->SetWorld(globals.GetVector2("WorldTopLeft"), globals.GetVector2("WorldBottomRight"));
		Vector2 position = globals.GetVector2("ScreenPos");
		Vector2 size = globals.GetVector2("ScreenSize");
		m_ingameMap->SetScreen(position, size);
	}
	screen->AddProgress(0.02f);
}

// FUNCTION: FLATOUT 0x004696a0
// name: inferred - reads the checkpoints from "splitpoints.bed"
void RaceTrack::LoadCheckpoints()
{
	String name(m_path);
	name += "data/splitpoints.bed";
	m_numCheckpoints = 0;
	if (FileExists(name.c_str(), 0))
	{
		Vector3 up(0.0f, 1.0f, 0.0f);
		LuaState lua("unnamed");
		lua.RunFile(name.c_str(), 0);
		m_numCheckpoints = lua.GetInt("Count");
		LuaValue points = lua["Splitpoints"];
		for (int i = 0; i < m_numCheckpoints; i++)
		{
			RaceCheckpoint &checkpoint = m_checkpoints[i];
			checkpoint.m_position = points[i + 1].GetVector3("Position");
			checkpoint.m_left = points[i + 1].GetVector3("Left");
			checkpoint.m_right = points[i + 1].GetVector3("Right");
			checkpoint.m_position.y = 0.0f;
			checkpoint.m_left.y = 0.0f;
			checkpoint.m_right.y = 0.0f;
			Vector3 side = checkpoint.m_right - checkpoint.m_left;
			// open: the order of the products looks like inline assembly in the original
			checkpoint.m_normal = Vector3(side.y * up.z - side.z * up.y, side.z * up.x - side.x * up.z, side.x * up.y - side.y * up.x);
			checkpoint.m_normal *= 1.0f / checkpoint.m_normal.Length();
			Vector3 position = checkpoint.m_position;
			checkpoint.m_radius = side.Length() * 0.5f;
			TrackSection *section = g_driverList->FindSectionNear(position, NULL);
			if (section)
			{
				checkpoint.m_position = checkpoint.m_right + checkpoint.m_left;
				checkpoint.m_position *= 0.5f;
				checkpoint.m_distance = section->GetPart(position) * section->m_length + section->m_distance;
				checkpoint.m_unk38 = section->m_unk98;
			}
			else
				checkpoint.m_distance = 0.0f;
		}
	}
}

// FUNCTION: FLATOUT 0x00469bf0
// name: inferred - reads the values of the debris, the sparks and the glass
void InitDebrisParticles()
{
	ConfigRegistry *parameters = LoadEffectParameters(false);
	float size = parameters->Find("DebrisBoundSize")->m_float[0];
	g_debrisBounds.m_min = Vector3(-size, -size, -size);
	g_debrisBounds.m_max = Vector3(size, size, size);
	g_debrisBounds.m_center = Vector3(0.0f, 0.0f, 0.0f);
	g_debrisBounds.m_radius = (g_debrisBounds.m_min - g_debrisBounds.m_max).Length() * 0.5f;
	g_debrisHitScale = parameters->Find("DebrisHitScale")->m_float[0];
	g_debrisMinCountPerHit = parameters->Find("DebrisMinCountPerHit")->m_int;
	g_debrisMaxCountPerHit = parameters->Find("DebrisMaxCountPerHit")->m_int;
	g_debrisSize = parameters->Find("DebrisSize")->GetVector2();
	g_sparkMaxIterations = parameters->Find("SparkMaxIterations")->m_int;
	g_sparkScaleIterations = parameters->Find("SparkScaleIterations")->m_float[0];
	g_sparkScaleHitIterations = parameters->Find("SparkScaleHitIterations")->m_float[0];
	g_sparkRandomPos = parameters->Find("SparkRandomPos")->m_float[0];
	g_sparkNormalVelocityMul = parameters->Find("SparkNormalVelocityMul")->GetVector3();
	g_sparkNormalVelocity = parameters->Find("SparkNormalVelocity")->GetVector2();
	g_sparkUpVelocity = parameters->Find("SparkUpVelocity")->GetVector2();
	g_sparkBackwards = parameters->Find("SparkBackwards")->GetVector2();
	g_sparkFollow = parameters->Find("SparkFollow")->m_float[0];
	g_sparkSize = parameters->Find("SparkSize")->GetVector2();
	g_sparkLife = parameters->Find("SparkLife")->GetVector2();
	g_sparkGravity = parameters->Find("SparkGravity")->m_float[0];
	g_sphereSparkRandomLoc = parameters->Find("SphereSparkRandomLoc")->m_float[0];
	g_sphereSparkVelocity = parameters->Find("SphereSparkVelocity")->m_float[0];
	g_sphereSparkSize = parameters->Find("SphereSparkSize")->GetVector2();
	g_sphereSparkLife = parameters->Find("SphereSparkLife")->GetVector2();
	g_glassCount = parameters->Find("GlassCount")->m_int;
	g_glassSize = parameters->Find("GlassSize")->GetVector2();
	g_glassSpeed = parameters->Find("GlassSpeed")->GetVector2();
	g_glassSpread = parameters->Find("GlassSpread")->m_float[0];
	g_glassAngleSpeed = parameters->Find("GlassAngleSpeed")->GetVector3();
	g_glassLife = parameters->Find("GlassLife")->GetVector2();
}
