// The parts of a camera: animation, position, target, zoom, area.
// File name: inferred (functions 0x47ee50..0x487b20 share the classes of Camera.h).
#include "Camera.h"

Heap g_cameraHeap;
unsigned int g_cameraMemory;

// FUNCTION: FLATOUT 0x0047ee50
// name: inferred - returns the member at +0x24
int Camera::GetUnk24()
{
	return m_unk24;
}

// FUNCTION: FLATOUT 0x0047ee60
// name: inferred - constructor, stores the vtable 0x662974
Camera::Camera() : m_position(NULL), m_target(NULL), m_zoom(NULL), m_animation(NULL), m_area(NULL), m_tracker(NULL),
	m_unk24(0), m_enabled(false), m_fixedFrame(-1), m_minDisplayTime(4.0f), m_maxDisplayTime(9.0f), m_numUpdates(0)
{
}

// FUNCTION: FLATOUT 0x0047eef0
// name: inferred - copy constructor, clones every part
Camera::Camera(const Camera &camera) : CameraBase(camera)
{
	m_position = NULL;
	m_target = NULL;
	m_zoom = NULL;
	m_animation = NULL;
	m_area = NULL;
	m_tracker = NULL;
	if (camera.m_position)
		m_position = camera.m_position->Clone();
	if (camera.m_target)
		m_target = camera.m_target->Clone();
	if (camera.m_zoom)
		m_zoom = camera.m_zoom->Clone();
	if (camera.m_animation)
		m_animation = camera.m_animation->Clone();
	if (camera.m_area)
		m_area = camera.m_area->Clone();
	if (camera.m_tracker)
		m_tracker = camera.m_tracker->Clone();
	m_tracker->m_camera = this;
	m_unk24 = camera.m_unk24;
	m_enabled = camera.m_enabled;
	m_fixedFrame = camera.m_fixedFrame;
	m_unk30 = camera.m_unk30;
	m_unk34 = camera.m_unk34;
	m_minDisplayTime = camera.m_minDisplayTime;
	m_maxDisplayTime = camera.m_maxDisplayTime;
	m_numUpdates = camera.m_numUpdates;
}

// FUNCTION: FLATOUT 0x0047efc0
// name: inferred - returns a copy
Camera *Camera::Clone()
{
	return new Camera(*this);
}

// FUNCTION: FLATOUT 0x0047f010
// name: inferred - destructor, deletes every part
Camera::~Camera()
{
	delete m_animation;
	delete m_position;
	delete m_target;
	delete m_zoom;
	delete m_tracker;
	delete m_area;
}

// FUNCTION: FLATOUT 0x0047f1d0
// name: inferred - hands the frame of the animation, or the fixed one, to position, target and zoom
void Camera::UpdateFrame()
{
	int frame;
	float fraction;
	if (m_fixedFrame == -1)
		m_animation->GetFrame(frame, fraction);
	else
	{
		frame = m_fixedFrame;
		fraction = 0.0f;
	}
	m_position->m_frame = frame;
	m_position->m_fraction = fraction;
	if (m_target)
	{
		m_target->m_frame = frame;
		m_target->m_fraction = fraction;
	}
	m_zoom->m_frame = frame;
	m_zoom->m_fraction = fraction;
}

// FUNCTION: FLATOUT 0x0047f240
// name: inferred - starts the tracker again and clears three values of the view
void Camera::Reset(CameraView *view, const Matrix *carMatrix, const Matrix *targetMatrix)
{
	if (m_tracker)
		m_tracker->Reset(view, carMatrix, targetMatrix);
	m_numUpdates = 0;
	view->m_velocity = Vector3(0.0f, 0.0f, 0.0f);
}

// FUNCTION: FLATOUT 0x0047f390
// name: inferred - returns a copy
CameraAnimation *CameraAnimation1::Clone()
{
	return new CameraAnimation1(*this);
}

// FUNCTION: FLATOUT 0x0047f3e0
// name: inferred - always the same frame
void CameraAnimation1::GetFrame(int &frame, float &fraction)
{
	frame = m_frame;
	fraction = 0.0f;
}

// FUNCTION: FLATOUT 0x0047f440
// name: inferred - returns a copy
CameraAnimation *CameraAnimation3::Clone()
{
	return new CameraAnimation3(*this);
}

// FUNCTION: FLATOUT 0x0047f4b0
// name: inferred - the next update starts at 0
void CameraAnimation3::Restart()
{
	m_restart = true;
}

// FUNCTION: FLATOUT 0x0047f4c0
// name: inferred - see "AnimationFrames" in 0x48a600
void CameraAnimation3::SetNumFrames(int count)
{
	m_frames->Resize(count);
}

