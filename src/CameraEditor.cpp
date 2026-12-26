// Changes the parts of a camera, used while the camera scripts are read.
// File name: inferred (functions 0x484d60..0x4866b0 are the virtual functions of the vtable 0x662d28).
#include "Camera.h"
#include "VectorTools.h"

// FUNCTION: FLATOUT 0x00484d60
// name: inferred - only stores the matrices
void CameraEditor::SetMatrices(const Matrix *carMatrix, const Matrix *targetMatrix)
{
	m_carMatrix = carMatrix;
	m_targetMatrix = targetMatrix;
}

// FUNCTION: FLATOUT 0x00484d80
// name: inferred - the camera that is being changed
Camera *CameraEditor::GetCamera()
{
	return m_camera;
}

// FUNCTION: FLATOUT 0x00484d90
// name: inferred - the camera has no target afterwards
void CameraEditor::RemoveTarget()
{
	m_camera->SetTarget(NULL);
}

// FUNCTION: FLATOUT 0x00484dd0
// name: inferred - the camera has no zoom afterwards
void CameraEditor::RemoveZoom()
{
	m_camera->SetZoom(NULL);
}

// FUNCTION: FLATOUT 0x00484e10
// name: inferred - takes over what is not a type
void CameraEditor::SetProperties(const CameraProperties &properties)
{
	Camera *camera = m_camera;
	camera->m_nearClipping = properties.m_nearClipping;
	camera->m_farClipping = properties.m_farClipping;
	camera->m_minDisplayTime = properties.m_minDisplayTime;
	camera->m_maxDisplayTime = properties.m_maxDisplayTime;
}

// FUNCTION: FLATOUT 0x00484e40
// name: inferred - see "AnimationType", which 0x489c20 reads
void CameraEditor::SetAnimationType(int numFrames, int type)
{
	m_camera->m_enabled = false;
	Camera *camera = m_camera;
	CameraAnimation *animation = camera->m_animation;
	if (!animation || animation->GetType() != type)
	{
		CameraAnimation *newAnimation;
		switch (type)
		{
		case 1:
			newAnimation = new CameraAnimation1;
			break;
		case 2:
			newAnimation = new CameraAnimation2;
			break;
		case 3:
			newAnimation = new CameraAnimation3;
			break;
		default:
			newAnimation = NULL;
			break;
		}
		camera->SetAnimation(newAnimation);
	}
	camera->m_animation->SetNumFrames(numFrames);
}

// FUNCTION: FLATOUT 0x00484f70
// name: inferred - see "PositionType", which 0x489c20 reads
void CameraEditor::SetPositionType(int numFrames, int type)
{
	m_camera->m_enabled = false;
	Camera *camera = m_camera;
	CameraPosition *position = camera->m_position;
	if (!position || position->GetType() != type)
	{
		switch (type)
		{
		case 1:
			position = new CameraPosition1;
			break;
		case 2:
			position = new CameraPosition2;
			break;
		case 4:
			position = new CameraPosition4;
			break;
		case 3:
			position = new CameraPosition3;
			break;
		default:
			position = NULL;
			break;
		}
		camera->SetPosition(position);
	}
	camera->m_position->SetNumFrames(numFrames);
}

// FUNCTION: FLATOUT 0x00485050
// name: inferred - see "TargetType", which 0x489c20 reads
void CameraEditor::SetTargetType(int numFrames, int type)
{
	m_camera->m_enabled = false;
	Camera *camera = m_camera;
	CameraTarget *&target = camera->m_target;
	if (!target || target->GetType() != type)
	{
		CameraTarget *newTarget;
		switch (type)
		{
		case 1:
			newTarget = new CameraTarget1;
			break;
		case 2:
			newTarget = new CameraTarget2;
			break;
		default:
			newTarget = NULL;
			break;
		}
		camera->SetTarget(newTarget);
	}
	target->SetNumFrames(numFrames);
}

