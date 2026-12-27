// The parts of a camera: animation, position, target, zoom, area.
// File name: inferred (functions 0x47ee50..0x487b20 share the classes of Camera.h).
#include "FloatToInt.h"
#include <math.h>
#include "Camera.h"
#include "Car.h"
#include "Game.h"
#include "Player.h"
#include "Race.h"
#include "RaceLoop.h"
#include "Random.h"
#include "SoundMath.h"
#include "TrackCollision.h"
#include "VectorTools.h"

Heap g_cameraHeap(0x8000, 0x400);
unsigned int g_cameraMemory;
int g_unk6C0024;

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

// FUNCTION: FLATOUT 0x0047f070
// name: inferred - moves the view by the parts of the camera, they see the time only during the update
void Camera::Update(float time)
{
	CameraView *view = g_raceScreens->m_view;
	Vector3 oldPosition;
	oldPosition.x = view->m_matrix.m[3][0];
	oldPosition.y = view->m_matrix.m[3][1];
	oldPosition.z = view->m_matrix.m[3][2];
	if (!m_enabled)
		return;
	m_animation->Update(time);
	UpdateFrame();
	if (m_position)
	{
		m_position->m_time = time;
		if (m_numUpdates < 4)
			m_position->m_unk18 = false;
		else
			m_position->m_unk18 = m_animation->Unk1C();
	}
	int numUpdates = ++m_numUpdates;
	if (m_target)
		m_target->m_time = time;
	if (m_zoom)
		m_zoom->m_time = time;
	m_tracker->Update(time, view);
	if (m_position)
	{
		m_position->m_time = 0.0f;
		m_position->m_unk18 = false;
	}
	if (m_target)
		m_target->m_time = 0.0f;
	if (m_zoom)
		m_zoom->m_time = 0.0f;
	if (m_zoom->GetType() == 2)
		view->m_nearClipping = 3.0f;
	else
		view->m_nearClipping = m_nearClipping;
	view->m_farClipping = m_farClipping;
	view->m_velocity = (*(const Vector3 *)view->m_matrix.m[3] - oldPosition) * time;
	if (numUpdates == 1)
		g_raceScreens->m_view->ResetMatrices();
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
	m_length = -1.0f;
	m_speed = -9999.0f;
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
	m_spline.m_numSearches = 3;
	m_spline.SetNumSamples(20);
}

// FUNCTION: FLATOUT 0x00480530
// name: inferred - copy constructor; the curve is built empty and assigned
CameraAnimation2::CameraAnimation2(const CameraAnimation2 &animation) : m_frames(animation.m_frames)
{
	m_heights = animation.m_heights;
	m_spline = animation.m_spline;
	m_unk78 = animation.m_unk78;
}

// FUNCTION: FLATOUT 0x004807e0
// name: inferred - the segment of the curve that is nearest to the car
void CameraAnimation2::GetFrame(int &frame, float &fraction)
{
	if (m_frames->GetCount() == 1)
	{
		frame = 0;
		fraction = 0.0f;
		return;
	}
	const Matrix *matrix = g_raceScreens->m_carMatrix;
	Vector2 point(matrix->m[3][0], matrix->m[3][2]);
	float position = m_spline.FindNearest(point, m_unk78);
	m_unk78 = position;
	int segment = m_spline.GetSegment(position);
	frame = segment;
	if (segment == m_frames->GetCount() - 1)
	{
		fraction = 0.0f;
		return;
	}
	if (segment < 0)
	{
		fraction = 0.0f;
		return;
	}
	float start = m_spline.GetSegmentStart(segment);
	position -= start;
	fraction = position / (m_spline.GetSegmentStart(segment + 1) - start);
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
	m_length = position.m_length;
	m_speed = position.m_length;
	m_acceleration = position.m_length;
	m_error = position.m_error;
}

// FUNCTION: FLATOUT 0x00480bd0
// name: inferred - point of the curve; between two cuts the camera follows the wanted length with a limited acceleration instead of jumping
Vector3 CameraPosition1::GetPosition()
{
	float position = m_spline.GetPosition(m_frame, m_fraction);
	float length = m_spline.GetLength(position, 10);
	if (m_unk18)
	{
		if (fabsf(m_time) > 1e-7f)
		{
			float time = m_time;
			if (fabsf(m_length + 1.0f) > 0.0001f)
			{
				if (fabsf(m_speed + 9999.0f) < 0.1f)
				{
					m_acceleration = 0.0f;
					m_error = 0.0f;
					m_speed = (length - m_length) / time;
				}
				else
				{
					float change = time * m_acceleration;
					m_length += (change * 0.5f + m_speed) * time;
					float error = length - m_length;
					float errorSpeed = (m_error - error) / time;
					m_error = error;
					float damping = errorSpeed * 30.0f;
					float spring = error * 30.0f;
					m_speed += change;
					if (m_speed > 150.0f)
					{
						m_speed = 150.0f;
						m_acceleration = 0.0f;
					}
					if (m_speed < -150.0f)
					{
						m_speed = -150.0f;
						m_acceleration = 0.0f;
					}
					else
						m_acceleration = spring - damping;
					if (fabsf(error) > 0.05f)
						position = m_spline.FindLength(m_length, 10);
				}
			}
			else
				m_length = length;
		}
	}
	else
	{
		float rate = 1.0f / m_time;
		float speed = (length - m_length) * rate;
		m_acceleration = (speed - m_speed) * rate;
		m_speed = speed;
		m_length = length;
		m_error = 0.0f;
	}
	return m_spline.GetPoint(position);
}