// FUNCTION: FLATOUT 0x0047f5a0
// name: inferred - returns a copy
CameraAnimation *CameraAnimation2::Clone()
{
	return new CameraAnimation2(*this);
}

// FUNCTION: FLATOUT 0x0047f5f0
// name: inferred - see "AnimationFrames" in 0x48a600
void CameraAnimation2::SetNumFrames(int count)
{
	m_heights.Resize(count);
	m_spline.SetNumPoints(count);
}

// FUNCTION: FLATOUT 0x0047f650
// name: inferred - returns a copy
CameraPosition *CameraPosition1::Clone()
{
	return new CameraPosition1(*this);
}

// FUNCTION: FLATOUT 0x0047f6a0
// name: inferred - number of points of the curve
unsigned int CameraPosition1::GetNumFrames()
{
	return m_spline.m_points.GetCount();
}

// FUNCTION: FLATOUT 0x0047f6c0
// name: inferred - see "PositionFrames" in 0x489f50
void CameraPosition1::SetNumFrames(int count)
{
	m_spline.SetNumPoints(count);
}

// FUNCTION: FLATOUT 0x0047f6e0
// name: inferred - puts the start values of the constructor back
void CameraPosition1::UpdateFrames()
{
	m_unk88 = -1.0f;
	m_unk8C = -9999.0f;
}

// FUNCTION: FLATOUT 0x0047f770
// name: inferred - returns a copy
CameraPosition *CameraPosition2::Clone()
{
	return new CameraPosition2(*this);
}

// FUNCTION: FLATOUT 0x0047f8c0
// name: inferred - returns a copy
CameraPosition *CameraPosition3::Clone()
{
	return new CameraPosition3(*this);
}

// FUNCTION: FLATOUT 0x0047f9f0
// name: inferred - returns a copy
CameraPosition *CameraPosition4::Clone()
{
	return new CameraPosition4(*this);
}

// FUNCTION: FLATOUT 0x0047fa80
// name: inferred - "PositionType" 0x663134 has this value for the class (0x485630, 0x4862c0)
int CameraPosition4::GetType()
{
	return 4;
}

// FUNCTION: FLATOUT 0x0047fa90
// name: inferred - see "PositionFrames" in 0x489f50; the linker folded the copies of the types 3 and 4 into this one
void CameraPosition2::SetNumFrames(int count)
{
	m_frames->Clear();
	m_frames->Resize(count);
}

// FUNCTION: FLATOUT 0x0047fba0
// name: inferred - returns a copy
CameraTarget *CameraTarget1::Clone()
{
	return new CameraTarget1(*this);
}

// FUNCTION: FLATOUT 0x0047fc30
// name: inferred - number of positions
unsigned int CameraTarget1::GetNumFrames()
{
	return m_frames->GetCount();
}

// FUNCTION: FLATOUT 0x0047fcf0
// name: inferred - returns a copy
CameraTarget *CameraTarget2::Clone()
{
	return new CameraTarget2(*this);
}

// FUNCTION: FLATOUT 0x0047fd80
// name: inferred - see "TargetFrames" in 0x48a2b0; the linker folded the copy of the type 2 into this one
void CameraTarget1::SetNumFrames(int count)
{
	m_frames->Clear();
	m_frames->Resize(count);
}

// FUNCTION: FLATOUT 0x0047fe90
// name: inferred - returns a copy
CameraZoom *CameraZoom1::Clone()
{
	return new CameraZoom1(*this);
}

// FUNCTION: FLATOUT 0x0047ff20
// name: inferred - see "ZoomFrames" in 0x48a490
void CameraZoom1::SetNumFrames(int count)
{
	m_frames->Clear();
	m_frames->Resize(count);
}

// FUNCTION: FLATOUT 0x0047ff80
// name: inferred - number of values
unsigned int CameraZoom1::GetNumFrames()
{
	return m_frames->GetCount();
}

// FUNCTION: FLATOUT 0x00480030
// name: inferred - returns a copy
CameraZoom *CameraZoom2::Clone()
{
	return new CameraZoom2(*this);
}

// FUNCTION: FLATOUT 0x004800d0
// name: inferred - see "ZoomFrames" in 0x48a490
void CameraZoom2::SetNumFrames(int count)
{
	m_frames->Clear();
	m_frames->Resize(count);
}

// FUNCTION: FLATOUT 0x00480130
// name: inferred - number of values
unsigned int CameraZoom2::GetNumFrames()
{
	return m_frames->GetCount();
}

// FUNCTION: FLATOUT 0x004801e0
// name: inferred - returns a copy
CameraArea *CameraArea::Clone()
{
	return new CameraArea(*this);
}