// FUNCTION: FLATOUT 0x00485130
// name: inferred - see "ZoomType", which 0x489c20 reads
void CameraEditor::SetZoomType(int numFrames, int type)
{
	m_camera->m_enabled = false;
	Camera *camera = m_camera;
	CameraZoom *&zoom = camera->m_zoom;
	if (!zoom || zoom->GetType() != type)
	{
		CameraZoom *newZoom;
		switch (type)
		{
		case 1:
			newZoom = new CameraZoom1;
			break;
		case 2:
			newZoom = new CameraZoom2;
			break;
		default:
			newZoom = NULL;
			break;
		}
		camera->SetZoom(newZoom);
	}
	zoom->SetNumFrames(numFrames);
}

// FUNCTION: FLATOUT 0x00485210
// name: inferred - 0x485390 calls it when the camera is complete
void CameraEditor::Enable()
{
	m_camera->m_enabled = true;
}

// FUNCTION: FLATOUT 0x00485220
// name: inferred - see "TrackerType", which 0x489c20 reads
void CameraEditor::SetTrackerType(int type)
{
	Camera *camera = m_camera;
	CameraTracker *tracker = camera->m_tracker;
	if (!tracker || tracker->GetType() != type)
	{
		switch (type)
		{
		case 1:
			tracker = new CameraTracker1(camera);
			break;
		case 2:
			tracker = new CameraTracker2(camera);
			break;
		default:
			tracker = NULL;
			break;
		}
		camera->SetTracker(tracker);
	}
}

// FUNCTION: FLATOUT 0x004852f0
// name: inferred - position of the car at which the frame is reached
void CameraEditor::SetAnimationFrame2(int index, const AnimationFrame2 &frame)
{
	GetAnimation2()->SetFrame(index, frame);
}

// FUNCTION: FLATOUT 0x00485350
// name: inferred - time of the frame
void CameraEditor::SetAnimationFrame3(int index, const AnimationFrame3 &frame)
{
	GetAnimation3()->SetFrame(index, frame);
}

// FUNCTION: FLATOUT 0x00485390
// name: inferred - a position of another type gets the frame through a temporary camera
void CameraEditor::SetPositionFrame1(int index, const PositionFrame1 &frame)
{
	Camera *camera = m_camera;
	CameraPosition *position = camera->m_position;
	if (position && position->GetType() == 1)
	{
		CameraPosition1 *position1 = (CameraPosition1 *)position;
		position1->m_spline.SetPoint(index, frame.GetPosition());
		position1->m_spline.UpdateLengths(500);
		return;
	}
	Camera *converter = new Camera;
	m_camera = converter;
	SetPositionType(index + 1, 1);
	SetPositionFrame1(index, frame);
	Enable();
	switch (camera->m_position->GetType())
	{
	case 2:
		{
			PositionFrame2 converted;
			GetPositionFrame2(index, converted);
			m_camera = camera;
			SetPositionFrame2(index, converted);
		}
		break;
	case 3:
		{
			PositionFrame3 converted;
			GetPositionFrame3(index, converted);
			m_camera = camera;
			SetPositionFrame3(index, converted);
		}
		break;
	case 4:
		{
			PositionFrame4 converted;
			GetPositionFrame4(index, converted);
			m_camera = camera;
			SetPositionFrame4(index, converted);
		}
		break;
	}
	delete converter;
}

// FUNCTION: FLATOUT 0x004854f0
// name: inferred - a position of another type gets the frame through a temporary camera
void CameraEditor::SetPositionFrame2(int index, const PositionFrame2 &frame)
{
	Camera *camera = m_camera;
	CameraPosition *position = camera->m_position;
	if (position && position->GetType() == 2)
	{
		((CameraPosition2 *)position)->SetFrame(index, frame);
		return;
	}
	Camera *converter = new Camera;
	m_camera = converter;
	SetPositionType(index + 1, 2);
	SetPositionFrame2(index, frame);
	Enable();
	switch (camera->m_position->GetType())
	{
	case 1:
		{
			PositionFrame1 converted;
			GetPositionFrame1(index, converted);
			m_camera = camera;
			SetPositionFrame1(index, converted);
		}
		break;
	case 3:
		{
			PositionFrame3 converted;
			GetPositionFrame3(index, converted);
			m_camera = camera;
			SetPositionFrame3(index, converted);
		}
		break;
	case 4:
		{
			PositionFrame4 converted;
			GetPositionFrame4(index, converted);
			m_camera = camera;
			SetPositionFrame4(index, converted);
		}
		break;
	}
	delete converter;
}

