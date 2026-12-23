// Reads the camera scripts, for example data/scripts/cameratemplates.bed, and writes them.
// File name: inferred (functions 0x489280..0x48b470 are the functions of the vtable 0x662c58 and their helpers).
#include "Camera.h"
#include <stdarg.h>
#include <stdio.h>

// FUNCTION: FLATOUT 0x00489280
// name: inferred - index of the selected camera
int CameraScript::GetCurrent()
{
	return m_current;
}

// FUNCTION: FLATOUT 0x00489290
// name: inferred - constructor, stores the vtable 0x662c58
CameraScript::CameraScript(const char *fileName, PointerList<Camera *> *cameras) : m_templateScript("unnamed"), m_cameras(cameras), m_fileName(fileName)
{
	m_saving = false;
	m_script = new LuaState("unnamed");
	m_script->RunFile(fileName, 0);
	LuaStackGuard guard(m_script->m_state);
	m_templateScript.RunFile("data/scripts/cameratemplates.bed", 0);
	LoadTemplates();
}

// FUNCTION: FLATOUT 0x004893f0
// name: inferred - destructor
CameraScript::~CameraScript()
{
	delete m_script;
	for (unsigned int i = 0; i < m_templates.GetCount(); i++)
		delete m_templates[i];
}

// FUNCTION: FLATOUT 0x00489560
// name: inferred - reads the selected camera
void CameraScript::Load()
{
	LuaStackGuard guard(m_script->m_state);
	LoadCamera(LuaValue(guard.m_state, LUA_GLOBALSINDEX)["Cameras"][m_current + 1]);
}

// FUNCTION: FLATOUT 0x004895d0
// name: inferred - replaces all cameras by those of the script
void CameraScript::LoadAll()
{
	int count = GetNumCameras();
	for (int i = 0; i < m_cameras->GetCount(); i++)
		delete (*m_cameras)[i];
	m_cameras->Clear();
	m_cameras->Reserve(count);
	for (int j = 0; j < count; j++)
	{
		AddCamera();
		Select(j);
		Load();
	}
}

// FUNCTION: FLATOUT 0x00489690
// name: inferred - writes the file again; all cameras but the selected one come from the old script
void CameraScript::Save()
{
	if (m_saving)
	{
		SaveCamera(m_numSaved);
		m_numSaved++;
		return;
	}
	m_file.Close();
	m_file.Open(m_fileName.c_str(), 2);
	Print("Cameras=");
	Print("{");
	int current = m_current;
	Camera *camera = m_camera;
	for (int i = 0; i < GetNumCameras(); i++)
	{
		if (i != current)
		{
			m_camera = new Camera;
			m_current = i;
			Load();
			SaveCamera(i);
			delete m_camera;
		}
		else
		{
			Select(i);
			SaveCamera(i);
		}
	}
	m_current = current;
	m_camera = camera;
	Print("}");
	m_file.Close();
	delete m_script;
	m_script = new LuaState("unnamed");
	m_script->RunFile(m_fileName.c_str(), 0);
}

// FUNCTION: FLATOUT 0x00489900
// name: inferred - the following calls of Save write one camera each
void CameraScript::BeginSave()
{
	m_saving = true;
	m_numSaved = 0;
	m_file.Open(m_fileName.c_str(), 2);
	Print("Cameras=");
	Print("{");
}

// FUNCTION: FLATOUT 0x00489950
// name: inferred - finishes the file and reads it again
void CameraScript::EndSave()
{
	m_saving = false;
	Print("}");
	m_file.Close();
	delete m_script;
	m_script = new LuaState("unnamed");
	LuaStackGuard guard(m_script->m_state);
	m_script->RunFile(m_fileName.c_str(), 0);
}

// FUNCTION: FLATOUT 0x00489a20
// name: inferred - returns the index of the new camera
int CameraScript::AddCamera()
{
	m_cameras->Add(new Camera);
	return m_cameras->GetCount() - 1;
}

// FUNCTION: FLATOUT 0x00489ad0
// name: inferred - see "Templates" 0x663150 and "ConvertTo" 0x663144
int CameraScript::AddFromTemplate(int index)
{
	int camera = AddCamera();
	Select(camera);
	LuaValue value = m_templateScript.GetGlobal("Templates")[index + 1];
	LoadCamera(value["Camera"]);
	LuaValue convertTo = value["ConvertTo"];
	if (!convertTo.IsNil())
	{
		if (!convertTo["PositionType"].IsNil())
			ConvertPosition(convertTo.GetInt("PositionType"));
		if (!convertTo["TargetType"].IsNil())
			ConvertTarget(convertTo.GetInt("TargetType"));
	}
	return camera;
}

// FUNCTION: FLATOUT 0x0048ab30
// name: inferred - length of "Cameras"
int CameraScript::GetNumCameras()
{
	LuaValue cameras = m_script->GetGlobal("Cameras");
	return luaL_getn(cameras.m_state, cameras.m_index);
}

// FUNCTION: FLATOUT 0x0048ab60
// name: inferred - makes a camera the current one
void CameraScript::Select(int index)
{
	m_current = index;
	m_camera = (*m_cameras)[index];
}

// FUNCTION: FLATOUT 0x0048b270
// name: inferred - writes one line of the script
void CameraScript::Print(const char *format, ...)
{
	char text[256];
	va_list arguments;
	va_start(arguments, format);
	int length = vsprintf(text, format, arguments);
	m_file.Write(text, length);
	char end = '\n';
	m_file.Write(&end, 1);
}

// FUNCTION: FLATOUT 0x0048b460
// name: inferred - number of templates
int CameraScript::GetNumTemplates()
{
	return m_templates.GetCount();
}

// FUNCTION: FLATOUT 0x0048b470
// name: inferred - see 0x48b2c0, which reads them
const char *CameraScript::GetTemplateName(int index)
{
	return m_templates[index]->c_str();
}