// FUNCTION: FLATOUT 0x004802b0
// name: inferred - time since the start
void CameraAnimation3::Update(float time)
{
	if (m_restart)
	{
		m_time = 0.0f;
		m_restart = false;
	}
	else
		m_time += time;
}

// FUNCTION: FLATOUT 0x004802d0
// name: inferred - frame whose time contains the time since the start
void CameraAnimation3::GetFrame(int &frame, float &fraction)
{
	float end = 0.0f;
	frame = 0;
	for (unsigned int i = 0; i < m_frames->GetCount(); i++)
	{
		end += (*m_frames)[i].m_time;
		if (end > m_time)
			break;
		frame++;
	}
	if (frame == (int)m_frames->GetCount())
		frame = m_frames->GetCount() - 1;
	float rest = end - m_time;
	if (rest < 0.0f)
		rest = 0.0f;
	float length = (*m_frames)[frame].m_time;
	if (length != 0.0f)
		fraction = (length - rest) / length;
	else
		fraction = 0.0f;
}

// FUNCTION: FLATOUT 0x00480390
// name: inferred - adds up the times of all frames and starts again
void CameraAnimation3::UpdateLength()
{
	m_length = 0.0f;
	for (unsigned int i = 0; i < m_frames->GetCount(); i++)
		m_length += (*m_frames)[i].m_time;
	Restart();
}

// FUNCTION: FLATOUT 0x004803e0
// name: inferred - constructor, stores the vtable 0x662af8
CameraAnimation2::CameraAnimation2()
{
	m_unk78 = 0.0f;
	m_spline.m_unk34 = 3;
	m_spline.SetNumTangents(20);
}

// FUNCTION: FLATOUT 0x00480530
// name: inferred - copy constructor; the curve is built empty and assigned
CameraAnimation2::CameraAnimation2(const CameraAnimation2 &animation) : m_frames(animation.m_frames)
{
	m_heights = animation.m_heights;
	m_spline = animation.m_spline;
	m_unk78 = animation.m_unk78;
}

// FUNCTION: FLATOUT 0x004808f0
// name: inferred - the search for the nearest point starts at the beginning
void CameraAnimation2::Restart()
{
	m_unk78 = 0.0f;
}

// FUNCTION: FLATOUT 0x00480900
// name: inferred - copy constructor; +0x8C and +0x90 also get the value of +0x88
CameraPosition1::CameraPosition1(const CameraPosition1 &position) : CameraPosition(position)
{
	m_spline = position.m_spline;
	m_unk88 = position.m_unk88;
	m_unk8C = position.m_unk88;
	m_unk90 = position.m_unk88;
	m_unk94 = position.m_unk94;
}

// FUNCTION: FLATOUT 0x00481c10
// name: inferred - offset of the active frame; the linker folded the copy of the type 4 into this one
Vector3 CameraPosition3::GetOffset()
{
	const Vector3 &offset = (*m_frames)[m_frame].m_offset;
	return Vector3(offset.x, offset.y, offset.z);
}

// FUNCTION: FLATOUT 0x004828f0
// name: inferred - copy constructor
CameraArea::CameraArea(const CameraArea &area) : m_points(area.m_points), m_min(area.m_min), m_max(area.m_max)
{
}

// FUNCTION: FLATOUT 0x004829a0
// name: inferred - smallest rectangle around all points
void CameraArea::UpdateBounds()
{
	m_min.x = 99999.0f;
	m_min.y = 99999.0f;
	m_max.x = -99999.0f;
	m_max.y = -99999.0f;
	for (unsigned int i = 0; i < m_points.GetCount(); i++)
	{
		m_min.x = MinFloat(m_points[i].x, m_min.x);
		m_min.y = MinFloat(m_points[i].y, m_min.y);
		m_max.x = MaxFloat(m_points[i].x, m_max.x);
		m_max.y = MaxFloat(m_points[i].y, m_max.y);
	}
}

// FUNCTION: FLATOUT 0x00484c60
// name: inferred - returns a copy
CameraTracker *CameraTracker1::Clone()
{
	return new CameraTracker1(*this);
}

// FUNCTION: FLATOUT 0x00484cc0
// name: inferred - returns a copy
CameraTracker *CameraTracker2::Clone()
{
	return new CameraTracker2(*this);
}

// FUNCTION: FLATOUT 0x00487b20
// name: inferred - copy constructor, leaves out +0x20
CameraTracker2::CameraTracker2(const CameraTracker2 &tracker) : CameraTracker(tracker), m_unk8(tracker.m_unk8), m_unkC(tracker.m_unkC), m_unk10(tracker.m_unk10),
	m_unk14(tracker.m_unk14), m_unk18(tracker.m_unk18), m_unk1C(tracker.m_unk1C), m_data(tracker.m_data)
{
}