// FUNCTION: FLATOUT 0x00485630
// name: inferred - a position of another type gets the frame through a temporary camera
void CameraEditor::SetPositionFrame4(int index, const PositionFrame4 &frame)
{
	Camera *camera = m_camera;
	CameraPosition *position = camera->m_position;
	if (position && position->GetType() == 4)
	{
		((CameraPosition4 *)position)->SetFrame(index, frame);
		return;
	}
	Camera *converter = new Camera;
	m_camera = converter;
	SetPositionType(index + 1, 4);
	SetPositionFrame4(index, frame);
	Enable();
	switch (camera->m_position->GetType())
	{
	case 1:
		{
			PositionFrame1 converted;
			GetPositionFrame1(index, converted);
			m_camera = camera;
			SetPositionFrame1(index, converted);
		}
		break;
	case 2:
		{
			PositionFrame2 converted;
			GetPositionFrame2(index, converted);
			m_camera = camera;
			SetPositionFrame2(index, converted);
		}
		break;
	case 3:
		{
			PositionFrame3 converted;
			GetPositionFrame3(index, converted);
			m_camera = camera;
			SetPositionFrame3(index, converted);
		}
		break;
	}
	delete converter;
}

// FUNCTION: FLATOUT 0x00485770
// name: inferred - a position of another type gets the frame through a temporary camera
void CameraEditor::SetPositionFrame3(int index, const PositionFrame3 &frame)
{
	Camera *camera = m_camera;
	CameraPosition *position = camera->m_position;
	if (position && position->GetType() == 3)
	{
		((CameraPosition3 *)position)->SetFrame(index, frame);
		return;
	}
	Camera *converter = new Camera;
	m_camera = converter;
	SetPositionType(index + 1, 3);
	SetPositionFrame3(index, frame);
	Enable();
	switch (camera->m_position->GetType())
	{
	case 1:
		{
			PositionFrame1 converted;
			GetPositionFrame1(index, converted);
			m_camera = camera;
			SetPositionFrame1(index, converted);
		}
		break;
	case 2:
		{
			PositionFrame2 converted;
			GetPositionFrame2(index, converted);
			m_camera = camera;
			SetPositionFrame2(index, converted);
		}
		break;
	case 4:
		{
			PositionFrame4 converted;
			GetPositionFrame4(index, converted);
			m_camera = camera;
			SetPositionFrame4(index, converted);
		}
		break;
	}
	delete converter;
}

// FUNCTION: FLATOUT 0x004858b0
// name: inferred - stores the frame
void CameraEditor::SetTargetFrame1(int index, const TargetFrame1 &frame)
{
	(*GetTarget1()->m_frames)[index] = frame;
}

// FUNCTION: FLATOUT 0x004858f0
// name: inferred - stores the frame
void CameraEditor::SetTargetFrame2(int index, const TargetFrame2 &frame)
{
	(*GetTarget2()->m_frames)[index] = frame;
}

// FUNCTION: FLATOUT 0x00485930
// name: inferred - stores the frame
void CameraEditor::SetZoomFrame1(int index, const ZoomFrame1 &frame)
{
	GetZoom1()->SetFrame(index, frame);
}

// FUNCTION: FLATOUT 0x00485960
// name: inferred - stores the frame
void CameraEditor::SetZoomFrame2(int index, const ZoomFrame2 &frame)
{
	GetZoom2()->SetFrame(index, frame);
}

// FUNCTION: FLATOUT 0x004859a0
// name: inferred - see "TrackerData", which 0x48a7e0 reads
void CameraEditor::SetTrackerData(const CameraTrackerData &data)
{
	GetTracker2()->GetData() = data;
}