// FUNCTION: FLATOUT 0x00480dc0
// name: inferred - way from the camera to the car, in the space of the car
Vector3 &CameraPosition1::GetOffset(Vector3 &offset)
{
	const Matrix *carMatrix = g_raceScreens->m_carMatrix;
	Vector3 distance = *(const Vector3 *)carMatrix->m[3] - GetPosition();
	Matrix matrix = *carMatrix;
	matrix.Invert();
	Rotate(distance, matrix);
	offset = distance;
	return offset;
}

// FUNCTION: FLATOUT 0x00480eb0
// name: inferred - point on the curve through the frames, which move with the car. The original has inline assembly for the products, stays OPEN
Vector3 CameraPosition2::GetPosition()
{
	const Matrix &carMatrix = *g_raceScreens->m_carMatrix;
	SplineSegment<Vector3> segment;
	Vector3 position;
	segment.Clear();
	if (m_frame != 0)
	{
		TransformPoint(position, (*m_frames)[m_frame - 1].GetOffset(), carMatrix);
		segment.SetBefore(position);
	}
	TransformPoint(position, (*m_frames)[m_frame].GetOffset(), carMatrix);
	segment.SetStart(position);
	if (m_frame + 1 < m_frames->GetCount())
	{
		TransformPoint(position, (*m_frames)[m_frame + 1].GetOffset(), carMatrix);
		segment.SetEnd(position);
	}
	if (m_frame + 2 < m_frames->GetCount())
	{
		TransformPoint(position, (*m_frames)[m_frame + 2].GetOffset(), carMatrix);
		segment.SetAfter(position);
	}
	return segment.Interpolate(m_fraction);
}

// FUNCTION: FLATOUT 0x00481430
// name: inferred - offset on the curve through the frames
Vector3 &CameraPosition2::GetOffset(Vector3 &offset)
{
	SplineSegment<Vector3> segment;
	segment.Clear();
	if (m_frame != 0)
	{
		segment.SetBefore((*m_frames)[m_frame - 1].GetOffset());
	}
	PositionFrame2 *frames = &(*m_frames)[0];
	segment.SetStart(frames[m_frame].GetOffset());
	if (m_frame + 1 < m_frames->GetCount())
	{
		segment.SetEnd(frames[m_frame + 1].GetOffset());
	}
	if (m_frame + 2 < m_frames->GetCount())
	{
		segment.SetAfter(frames[m_frame + 2].GetOffset());
	}
	segment.Interpolate(offset, m_fraction);
	return offset;
}

// FUNCTION: FLATOUT 0x00481750
// name: inferred - the frame counts from the place of the driver
Vector3 CameraPosition4::GetPosition()
{
	const Matrix &matrix = *g_raceScreens->m_carMatrix;
	Vector3 point = g_raceScreens->m_player->m_car->m_driverPlace;
	point += (*m_frames)[m_frame].GetOffset();
	Vector3 position;
	TransformPoint(position, point, matrix);
	return position;
}

// FUNCTION: FLATOUT 0x00481850
// name: inferred - the view of the driver: m_unk2774 of the car moves and tilts it
void CameraPosition4::GetMatrix(Matrix &matrix)
{
	const Car *car = g_raceScreens->m_player->m_car;
	const Matrix &carMatrix = *g_raceScreens->m_carMatrix;
	Vector3 point = car->m_driverPlace;
	const PositionFrame4 &frame = (*m_frames)[m_frame];
	point += frame.GetOffset();
	Vector3 front(0.0f, 0.0f, 1.0f);
	point.x -= car->m_unk2774.x * 0.024f;
	point.y -= car->m_unk2774.y * 0.027f;
	point.z -= car->m_unk2774.z * 0.024f;

	float side = -car->m_unk2774.x;
	float ahead = -car->m_unk2774.z;
	Vector3 up(side * 0.1f, 1.0f, ahead * 0.05f + 0.02f);
	Normalize(up);
	Vector3 right;
	SetCross(right, up, front);
	Matrix rotation;
	rotation.m[0][0] = right.x;
	rotation.m[0][1] = right.y;
	rotation.m[0][2] = right.z;
	rotation.m[1][0] = up.x;
	rotation.m[1][1] = up.y;
	rotation.m[1][2] = up.z;
	SetCross(right, *(const Vector3 *)rotation.m[0], *(const Vector3 *)rotation.m[1]);
	rotation.m[2][0] = right.x;
	rotation.m[2][1] = right.y;
	rotation.m[2][2] = right.z;
	matrix = carMatrix;
	matrix.Multiply(rotation);

	Vector3 position;
	TransformPoint(position, point, carMatrix, *(const Vector3 *)carMatrix.m[3]);
	matrix.SetPosition(position);
}

