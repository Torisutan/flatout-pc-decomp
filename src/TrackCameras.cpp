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
CameraScript::CameraScript(const char *fileName, PointerList<Camera *> *cameras) : m_templateScript("unnamed"), m_cameras(cameras), m_fileName(fileName), m_saving(false)
{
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
	LoadCamera(m_script->GetGlobal("Cameras")[m_current + 1]);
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
	LuaValue value = m_templateScript["Templates"][index + 1];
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

// FUNCTION: FLATOUT 0x00489c20
// name: inferred - reads all parts of the camera from its table
void CameraScript::LoadCamera(const LuaValue &value)
{
	m_camera->m_enabled = false;

	CameraProperties properties;
	properties.m_animationType = value.GetInt("AnimationType");
	properties.m_positionType = value.GetInt("PositionType");
	properties.m_targetType = value.GetInt("TargetType");
	properties.m_zoomType = value.GetInt("ZoomType");
	properties.m_nearClipping = 0.5f;
	properties.m_farClipping = 1000.0f;
	properties.m_minDisplayTime = 4.0f;
	properties.m_maxDisplayTime = 9.0f;
	if (!value["NearClipping"].IsNil())
		properties.m_nearClipping = value.GetFloat("NearClipping");
	if (!value["FarClipping"].IsNil())
		properties.m_farClipping = value.GetFloat("FarClipping");
	if (!value["MinDisplayTime"].IsNil())
		properties.m_minDisplayTime = value.GetFloat("MinDisplayTime");
	if (!value["MaxDisplayTime"].IsNil())
		properties.m_maxDisplayTime = value.GetFloat("MaxDisplayTime");
	SetProperties(properties);

	if (!value["TrackerType"].IsNil())
		properties.m_trackerType = value.GetInt("TrackerType");
	else
		properties.m_trackerType = 1;

	int numFrames = value["PositionFrames"].GetCount();
	LuaValue table = value["AnimationFrames"];
	LoadAnimationFrames(numFrames, properties.m_animationType, table);
	table = value["PositionFrames"];
	LoadPositionFrames(numFrames, properties.m_positionType, table);
	if (properties.m_targetType != -1)
	{
		table = value["TargetFrames"];
		LoadTargetFrames(numFrames, properties.m_targetType, table);
	}
	table = value["ZoomFrames"];
	LoadZoomFrames(numFrames, properties.m_zoomType, table);
	table = value["TrackerData"];
	LoadTracker(properties.m_trackerType, table);
	table = value["Area"];
	if (!table.IsNil())
		LoadArea(table);

	m_camera->m_enabled = true;
}

// FUNCTION: FLATOUT 0x00489f50
// name: inferred - see "PositionFrames" 0x6630b4 and the four frame types
void CameraScript::LoadPositionFrames(int numFrames, int type, const LuaValue &frames)
{
	SetPositionType(numFrames, type);
	switch (type)
	{
	case 1:
		for (int i = 0; i < numFrames; i++)
		{
			PositionFrame1 frame;
			frame = PositionFrame1(frames[i + 1]["Position"].ToVector3());
			SetPositionFrame1(i, frame);
		}
		break;
	case 2:
		for (int i = 0; i < numFrames; i++)
		{
			PositionFrame2 frame;
			frame = PositionFrame2(frames[i + 1]["Offset"].ToVector3());
			SetPositionFrame2(i, frame);
		}
		break;
	case 3:
		for (int i = 0; i < numFrames; i++)
		{
			PositionFrame3 frame;
			frame = PositionFrame3(frames[i + 1]["Offset"].ToVector3());
			SetPositionFrame3(i, frame);
		}
		break;
	case 4:
		for (int i = 0; i < numFrames; i++)
		{
			PositionFrame4 frame;
			frame = PositionFrame4(frames[i + 1]["Offset"].ToVector3());
			SetPositionFrame4(i, frame);
		}
		break;
	}
}

// FUNCTION: FLATOUT 0x0048a2b0
// name: inferred - see "TargetFrames" 0x663094; every other type removes the target
void CameraScript::LoadTargetFrames(int numFrames, int type, const LuaValue &frames)
{
	SetTargetType(numFrames, type);
	switch (type)
	{
	case 1:
		for (int i = 0; i < numFrames; i++)
		{
			Vector3 position;
			position = frames[i + 1]["Position"].ToVector3();
			TargetFrame1 frame;
			frame = TargetFrame1(position);
			SetTargetFrame1(i, frame);
		}
		break;
	case 2:
		for (int i = 0; i < numFrames; i++)
		{
			Vector3 offset;
			offset = frames[i + 1]["Offset"].ToVector3();
			TargetFrame2 frame;
			frame = TargetFrame2(offset);
			SetTargetFrame2(i, frame);
		}
		break;
	default:
		RemoveTarget();
		break;
	}
}

// FUNCTION: FLATOUT 0x0048a490
// name: inferred - see "ZoomFrames" 0x663088; every other type removes the zoom
void CameraScript::LoadZoomFrames(int numFrames, int type, const LuaValue &frames)
{
	SetZoomType(numFrames, type);
	switch (type)
	{
	case 1:
		for (int i = 0; i < numFrames; i++)
		{
			ZoomFrame1 frame;
			frame.m_fov = frames[i + 1]["FOV"].ToFloat();
			SetZoomFrame1(i, frame);
		}
		break;
	case 2:
		for (int i = 0; i < numFrames; i++)
		{
			ZoomFrame2 frame;
			frame.m_fov = frames[i + 1]["FOV"].ToFloat();
			frame.m_virtualDistance = frames[i + 1]["VirtualDistance"].ToFloat();
			SetZoomFrame2(i, frame);
		}
		break;
	default:
		RemoveZoom();
		break;
	}
}

// FUNCTION: FLATOUT 0x0048a600
// name: inferred - see "AnimationFrames" 0x6630a4; type 1 has no frames
void CameraScript::LoadAnimationFrames(int numFrames, int type, const LuaValue &frames)
{
	if (type == 1)
	{
		m_camera->SetAnimation(new CameraAnimation1);
		return;
	}
	SetAnimationType(numFrames, type);
	switch (type)
	{
	case 2:
		for (int i = 0; i < numFrames; i++)
		{
			AnimationFrame2 frame;
			frame = AnimationFrame2(frames[i + 1]["CarPosition"].ToVector3());
			SetAnimationFrame2(i, frame);
		}
		break;
	case 3:
		for (int i = 0; i < numFrames; i++)
		{
			AnimationFrame3 frame;
			frame = AnimationFrame3(frames[i + 1]["Time"].ToFloat());
			SetAnimationFrame3(i, frame);
		}
		break;
	}
}

// FUNCTION: FLATOUT 0x0048a7e0
// name: inferred - see "TrackerData" 0x66307c, which only type 2 has
void CameraScript::LoadTracker(int type, const LuaValue &value)
{
	switch (type)
	{
	case 1:
		m_camera->SetTracker(new CameraTracker1(m_camera));
		break;
	case 2:
		{
			Vector3 stiffness;
			stiffness = value["Stiffness"].ToVector3();
			CameraTrackerData data(stiffness, 1.0f, 0.3f);
			if (!value["MinGround"].IsNil())
				data.m_minGround = value.GetFloat("MinGround");
			if (!value["ClampGround"].IsNil())
				data.m_clampGround = value.GetFloat("ClampGround");
			m_camera->SetTracker(new CameraTracker2(m_camera));
			SetTrackerData(data);
		}
		break;
	}
}

// FUNCTION: FLATOUT 0x0048a9d0
// name: inferred - see "Area" 0x663074, a list of points
void CameraScript::LoadArea(const LuaValue &value)
{
	CameraArea *area = new CameraArea;
	int numPoints = value.GetCount();
	for (int i = 0; i < numPoints; i++)
		area->AddPoint(value[i + 1].ToVector2());
	m_camera->SetArea(area);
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

// FUNCTION: FLATOUT 0x0048ab80
// name: inferred - writes the table of the camera
void CameraScript::SaveCamera(int index)
{
	CameraProperties properties;
	GetProperties(properties);
	Print("\t[%d]=", index + 1);
	Print("\t{");
	Print("\t\tAnimationType=%d,", properties.m_animationType);
	Print("\t\tPositionType=%d,", properties.m_positionType);
	Print("\t\tTargetType=%d,", properties.m_targetType);
	Print("\t\tZoomType=%d,", properties.m_zoomType);
	Print("\t\tTrackerType=%d,", properties.m_trackerType);
	Print("\t\tNearClipping=%f,", properties.m_nearClipping);
	Print("\t\tFarClipping=%f,", properties.m_farClipping);
	Print("\t\tMinDisplayTime=%f,", properties.m_minDisplayTime);
	Print("\t\tMaxDisplayTime=%f,", properties.m_maxDisplayTime);
	SavePositionFrames(properties.m_positionType);
	SaveTargetFrames(properties.m_targetType);
	SaveZoomFrames(properties.m_zoomType);
	SaveAnimationFrames(properties.m_animationType);
	SaveTracker(properties.m_trackerType);
	SaveArea();
	Print("\t},");
}

// FUNCTION: FLATOUT 0x0048acb0
// name: inferred - writes "PositionFrames"
void CameraScript::SavePositionFrames(int type)
{
	Print("\t\tPositionFrames=");
	Print("\t\t{");
	for (unsigned int i = 0; i < GetNumFrames(); i++)
	{
		Print("\t\t\t[%d]=", i + 1);
		Print("\t\t\t{");
		switch (type)
		{
		case 1:
			{
				PositionFrame1 frame;
				GetPositionFrame1(i, frame);
				Print("\t\t\t\tPosition={%f, %f, %f},", frame.m_position[0], frame.m_position[1], frame.m_position[2]);
			}
			break;
		case 2:
			{
				PositionFrame2 frame;
				GetPositionFrame2(i, frame);
				Print("\t\t\t\tOffset={%f, %f, %f},", frame.m_offset[0], frame.m_offset[1], frame.m_offset[2]);
			}
			break;
		case 3:
			{
				PositionFrame3 frame;
				GetPositionFrame3(i, frame);
				Print("\t\t\t\tOffset={%f, %f, %f},", frame.m_offset[0], frame.m_offset[1], frame.m_offset[2]);
			}
			break;
		case 4:
			{
				PositionFrame4 frame;
				GetPositionFrame4(i, frame);
				Print("\t\t\t\tOffset={%f, %f, %f},", frame.m_offset[0], frame.m_offset[1], frame.m_offset[2]);
			}
			break;
		}
		Print("\t\t\t},");
	}
	Print("\t\t},");
}

// FUNCTION: FLATOUT 0x0048ae30
// name: inferred - writes "TargetFrames"
void CameraScript::SaveTargetFrames(int type)
{
	if (type == -1)
		return;
	Print("\t\tTargetFrames=");
	Print("\t\t{");
	for (unsigned int i = 0; i < GetNumFrames(); i++)
	{
		Print("\t\t\t[%d]=", i + 1);
		Print("\t\t\t{");
		switch (type)
		{
		case 1:
			{
				TargetFrame1 frame;
				GetTargetFrame1(i, frame);
				Print("\t\t\t\tPosition={%f, %f, %f},", frame.m_position[0], frame.m_position[1], frame.m_position[2]);
			}
			break;
		case 2:
			{
				TargetFrame2 frame;
				GetTargetFrame2(i, frame);
				Print("\t\t\t\tOffset={%f, %f, %f},", frame.m_offset[0], frame.m_offset[1], frame.m_offset[2]);
			}
			break;
		}
		Print("\t\t\t},");
	}
	Print("\t\t},");
}

// FUNCTION: FLATOUT 0x0048af40
// name: inferred - writes "ZoomFrames"
void CameraScript::SaveZoomFrames(int type)
{
	Print("\t\tZoomFrames=");
	Print("\t\t{");
	for (unsigned int i = 0; i < GetNumFrames(); i++)
	{
		Print("\t\t\t[%d]=", i + 1);
		Print("\t\t\t{");
		switch (type)
		{
		case 1:
			{
				ZoomFrame1 frame;
				GetZoomFrame1(i, frame);
				Print("\t\t\t\tFOV=%f,", frame.m_fov);
			}
			break;
		case 2:
			{
				ZoomFrame2 frame;
				GetZoomFrame2(i, frame);
				Print("\t\t\t\tFOV=%f,", frame.m_fov);
				Print("\t\t\t\tVirtualDistance=%f,", frame.m_virtualDistance);
			}
			break;
		}
		Print("\t\t\t},");
	}
	Print("\t\t},");
}

// FUNCTION: FLATOUT 0x0048b040
// name: inferred - writes "AnimationFrames"
void CameraScript::SaveAnimationFrames(int type)
{
	if (type == 1)
		return;
	Print("\t\tAnimationFrames=");
	Print("\t\t{");
	for (unsigned int i = 0; i < GetNumFrames(); i++)
	{
		Print("\t\t\t[%d]=", i + 1);
		Print("\t\t\t{");
		switch (type)
		{
		case 2:
			{
				AnimationFrame2 frame;
				GetAnimationFrame2(i, frame);
				Print("\t\t\t\tCarPosition={%f, %f, %f},", frame.m_carPosition[0], frame.m_carPosition[1], frame.m_carPosition[2]);
			}
			break;
		case 3:
			{
				AnimationFrame3 frame;
				GetAnimationFrame3(i, frame);
				Print("\t\t\t\tTime=%f,", frame.m_time);
			}
			break;
		}
		Print("\t\t\t},");
	}
	Print("\t\t},");
}

// FUNCTION: FLATOUT 0x0048b140
// name: inferred - writes "TrackerData"
void CameraScript::SaveTracker(int type)
{
	if (type == 2)
	{
		CameraTrackerData data;
		GetTrackerData(data);
		Print("\t\tTrackerData=");
		Print("\t\t{");
		Print("\t\t\tStiffness={%f, %f, %f},", data.m_stiffness[0], data.m_stiffness[1], data.m_stiffness[2]);
		Print("\t\t\tMinGround=%f,", data.m_minGround);
		Print("\t\t\tClampGround=%f,", data.m_clampGround);
		Print("\t\t},");
	}
}

// FUNCTION: FLATOUT 0x0048b1e0
// name: inferred - writes "Area"
void CameraScript::SaveArea()
{
	CameraArea *area = (*m_cameras)[m_current]->m_area;
	if (area)
	{
		Print("\t\tArea=");
		Print("\t\t{");
		for (int i = 0; i < area->GetNumPoints(); i++)
		{
			const Vector2 &point = area->GetPoint(i);
			Print("\t\t\t[%d]={%f, %f},", i + 1, point.x, point.y);
		}
		Print("\t\t},");
	}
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

// FUNCTION: FLATOUT 0x0048b2c0
// name: inferred - reads the names of "Templates" 0x663150
void CameraScript::LoadTemplates()
{
	int count = m_templateScript.GetGlobal("Templates").GetCount();
	m_templates.Reserve(count);
	for (int i = 0; i < count; i++)
	{
		LuaValue value = m_templateScript["Templates"][i + 1];
		m_templates.Add(new String(value.GetString("Name")));
	}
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