// FUNCTION: FLATOUT 0x004859e0
// name: inferred - number of positions
unsigned int CameraEditor::GetNumFrames()
{
	Camera *camera = m_camera;
	if (camera->m_position)
		return camera->m_position->GetNumFrames();
	return 0;
}

// FUNCTION: FLATOUT 0x00485a00
// name: inferred - -1 for the type of a missing part
void CameraEditor::GetProperties(CameraProperties &properties)
{
	Camera *camera = m_camera;
	CameraAnimation *animation = camera->m_animation;
	properties.m_animationType = -1;
	properties.m_positionType = -1;
	properties.m_targetType = -1;
	properties.m_zoomType = -1;
	properties.m_trackerType = -1;
	if (animation)
		properties.m_animationType = animation->GetType();
	CameraPosition *position = camera->m_position;
	if (position)
		properties.m_positionType = position->GetType();
	CameraTarget *target = camera->m_target;
	if (target)
		properties.m_targetType = target->GetType();
	CameraZoom *zoom = camera->m_zoom;
	if (zoom)
		properties.m_zoomType = zoom->GetType();
	if (animation)
		properties.m_animationType = animation->GetType();
	CameraTracker *tracker = camera->m_tracker;
	if (tracker)
		properties.m_trackerType = tracker->GetType();
	properties.m_nearClipping = camera->m_nearClipping;
	properties.m_farClipping = camera->m_farClipping;
	properties.m_maxDisplayTime = m_camera->m_maxDisplayTime;
	properties.m_minDisplayTime = m_camera->m_minDisplayTime;
}

// FUNCTION: FLATOUT 0x00485aa0
// name: inferred - position of the camera at the frame, whatever its type
void CameraEditor::GetPositionFrame1(int index, PositionFrame1 &frame)
{
	CameraPosition *position = m_camera->m_position;
	if (position)
	{
		position->m_frame = index;
		position->m_fraction = 0.0f;
		frame = PositionFrame1(position->GetPosition());
	}
	else
	{
		frame.m_position[0] = 0.0f;
		frame.m_position[1] = 0.0f;
	}
}

// FUNCTION: FLATOUT 0x00485b10
// name: inferred - place of the camera at the frame, seen from the car. The original has inline assembly for the product, so this stays OPEN
void CameraEditor::GetPositionFrame2(int index, PositionFrame2 &frame)
{
	CameraPosition *position = m_camera->m_position;
	if (position)
	{
		position->m_frame = index;
		position->m_fraction = 0.0f;
		Vector3 offset = position->GetPosition();
		Matrix matrix = *m_carMatrix;
		matrix.Invert();
		TransformPoint(offset, offset, matrix);
		frame = PositionFrame2(offset);
	}
	else
	{
		frame.m_offset[0] = 0.0f;
		frame.m_offset[1] = 0.0f;
	}
}

// FUNCTION: FLATOUT 0x00485c40
// name: inferred - offset of the camera at the frame, whatever its type
void CameraEditor::GetPositionFrame4(int index, PositionFrame4 &frame)
{
	CameraPosition *position = m_camera->m_position;
	if (position)
	{
		position->m_frame = index;
		position->m_fraction = 0.0f;
		Vector3 offset;
		position->GetOffset(offset);
		frame = PositionFrame4(offset);
	}
	else
	{
		frame.m_offset[0] = 0.0f;
		frame.m_offset[1] = 0.0f;
	}
}

// FUNCTION: FLATOUT 0x00485cb0
// name: inferred - place of the target at the frame. Without a target it is 10 units in front of a camera with a matrix. The original has inline assembly
// for the product, so this stays OPEN
void CameraEditor::GetTargetFrame1(int index, TargetFrame1 &frame)
{
	Camera *camera = m_camera;
	CameraTarget *target = camera->m_target;
	if (target)
	{
		target->m_frame = index;
		target->m_fraction = 0.0f;
		frame = TargetFrame1(target->GetTarget());
	}
	else if (camera->m_position->HasMatrix())
	{
		Matrix matrix;
		camera->m_position->GetMatrix(matrix);
		Vector3 place(0.0f, 0.0f, 10.0f);
		TransformPoint(place, place, matrix);
		frame = TargetFrame1(place);
	}
	else
	{
		frame.m_position[0] = 0.0f;
		frame.m_position[1] = 0.0f;
	}
}