// FUNCTION: FLATOUT 0x00481b40
// name: inferred - the frame moves with the car. The original has inline assembly for the product, so this stays OPEN
Vector3 CameraPosition3::GetPosition()
{
	const Matrix &carMatrix = *g_raceScreens->m_carMatrix;
	Vector3 position;
	position = (*m_frames)[m_frame].GetOffset();
	TransformPoint(position, position, carMatrix);
	return position;
}

// FUNCTION: FLATOUT 0x00481c10
// name: inferred - offset of the active frame; the linker folded the copy of the type 4 into this one
Vector3 &CameraPosition3::GetOffset(Vector3 &offset)
{
	offset = (*m_frames)[m_frame].GetOffset();
	return offset;
}

// FUNCTION: FLATOUT 0x00481c40
// name: inferred - moves by the offset, then by the matrix of the car
void CameraPosition3::GetMatrix(Matrix &matrix)
{
	PositionFrame3 frame;
	GetFrame(m_frame, frame);
	matrix.Reset();
	matrix.SetPosition(frame.GetOffset());
	matrix *= *g_raceScreens->m_carMatrix;
}

// FUNCTION: FLATOUT 0x00481cc0
// name: inferred - point on the curve through the frames
Vector3 CameraTarget1::GetTarget()
{
	SplineSegment<Vector3> segment;
	segment.Clear();
	if (m_frame != 0)
	{
		segment.SetBefore((*m_frames)[m_frame - 1].GetPosition());
	}
	TargetFrame1 *frames = &(*m_frames)[0];
	segment.SetStart(frames[m_frame].GetPosition());
	if (m_frame + 1 < m_frames->GetCount())
	{
		segment.SetEnd(frames[m_frame + 1].GetPosition());
	}
	if (m_frame + 2 < m_frames->GetCount())
	{
		segment.SetAfter(frames[m_frame + 2].GetPosition());
	}
	return segment.Interpolate(m_fraction);
}

// FUNCTION: FLATOUT 0x00481fe0
// name: inferred - point on the curve through the frames, which move with the target. The original has inline assembly for the products, stays OPEN
Vector3 CameraTarget2::GetTarget()
{
	const Matrix &targetMatrix = *g_raceScreens->m_targetMatrix;
	SplineSegment<Vector3> segment;
	Vector3 position;
	segment.Clear();
	if (m_frame != 0)
	{
		TransformPoint(position, (*m_frames)[m_frame - 1].GetOffset(), targetMatrix);
		segment.SetBefore(position);
	}
	TransformPoint(position, (*m_frames)[m_frame].GetOffset(), targetMatrix);
	segment.SetStart(position);
	if (m_frame + 1 < m_frames->GetCount())
	{
		TransformPoint(position, (*m_frames)[m_frame + 1].GetOffset(), targetMatrix);
		segment.SetEnd(position);
	}
	if (m_frame + 2 < m_frames->GetCount())
	{
		TransformPoint(position, (*m_frames)[m_frame + 2].GetOffset(), targetMatrix);
		segment.SetAfter(position);
	}
	return segment.Interpolate(m_fraction);
}

// FUNCTION: FLATOUT 0x00482560
// name: inferred - field of view between the frames
float CameraZoom1::GetFov(float value)
{
	SplineSegment<float> segment;
	segment.Clear();
	if (m_frame != 0)
	{
		segment.SetBefore(DegreesToRadians((*m_frames)[m_frame - 1].m_fov));
	}
	ZoomFrame1 *frames = &(*m_frames)[0];
	segment.SetStart(DegreesToRadians(frames[m_frame].m_fov));
	if (m_frame + 1 < m_frames->GetCount())
	{
		segment.SetEnd(DegreesToRadians(frames[m_frame + 1].m_fov));
	}
	if (m_frame + 2 < m_frames->GetCount())
	{
		segment.SetAfter(DegreesToRadians(frames[m_frame + 2].m_fov));
	}
	return segment.Interpolate(m_fraction);
}

// FUNCTION: FLATOUT 0x004826a0
// name: inferred - field of view between the frames, for a distance if there is one
float CameraZoom2::GetFov(float value)
{
	SplineSegment<float> segment;
	if (value > 0.0f)
	{
		segment.Clear();
		if (m_frame != 0)
		{
			segment.SetBefore(GetViewAngle((*m_frames)[m_frame - 1].m_fov, (*m_frames)[m_frame - 1].m_virtualDistance, value));
		}
		segment.SetStart(GetViewAngle((*m_frames)[m_frame].m_fov, (*m_frames)[m_frame].m_virtualDistance, value));
		if (m_frame + 1 < m_frames->GetCount())
		{
			segment.SetEnd(GetViewAngle((*m_frames)[m_frame + 1].m_fov, (*m_frames)[m_frame + 1].m_virtualDistance, value));
		}
		if (m_frame + 2 < m_frames->GetCount())
		{
			segment.SetAfter(GetViewAngle((*m_frames)[m_frame + 2].m_fov, (*m_frames)[m_frame + 2].m_virtualDistance, value));
		}
	}
	else
	{
		segment.Clear();
		if (m_frame != 0)
		{
			segment.SetBefore(DegreesToRadians((*m_frames)[m_frame - 1].m_fov));
		}
		ZoomFrame2 *frames = &(*m_frames)[0];
		segment.SetStart(DegreesToRadians(frames[m_frame].m_fov));
		if (m_frame + 1 < m_frames->GetCount())
		{
			segment.SetEnd(DegreesToRadians(frames[m_frame + 1].m_fov));
		}
		if (m_frame + 2 < m_frames->GetCount())
		{
			segment.SetAfter(DegreesToRadians(frames[m_frame + 2].m_fov));
		}
	}
	return segment.Interpolate(m_fraction);
}