// FUNCTION: FLATOUT 0x00485e10
// name: inferred - the same, seen from the matrix that the target moves with. The original has inline assembly for the products, so this stays OPEN
void CameraEditor::GetTargetFrame2(int index, TargetFrame2 &frame)
{
	Camera *camera = m_camera;
	CameraTarget *target = camera->m_target;
	if (target)
	{
		target->m_frame = index;
		target->m_fraction = 0.0f;
		Vector3 place = target->GetTarget();
		Matrix inverse = *m_targetMatrix;
		inverse.Invert();
		TransformPoint(place, place, inverse);
		frame = TargetFrame2(place);
	}
	else if (camera->m_position->HasMatrix())
	{
		Matrix matrix;
		camera->m_position->GetMatrix(matrix);
		Vector3 place(0.0f, 0.0f, 10.0f);
		TransformPoint(place, place, matrix);
		Matrix inverse = *m_targetMatrix;
		inverse.Invert();
		TransformPoint(place, place, inverse);
		frame = TargetFrame2(place);
	}
	else
	{
		frame.m_offset[0] = 0.0f;
		frame.m_offset[1] = 0.0f;
	}
}

// FUNCTION: FLATOUT 0x004860b0
// name: inferred - both types of zoom have the field of view
void CameraEditor::GetZoomFrame1(int index, ZoomFrame1 &frame)
{
	CameraZoom *zoom = m_camera->m_zoom;
	if (zoom && zoom->GetType() == 2)
		frame.m_fov = (*((CameraZoom2 *)zoom)->m_frames)[index].m_fov;
	zoom = m_camera->m_zoom;
	if (zoom && zoom->GetType() == 1)
		frame = (*((CameraZoom1 *)zoom)->m_frames)[index];
}

// FUNCTION: FLATOUT 0x00486100
// name: inferred - a zoom without "VirtualDistance" counts as 10
void CameraEditor::GetZoomFrame2(int index, ZoomFrame2 &frame)
{
	CameraZoom *zoom = m_camera->m_zoom;
	if (zoom && zoom->GetType() == 2)
	{
		const ZoomFrame2 &source = (*((CameraZoom2 *)zoom)->m_frames)[index];
		frame.m_fov = source.m_fov;
		frame.m_virtualDistance = source.m_virtualDistance;
	}
	zoom = m_camera->m_zoom;
	if (zoom && zoom->GetType() == 1)
	{
		frame.m_fov = (*((CameraZoom1 *)zoom)->m_frames)[index].m_fov;
		frame.m_virtualDistance = 10.0f;
	}
}

// FUNCTION: FLATOUT 0x00486160
// name: inferred - one second if the animation has no times
void CameraEditor::GetAnimationFrame3(int index, AnimationFrame3 &frame)
{
	CameraAnimation3 *animation = GetAnimation3();
	if (animation)
		frame = (*animation->m_frames)[index];
	else
		frame.m_time = 1.0f;
}

// FUNCTION: FLATOUT 0x004861a0
// name: inferred - position of the target if the animation has no positions
void CameraEditor::GetAnimationFrame2(int index, AnimationFrame2 &frame)
{
	CameraAnimation2 *animation = GetAnimation2();
	if (animation)
		frame = animation->GetFrame(index);
	else if (m_targetMatrix)
	{
		frame.m_carPosition[0] = m_targetMatrix->m[3][0];
		frame.m_carPosition[1] = m_targetMatrix->m[3][1];
		frame.m_carPosition[2] = m_targetMatrix->m[3][2];
	}
	else
	{
		frame.m_carPosition[0] = 0.0f;
		frame.m_carPosition[1] = 0.0f;
		frame.m_carPosition[2] = 0.0f;
	}
}