// FUNCTION: FLATOUT 0x004828f0
// name: inferred - copy constructor; the points are built empty and assigned, the exe compares the empty array with the new size
CameraArea::CameraArea(const CameraArea &area)
{
	m_points = area.m_points;
	m_min = area.m_min;
	m_max = area.m_max;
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

// FUNCTION: FLATOUT 0x00482a60
// name: inferred - counts the edges that a line from the point crosses
bool CameraArea::Contains(const Vector2 &point) const
{
	if (!(point.x >= m_min.x && point.x <= m_max.x && point.y >= m_min.y && point.y <= m_max.y))
		return false;
	bool inside = false;
	const Vector2 *previous = m_points.m_begin;
	bool above = point.y >= previous->y;
	for (unsigned int i = 0; i < m_points.GetCount(); i++)
	{
		const Vector2 *next = i == m_points.GetCount() - 1 ? m_points.m_begin : &m_points.m_begin[i + 1];
		previous = &m_points.m_begin[i];
		bool nextAbove = point.y >= next->y;
		if (above != nextAbove)
		{
			if (((next->y - point.y) * (previous->x - next->x) >= (next->x - point.x) * (previous->y - next->y)) == nextAbove)
				inside = !inside;
		}
		above = nextAbove;
	}
	return inside;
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

// FUNCTION: FLATOUT 0x004875e0
// name: inferred - puts the view at a position and turns it to the target. The original has inline assembly for the cross products, stays OPEN
void CameraTracker::SetView(const Vector3 &position, const Vector3 &target, CameraView *view)
{
	if (g_raceScreens->m_player->m_unk378)
		g_raceScreens->m_view->ResetMatrices();
	Vector3 direction;
	direction.x = target.x - position.x;
	direction.y = target.y - position.y;
	direction.z = target.z - position.z;
	view->m_matrix.SetPosition(position);
	Vector3 &right = *(Vector3 *)view->m_matrix.m[0];
	Vector3 &up = *(Vector3 *)view->m_matrix.m[1];
	Vector3 &front = *(Vector3 *)view->m_matrix.m[2];
	Vector3 above(0.0f, 1.0f, 0.0f);
	if (GetType() == 1 && g_raceScreens->m_player->m_unk374)
		front = Vector3(-direction.x, -direction.y, -direction.z);
	else
		front = direction;
	if (front.LengthSquared() == 0.0f)
		front.z = 0.1f;
	Normalize(front);
	SetCross(right, above, front);
	if (right.LengthSquared() == 0.0f)
		right.z = 0.1f;
	Normalize(right);
	SetCross(up, front, right);

	CameraZoom *zoom = m_camera->m_zoom;
	float distance = 0.1f;
	if (zoom->Unk0C())
	{
		distance = direction.Length();
		if (distance == 0.0f)
			distance = 0.1f;
	}
	view->m_fov = zoom->GetFov(distance);
}

// FUNCTION: FLATOUT 0x00487940
// name: inferred - takes the matrix of the position, or looks from the position to the target if it has none
bool CameraTracker1::Update(float time, CameraView *view)
{
	Camera *camera = m_camera;
	if (camera->m_position->HasMatrix())
	{
		CameraPosition *position = camera->m_position;
		Matrix matrix;
		position->GetMatrix(matrix);
		if (position->GetType() == 3)
		{
			if (g_raceScreens->m_player->m_unk374)
			{
				const Matrix &carMatrix = *g_raceScreens->m_carMatrix;
				Vector3 offset;
				position->GetOffset(offset);
				offset.z = -offset.z;
				TransformPoint(*(Vector3 *)matrix.m[3], offset, carMatrix);
				matrix.m[0][0] = Negate(carMatrix.m[0][0]);
				matrix.m[0][1] = Negate(carMatrix.m[0][1]);
				matrix.m[0][2] = Negate(carMatrix.m[0][2]);
				matrix.m[2][0] = Negate(carMatrix.m[2][0]);
				matrix.m[2][1] = Negate(carMatrix.m[2][1]);
				matrix.m[2][2] = Negate(carMatrix.m[2][2]);
			}
			if (matrix.m[1][1] < 0.0f)
				matrix.m[3][1] -= matrix.m[1][1] * 0.3f;
			if (g_raceScreens->m_player->m_unk378)
				g_raceScreens->m_view->ResetMatrices();
		}
		view->m_matrix = matrix;
		view->m_fov = m_camera->m_zoom->GetFov(0.0f);
		return true;
	}
	SetView(camera->m_position->GetPosition(), camera->m_target->GetTarget(), view);
	return true;
}

// FUNCTION: FLATOUT 0x00487b20
// name: inferred - copy constructor, leaves out +0x20
CameraTracker2::CameraTracker2(const CameraTracker2 &tracker) : CameraTracker(tracker)
{
	m_unk8 = tracker.m_unk8;
	m_unk14 = tracker.m_unk14;
	m_data = tracker.m_data;
}

// FUNCTION: FLATOUT 0x00487b80
// name: inferred - follows the target from behind, in front of walls and above the ground, see "TrackerData". The original has inline assembly for the
// product and calls 0x4b3700, which has some too, so this stays OPEN
bool CameraTracker2::Update(float time, CameraView *view)
{
	const Matrix *targetMatrix = g_raceScreens->m_targetMatrix;
	Player *player = g_raceScreens->m_player;
	int isDriver = &player->m_car->m_ragdoll.m_bodies->m_matrix == targetMatrix;
	int isReversed = player->m_unk374;
	float minGround = m_data.m_minGround;
	float clampGround = m_data.m_clampGround;
	float stiffness = m_data.m_stiffness[1];
	Matrix matrix;
	if (isDriver)
	{
		stiffness = 0.6f;
		minGround = 1.7f;
		clampGround = 1.3f;
		Matrix rotation;
		rotation.SetIdentity();
		rotation.m[1][0] = 0.0f;
		rotation.m[1][1] = 0.0f;
		rotation.m[1][2] = -1.0f;
		rotation.m[2][0] = 0.0f;
		rotation.m[2][1] = 1.0f;
		rotation.m[2][2] = 0.0f;
		matrix.SetFullProduct(rotation, *targetMatrix);
	}
	else
	{
		matrix = *targetMatrix;
		if (g_game->m_eventType == EVENTTYPE_STUNT)
		{
			minGround = 1.2f;
			clampGround = 0.9f;
		}
	}

	float x = matrix.m[2][0];
	float z = matrix.m[2][2];
	if (matrix.m[2][2] * matrix.m[2][2] + matrix.m[2][0] * matrix.m[2][0] <= 0.001f)
	{
		if (IsNegative(matrix.m[2][1]))
		{
			x = matrix.m[1][0];
			z = matrix.m[1][2];
		}
		else
		{
			x = -matrix.m[1][0];
			z = -matrix.m[1][2];
		}
	}
	float scale = 1.0f / sqrtf(z * z + x * x);
	x *= scale;
	z *= scale;
	float angle = atan2f(x, z) + PI;
	Vector3 factor;
	factor.x = 1.0f - powf(m_data.m_stiffness[0], time);
	factor.y = 1.0f - powf(stiffness, time);
	factor.z = 1.0f - powf(m_data.m_stiffness[2], time);
	Vector3 turn(-m_unk14.x, angle - m_unk14.y, -m_unk14.z);
	if (fabsf(turn.y) > PI)
	{
		if (turn.y > 0.0f)
			turn.y -= 2.0f * PI;
		else
			turn.y += 2.0f * PI;
	}
	m_unk14 += Vector3(turn.x * factor.x, turn.y * factor.y, turn.z * factor.z);
	if (m_unk14.y > 0.0f)
		m_unk14.y = fmodf(m_unk14.y, 2.0f * PI);
	else
		m_unk14.y = 2.0f * PI - fmodf(m_unk14.y, 2.0f * PI);

	Vector3 buffer;
	Vector3 offset;
	if (isReversed)
		offset = m_camera->m_position->GetOffset(buffer);
	else
	{
		const Vector3 &reversed = m_camera->m_position->GetOffset(buffer);
		offset = Vector3(-reversed.x, -reversed.y, -reversed.z);
		offset.y = -offset.y;
	}
	Vector3 target = m_camera->m_target->GetTarget();
	Matrix rotation;
	rotation.SetRotationY(m_unk14.y);
	Rotate(offset, rotation);

	// the distance grows back slowly after a wall was in the way
	m_unk20 *= 1.02f;
	if (m_unk20 > 1.0f)
		m_unk20 = 1.0f;
	offset *= m_unk20;

	Ray ray;
	Vector3 position(matrix.m[3][0] + offset.x, matrix.m[3][1] + m_unk8.y, matrix.m[3][2] + offset.z);
	Vector3 start = target;
	Vector3 direction;
	direction.x = position.x - target.x;
	direction.y = position.y - target.y;
	direction.z = position.z - target.z;
	ray.m_unk75 = true;
	float length = direction.Length();
	ray.m_length = length;
	Normalize(direction);
	ray.m_unk40 = 1.0f / length;
	RayHit wall;
	if (g_race->m_world.m_track->CastRay(ray, start, direction, &wall, 2, NULL))
	{
		m_unk20 = wall.m_distance * 0.99f;
		position = start + direction * m_unk20;
		offset.x = position.x - matrix.m[3][0];
		offset.y = position.y - matrix.m[3][1];
		offset.z = position.z - matrix.m[3][2];
	}

	position.y = matrix.m[3][1] + offset.y;
	start = Vector3(matrix.m[3][0] + offset.x, matrix.m[3][1] + m_unk8.y, matrix.m[3][2] + offset.z);
	direction = Vector3(0.0f, -1.0f, 0.0f);
	ray.m_length = 15.0f;
	ray.m_unk40 = 1.0f / 15.0f;
	RayHit floor;
	if (g_race->m_world.m_track->CastRay(ray, start, NULL, direction, &floor, 2, NULL))
	{
		float ground = start.y - floor.m_distance;
		float height = position.y - ground;
		float wanted;
		if (height < minGround)
		{
			if (height < clampGround)
				wanted = ground + clampGround - matrix.m[3][1];
			else
			{
				float share = (height - clampGround) / (minGround - clampGround);
				wanted = (ground + clampGround - matrix.m[3][1]) * (1.0f - share) + share * offset.y;
			}
		}
		else
			wanted = offset.y;
		float speed = factor.x;
		float step = (wanted - m_unk8.y) * speed;
		if (step >= 0.0f)
		{
			height = matrix.m[3][1] + m_unk8.y + step - ground;
			if (height < minGround)
			{
				if (height < clampGround)
					speed = 1.0f;
				else
				{
					float share = (height - clampGround) / (minGround - clampGround);
					speed = share * speed + (1.0f - share);
				}
			}
		}
		m_unk8.y += (wanted - m_unk8.y) * speed;
	}
	offset.y = m_unk8.y;
	position.x = matrix.m[3][0] + offset.x;
	position.y = matrix.m[3][1] + offset.y;
	position.z = matrix.m[3][2] + offset.z;
	SetView(position, target, view);
	return true;
}

// FUNCTION: FLATOUT 0x00488340
// name: inferred - puts the camera behind the target
void CameraTracker2::Reset(CameraView *view, const Matrix *carMatrix, const Matrix *targetMatrix)
{
	if (!g_raceScreens || !carMatrix || !targetMatrix)
		return;
	m_unk20 = 1.0f;
	if (!view)
		return;
	Vector3 buffer;
	const Vector3 &offset = m_camera->m_position->GetOffset(buffer);
	m_unk8 = Vector3(-offset.x, -offset.y, -offset.z);
	m_unk8.y = -m_unk8.y;
	m_unk14 = Vector3(0.0f, 0.0f, 0.0f);
	m_unk14.y = atan2f(targetMatrix->m[2][0], targetMatrix->m[2][2]) + PI;
}

// FUNCTION: FLATOUT 0x004883e0
// name: inferred - looks from the car to the driver who flies away or turns around the driver, see Reset. The original has inline assembly for the
// product, so this stays OPEN
bool CameraTracker3::Update(float time, CameraView *view)
{
	m_time += time;
	float elapsed = m_time;
	Player *player = g_raceScreens->m_player;
	for (int i = 0; i < g_race->GetNumLocalPlayers(); i++)
	{
		if (g_race->GetLocalPlayer(i) == player)
			break;
	}
	Matrix carMatrix = player->m_car->m_body.m_matrix;
	Matrix driverMatrix = player->m_car->m_ragdoll.m_bodies->m_matrix;
	float startAngle = 0.0f;
	Vector3 center;
	Vector3 target;
	float x;
	float z;
	if (g_unk6C0024 == 0)
	{
		Vector3 carPosition(carMatrix.m[3]);
		Vector3 driverPosition(driverMatrix.m[3]);
		if (elapsed < 0.7f)
			target = carPosition;
		else
		{
			float share = (elapsed - 0.7f) * (1.0f / 0.3f);
			if (share > 1.0f)
				share = 1.0f;
			float part = cosf(share * HALF_PI - HALF_PI);
			Vector3 way;
			way.SetDifference(driverPosition, carPosition);
			target.SetScaledSum(way, part, carPosition);
		}
		startAngle = m_startAngle;
		if (elapsed > 0.0f)
		{
			float share = elapsed * (1.0f / 0.7f);
			if (share > 1.0f)
				share = 1.0f;
			startAngle += powf(share, 2.0f) * (m_endAngle - m_startAngle);
		}
		if (elapsed < 0.7f)
			center = carPosition;
		else
		{
			float share = (elapsed - 0.7f) * 2.0f;
			if (share > 1.0f)
				share = 1.0f;
			float part = cosf(share * HALF_PI - HALF_PI);
			Vector3 way;
			way.SetDifference(driverPosition, carPosition);
			center.SetScaledSum(way, part, carPosition);
		}
		float differenceX = driverPosition.x - carPosition.x;
		float differenceZ = driverPosition.z - carPosition.z;
		if (differenceZ * differenceZ + differenceX * differenceX > 1.0f)
		{
			x = differenceX;
			z = differenceZ;
		}
		else
		{
			x = carMatrix.m[2][0];
			z = carMatrix.m[2][2];
			if (carMatrix.m[2][2] * carMatrix.m[2][2] + carMatrix.m[2][0] * carMatrix.m[2][0] <= 0.001f)
			{
				if (IsNegative(carMatrix.m[2][1]))
				{
					x = carMatrix.m[1][0];
					z = carMatrix.m[1][2];
				}
				else
				{
					x = -carMatrix.m[1][0];
					z = -carMatrix.m[1][2];
				}
			}
		}
	}
	else
	{
		Matrix rotation;
		rotation.SetIdentity();
		rotation.m[1][0] = 0.0f;
		rotation.m[1][1] = 0.0f;
		rotation.m[1][2] = -1.0f;
		rotation.m[2][0] = 0.0f;
		rotation.m[2][1] = 1.0f;
		rotation.m[2][2] = 0.0f;
		driverMatrix.SetFullProduct(rotation, *g_raceScreens->m_targetMatrix);
		center = Vector3(driverMatrix.m[3]);
		target = m_camera->m_target->GetTarget();
		x = driverMatrix.m[2][0];
		z = driverMatrix.m[2][2];
		if (driverMatrix.m[2][2] * driverMatrix.m[2][2] + driverMatrix.m[2][0] * driverMatrix.m[2][0] <= 0.001f)
		{
			if (IsNegative(driverMatrix.m[2][1]))
			{
				x = driverMatrix.m[1][0];
				z = driverMatrix.m[1][2];
			}
			else
			{
				x = -driverMatrix.m[1][0];
				z = -driverMatrix.m[1][2];
			}
		}
	}

	float scale = 1.0f / sqrtf(z * z + x * x);
	x *= scale;
	z *= scale;
	float angle = atan2f(x, z) + PI;
	Vector3 factor;
	factor.x = 1.0f - powf(m_unk34.x, time);
	factor.y = 1.0f - powf(m_unk34.y, time);
	factor.z = 1.0f - powf(m_unk34.z, time);
	Vector3 turn(-m_unk14.x, angle - m_unk14.y, -m_unk14.z);
	if (fabsf(turn.y) > PI)
	{
		if (turn.y > 0.0f)
			turn.y -= 2.0f * PI;
		else
			turn.y += 2.0f * PI;
	}
	m_unk14 += Vector3(turn.x * factor.x, turn.y * factor.y, turn.z * factor.z);
	if (m_unk14.y > 0.0f)
		m_unk14.y = fmodf(m_unk14.y, 2.0f * PI);
	else
		m_unk14.y = 2.0f * PI - fmodf(m_unk14.y, 2.0f * PI);

	Vector3 buffer;
	Vector3 offset = m_camera->m_position->GetOffset(buffer);
	offset.x = -offset.x;
	offset.z = -offset.z;
	Matrix rotation;
	rotation.SetRotationY(startAngle + m_unk14.y);
	Rotate(offset, rotation);

	Vector3 position = center + offset;
	float ground;
	if (FindGround(position, &ground))
	{
		float height = position.y - ground;
		float wanted;
		if (height < m_unk28)
		{
			if (height < m_unk2C)
				wanted = ground + m_unk2C - center.y;
			else
			{
				float share = (height - m_unk2C) / (m_unk28 - m_unk2C);
				wanted = (ground + m_unk2C - center.y) * (1.0f - share) + share * offset.y;
			}
		}
		else
			wanted = offset.y;
		float speed = factor.x;
		float step = (wanted - m_unk8.y) * speed;
		if (step > 0.0f)
		{
			height = step + m_unk8.y + center.y - ground;
			if (height < m_unk28)
			{
				if (height < m_unk2C)
					speed = 1.0f;
				else
				{
					float share = (height - m_unk2C) / (m_unk28 - m_unk2C);
					speed = share * speed + (1.0f - share);
				}
			}
		}
		m_unk8.y += (wanted - m_unk8.y) * speed;
	}
	offset.y = m_unk8.y;
	position = center + offset;
	SetView(position, target, view);
	return true;
}

// FUNCTION: FLATOUT 0x00488c60
// name: inferred - chooses the way around the driver
void CameraTracker3::Reset(CameraView *view, const Matrix *carMatrix, const Matrix *targetMatrix)
{
	if (!g_raceScreens)
		return;
	g_unk6C0024 ^= 1;
	if ((GetRandom() & 15) >= 8)
	{
		m_startAngle = (GetRandomFloat() * 0.5f + 0.5f) * HALF_PI + PI;
		m_endAngle = 2.0f * PI;
	}
	else
	{
		m_startAngle = PI - (GetRandomFloat() * 0.5f + 0.5f) * HALF_PI;
		m_endAngle = 0.0f;
	}
	m_unk14.x = 0.0f;
	m_unk14.y = 0.0f;
	m_unk14.z = 0.0f;
	if (view)
	{
		Player *player = g_raceScreens->m_player;
		for (int i = 0; i < g_race->GetNumLocalPlayers(); i++)
		{
			if (g_race->GetLocalPlayer(i) == player)
				break;
		}
		Matrix matrix = player->m_car->m_body.m_matrix;
		Vector3 buffer;
		const Vector3 &offset = m_camera->m_position->GetOffset(buffer);
		m_unk8 = Vector3(-offset.x, -offset.y, -offset.z);
		m_unk8.y = -m_unk8.y;
		m_unk14 = Vector3(0.0f, 0.0f, 0.0f);
		m_unk14.y = atan2f(matrix.m[2][0], matrix.m[2][2]) + PI;
	}
	m_time = 0.0f;
	m_unk34.x = 0.2f;
	if (g_unk6C0024 == 1)
		m_unk34.y = 0.6f;
	else
		m_unk34.y = 0.1f;
	m_unk34.z = 0.1f;
	m_unk30 = 0;
	m_unk28 = 1.7f;
	m_unk2C = 1.4f;
}

// FUNCTION: FLATOUT 0x00487890
// name: inferred - height of the track under a point, false if there is none. 0x4883e0 keeps the camera above it
bool CameraTracker3::FindGround(const Vector3 &position, float *height)
{
	Ray ray;
	RayHit hit;
	Vector3 start = position;
	start.y += 12.5f;
	Vector3 direction(0.0f, -1.0f, 0.0f);
	ray.m_length = 25.0f;
	ray.m_unk40 = 1.0f / 25.0f;
	ray.m_unk75 = true;
	if (g_race->m_world.m_track->CastRay(ray, start, 0, direction, &hit, 2, NULL))
	{
		*height = start.y - hit.m_distance;
		return true;
	}
	return false;
}

// FUNCTION: FLATOUT 0x004f2f70
// name: inferred - constructor
CameraView::CameraView()
{
	m_unk4 = 3;
	m_nearClipping = 1.0f;
	m_farClipping = 1000.0f;
	m_fov = HALF_PI;
	m_unk11C = 1.0f;
	m_velocity.Clear();
	ResetMatrices();
}

// FUNCTION: FLATOUT 0x004f3030
// name: inferred - forgets the old matrices
void CameraView::ResetMatrices()
{
	Matrix matrix;
	matrix.SetInverse(m_matrix);
	for (int i = 0; i < 8; i++)
		m_viewMatrices[i] = matrix;
}

// FUNCTION: FLATOUT 0x004f30e0
// name: inferred - keeps the old matrices and makes the new one
void CameraView::UpdateMatrices()
{
	for (int i = 7; i > 0; i--)
		m_viewMatrices[i] = m_viewMatrices[i - 1];
	m_viewMatrices[0].SetInverse(m_matrix);
}