// FUNCTION: FLATOUT 0x00486250
// name: inferred - default values if the tracker has no data
void CameraEditor::GetTrackerData(CameraTrackerData &data)
{
	CameraTracker2 *tracker = GetTracker2();
	if (tracker)
		data = tracker->GetData();
	else
	{
		data.m_stiffness[0] = 0.25f;
		data.m_stiffness[1] = 0.25f;
		data.m_stiffness[2] = 0.0f;
		data.m_minGround = 1.0f;
		data.m_clampGround = 0.3f;
	}
}

// FUNCTION: FLATOUT 0x004862c0
// name: inferred - replaces the position by one of another type that has the same frames
void CameraEditor::ConvertPosition(int type)
{
	int numFrames = GetNumFrames();
	CameraPosition *position;
	switch (type)
	{
	case 1:
		{
			CameraPosition1 *position1 = new CameraPosition1;
			position = position1;
			position1->SetNumFrames(numFrames);
			for (int i = 0; i < numFrames; i++)
			{
				PositionFrame1 frame;
				GetPositionFrame1(i, frame);
				position1->SetFrame(i, frame);
			}
			break;
		}
	case 2:
		{
			CameraPosition2 *position2 = new CameraPosition2;
			position = position2;
			position2->SetNumFrames(numFrames);
			for (int i = 0; i < numFrames; i++)
			{
				PositionFrame2 frame;
				GetPositionFrame2(i, frame);
				position2->SetFrame(i, frame);
			}
			break;
		}
	case 3:
		{
			CameraPosition3 *position3 = new CameraPosition3;
			position = position3;
			position3->SetNumFrames(numFrames);
			for (int i = 0; i < numFrames; i++)
			{
				PositionFrame3 frame;
				GetPositionFrame3(i, frame);
				position3->SetFrame(i, frame);
			}
			break;
		}
	case 4:
		{
			CameraPosition4 *position4 = new CameraPosition4;
			position = position4;
			position4->SetNumFrames(numFrames);
			for (int i = 0; i < numFrames; i++)
			{
				PositionFrame4 frame;
				GetPositionFrame4(i, frame);
				position4->SetFrame(i, frame);
			}
			break;
		}
	}
	m_camera->SetPosition(position);
}

// FUNCTION: FLATOUT 0x00486520
// name: inferred - replaces the target by one of another type that has the same frames
void CameraEditor::ConvertTarget(int type)
{
	int numFrames = GetNumFrames();
	CameraTarget *target;
	switch (type)
	{
	case 2:
		{
			CameraTarget2 *target2 = new CameraTarget2;
			target = target2;
			target2->SetNumFrames(numFrames);
			for (int i = 0; i < numFrames; i++)
			{
				TargetFrame2 frame;
				GetTargetFrame2(i, frame);
				target2->SetFrame(i, frame);
			}
			break;
		}
	case 1:
		{
			CameraTarget1 *target1 = new CameraTarget1;
			target = target1;
			target1->SetNumFrames(numFrames);
			for (int i = 0; i < numFrames; i++)
			{
				TargetFrame1 frame;
				GetTargetFrame1(i, frame);
				target1->SetFrame(i, frame);
			}
			break;
		}
	}
	m_camera->SetTarget(target);
}

// FUNCTION: FLATOUT 0x004866b0
// name: inferred - replaces the zoom by one of another type that has the same frames
void CameraEditor::ConvertZoom(int type)
{
	int numFrames = GetNumFrames();
	CameraZoom *zoom;
	switch (type)
	{
	case 2:
		{
			CameraZoom2 *zoom2 = new CameraZoom2;
			zoom = zoom2;
			zoom2->SetNumFrames(numFrames);
			for (int i = 0; i < numFrames; i++)
			{
				ZoomFrame2 frame;
				GetZoomFrame2(i, frame);
				zoom2->SetFrame(i, frame);
			}
			break;
		}
	case 1:
		{
			CameraZoom1 *zoom1 = new CameraZoom1;
			zoom = zoom1;
			zoom1->SetNumFrames(numFrames);
			for (int i = 0; i < numFrames; i++)
			{
				ZoomFrame1 frame;
				GetZoomFrame1(i, frame);
				zoom1->SetFrame(i, frame);
			}
			break;
		}
	}
	m_camera->SetZoom(zoom);
}
