// The cameras of a race: frames, trackers and the editor that reads and writes the camera scripts.
// File name: string - "Camera" 0x65f38c and "Cameras" 0x663170 are the names of the script tables (0x489ad0, 0x489560).
#ifndef CAMERA_H
#define CAMERA_H

#include <math.h>
#include "Array.h"
#include "DynamicObject.h"
#include "File.h"
#include "GameString.h"
#include "LuaTable.h"
#include "Memory.h"
#include "Spline.h"
#include "VectorMath.h"
#include "ViewVolume.h"

class Camera;

extern Heap g_cameraHeap;	// 0x00694cc0
extern int g_unk6C0024;				// 0x006c0024, 0 and 1 in turn, one of the two ways to look at the driver
extern unsigned int g_cameraMemory;	// 0x006c0020

// INSTANCE: FLATOUT 0x00484680 ??_ECameraTarget1@@WBA@AEPAXI@Z
// INSTANCE: FLATOUT 0x00484690 ??_ECameraZoom2@@WBA@AEPAXI@Z
// INSTANCE: FLATOUT 0x004846a0 ??_ECameraZoom1@@WBA@AEPAXI@Z
// INSTANCE: FLATOUT 0x004846b0 ??_ECameraPosition2@@WBA@AEPAXI@Z
// INSTANCE: FLATOUT 0x004846c0 ??_ECameraPosition@@WBA@AEPAXI@Z
// INSTANCE: FLATOUT 0x004846d0 ??_ECameraPosition1@@WBA@AEPAXI@Z
// INSTANCE: FLATOUT 0x004846e0 ??_ECameraPosition4@@WBA@AEPAXI@Z
// INSTANCE: FLATOUT 0x004846f0 ??_ECameraPosition3@@WBA@AEPAXI@Z
// INSTANCE: FLATOUT 0x00484700 ??_ECameraTarget2@@WBA@AEPAXI@Z
// INSTANCE: FLATOUT 0x00484710 ??_ECameraTarget@@WBA@AEPAXI@Z
// INSTANCE: FLATOUT 0x00484720 ??_ECameraZoom@@WBA@AEPAXI@Z
// name: inferred - base of the camera classes that live in g_cameraHeap, 47f340 and others put its vtable back last
// VTABLE: FLATOUT 0x00662988
// INSTANCE: FLATOUT 0x0047ee10 ??_GCameraObject@@UAEPAXI@Z
class CameraObject
{
public:
	virtual ~CameraObject() {}

	// INSTANCE: FLATOUT 0x004875a0 ??2CameraObject@@SAPAXI@Z
	static void *operator new(size_t size)
	{
		g_cameraMemory += size;
		return g_cameraHeap.Alloc(size);
	}
	static void operator delete(void *memory, size_t size)
	{
		if (memory != NULL)
		{
			g_cameraMemory -= size;
			g_cameraHeap.Free(memory, size);
		}
	}
};

// name: inferred - array of frames that copies of a camera share, with a reference count of its own (0x47f860, 0x484ad0)
// INSTANCE: FLATOUT 0x00662a74 ??_7?$SharedArray@UAnimationFrame2@@@@6B@
// INSTANCE: FLATOUT 0x00662990 ??_7?$SharedArray@UAnimationFrame3@@@@6B@
// INSTANCE: FLATOUT 0x00662a68 ??_7?$SharedArray@UPositionFrame2@@@@6B@
// INSTANCE: FLATOUT 0x00662b7c ??_7?$SharedArray@UPositionFrame3@@@@6B@
// INSTANCE: FLATOUT 0x006629a0 ??_7?$SharedArray@UPositionFrame4@@@@6B@
// INSTANCE: FLATOUT 0x00662af4 ??_7?$SharedArray@UTargetFrame1@@@@6B@
// INSTANCE: FLATOUT 0x00662998 ??_7?$SharedArray@UTargetFrame2@@@@6B@
// INSTANCE: FLATOUT 0x00662a70 ??_7?$SharedArray@UZoomFrame1@@@@6B@
// INSTANCE: FLATOUT 0x00662aac ??_7?$SharedArray@UZoomFrame2@@@@6B@
// INSTANCE: FLATOUT 0x00482ca0 ??_G?$SharedArray@UAnimationFrame2@@@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x00482c40 ??_G?$SharedArray@UAnimationFrame3@@@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x00482d00 ??_G?$SharedArray@UPositionFrame2@@@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x00482d60 ??_G?$SharedArray@UPositionFrame3@@@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x00482dc0 ??_G?$SharedArray@UPositionFrame4@@@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x00482e20 ??_G?$SharedArray@UTargetFrame1@@@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x00482e80 ??_G?$SharedArray@UTargetFrame2@@@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x00482ee0 ??_G?$SharedArray@UZoomFrame1@@@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x00482f40 ??_G?$SharedArray@UZoomFrame2@@@@UAEPAXI@Z
template <class T> class SharedArray
{
public:
	SharedArray()
	{
		m_count = new int;
		*m_count = 1;
		m_array = new Array<T>;
	}
	SharedArray(const SharedArray &array)
	{
		m_count = array.m_count;
		(*m_count)++;
		m_array = array.m_array;
	}
	virtual ~SharedArray()
	{
		if (--*m_count == 0)
		{
			delete m_count;
			m_count = NULL;
			delete m_array;
			m_array = NULL;
		}
	}
	Array<T> *operator->() const { return m_array; }
	Array<T> &operator*() const { return *m_array; }

	int *m_count;		// +0x04
	Array<T> *m_array;	// +0x08
};

// The types of frames hold plain floats: 0x4858b0, 0x4862c0 and 0x486520 copy a frame as a block, not coordinate by coordinate like a Vector3. The names follow the keys of the scripts ("AnimationFrames", "PositionFrames", "TargetFrames", "ZoomFrames") and the value of the
// matching type ("AnimationType", ...) for which 0x48a600, 0x489f50, 0x48a2b0 and 0x48a490 read them.

// name: string - "AnimationFrames" 0x6630a4 with "CarPosition" 0x66304c
struct AnimationFrame2
{
	AnimationFrame2() {}
	AnimationFrame2(const Vector3 &carPosition)
	{
		m_carPosition[0] = carPosition.x;
		m_carPosition[1] = carPosition.y;
		m_carPosition[2] = carPosition.z;
	}

	Vector3 GetCarPosition() const { return Vector3(m_carPosition[0], m_carPosition[1], m_carPosition[2]); }

	float m_carPosition[3];	// +0x00
};

// name: string - "AnimationFrames" 0x6630a4 with "Time" 0x663044
struct AnimationFrame3
{
	AnimationFrame3() {}
	AnimationFrame3(float time) : m_time(time) {}

	float m_time;	// +0x00
};

// name: string - "PositionFrames" 0x6630b4 with "Position" 0x65e16c
struct PositionFrame1
{
	PositionFrame1() {}
	PositionFrame1(const Vector3 &position)
	{
		m_position[0] = position.x;
		m_position[1] = position.y;
		m_position[2] = position.z;
	}

	Vector3 GetPosition() const { return Vector3(m_position[0], m_position[1], m_position[2]); }

	float m_position[3];	// +0x00
};

// name: string - "PositionFrames" 0x6630b4 with "Offset" 0x66306c
struct PositionFrame2
{
	PositionFrame2() {}
	PositionFrame2(const Vector3 &offset)
	{
		m_offset[0] = offset.x;
		m_offset[1] = offset.y;
		m_offset[2] = offset.z;
	}

	Vector3 GetOffset() const { return Vector3(m_offset[0], m_offset[1], m_offset[2]); }

	float m_offset[3];	// +0x00
};

// name: string - as PositionFrame2
struct PositionFrame3
{
	PositionFrame3() {}
	PositionFrame3(const Vector3 &offset)
	{
		m_offset[0] = offset.x;
		m_offset[1] = offset.y;
		m_offset[2] = offset.z;
	}

	Vector3 GetOffset() const { return Vector3(m_offset[0], m_offset[1], m_offset[2]); }

	float m_offset[3];	// +0x00
};

// name: string - as PositionFrame2
struct PositionFrame4
{
	PositionFrame4() {}
	PositionFrame4(const Vector3 &offset)
	{
		m_offset[0] = offset.x;
		m_offset[1] = offset.y;
		m_offset[2] = offset.z;
	}

	Vector3 GetOffset() const { return Vector3(m_offset[0], m_offset[1], m_offset[2]); }

	float m_offset[3];	// +0x00
};

// name: string - "TargetFrames" 0x663094 with "Position" 0x65e16c
struct TargetFrame1
{
	TargetFrame1() {}
	TargetFrame1(const Vector3 &position)
	{
		m_position[0] = position.x;
		m_position[1] = position.y;
		m_position[2] = position.z;
	}

	Vector3 GetPosition() const { return Vector3(m_position[0], m_position[1], m_position[2]); }

	float m_position[3];	// +0x00
};

// name: string - "TargetFrames" 0x663094 with "Offset" 0x66306c
struct TargetFrame2
{
	TargetFrame2() {}
	TargetFrame2(const Vector3 &offset)
	{
		m_offset[0] = offset.x;
		m_offset[1] = offset.y;
		m_offset[2] = offset.z;
	}

	Vector3 GetOffset() const { return Vector3(m_offset[0], m_offset[1], m_offset[2]); }

	float m_offset[3];	// +0x00
};

// name: string - "ZoomFrames" 0x663088 with "FOV" 0x663068
struct ZoomFrame1
{
	ZoomFrame1() {}
	ZoomFrame1(float fov) : m_fov(fov) {}

	float m_fov;	// +0x00
};

// name: string - "ZoomFrames" 0x663088 with "FOV" 0x663068 and "VirtualDistance" 0x663058
struct ZoomFrame2
{
	ZoomFrame2() {}
	ZoomFrame2(float fov, float virtualDistance) : m_fov(fov), m_virtualDistance(virtualDistance) {}

	float m_fov;				// +0x00
	float m_virtualDistance;	// +0x04
};

// name: string - "TrackerData" 0x66307c with "Stiffness", "MinGround" and "ClampGround" (0x48a7e0, 0x48b140)
struct CameraTrackerData
{
	CameraTrackerData() {}
	// name: inferred - 0x48a7e0 copies the vector as a block
	CameraTrackerData(const Vector3 &stiffness, float minGround, float clampGround)
	{
		memcpy(m_stiffness, &stiffness, sizeof(m_stiffness));
		m_minGround = minGround;
		m_clampGround = clampGround;
	}

	float m_stiffness[3];	// +0x00
	float m_minGround;		// +0x0C
	float m_clampGround;	// +0x10
};

// name: string - the keys "AnimationType" to "MaxDisplayTime" (0x489c20, 0x48ab80)
struct CameraProperties
{
	int m_animationType;	// +0x00
	int m_positionType;		// +0x04
	int m_targetType;		// +0x08
	int m_zoomType;			// +0x0C
	int m_trackerType;		// +0x10
	float m_nearClipping;	// +0x14
	float m_farClipping;	// +0x18
	float m_minDisplayTime;	// +0x1C
	float m_maxDisplayTime;	// +0x20
};

// name: inferred - says which frame is active and how far the next one is reached
class CameraAnimation : public CameraObject
{
public:
	virtual CameraAnimation *Clone() = 0;
	virtual void Update(float time) {}
	virtual void GetFrame(int &frame, float &fraction) = 0;
	virtual void Restart() {}
	virtual int GetType() = 0;
	virtual void SetNumFrames(int count) = 0;
	virtual bool Unk1C() = 0;
};

// name: inferred - one frame for all time
// VTABLE: FLATOUT 0x00662b3c
// INSTANCE: FLATOUT 0x0047f400 ??_GCameraAnimation1@@UAEPAXI@Z
class CameraAnimation1 : public CameraAnimation
{
public:
	CameraAnimation1() : m_frame(0) {}

	virtual CameraAnimation *Clone();
	virtual void GetFrame(int &frame, float &fraction);
	virtual int GetType() { return 1; }
	virtual void SetNumFrames(int count) {}
	virtual bool Unk1C() { return false; }

	int m_frame;	// +0x04
};

// name: inferred - the frame follows from the position of the car
// VTABLE: FLATOUT 0x00662af8
// INSTANCE: FLATOUT 0x00480480 ??_GCameraAnimation2@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004804c0 ??1CameraAnimation2@@UAE@XZ
class CameraAnimation2 : public CameraAnimation
{
public:
	CameraAnimation2();
	CameraAnimation2(const CameraAnimation2 &animation);

	virtual CameraAnimation *Clone();
	virtual void GetFrame(int &frame, float &fraction);
	virtual void Restart();
	virtual int GetType() { return 2; }
	virtual void SetNumFrames(int count);
	virtual bool Unk1C() { return true; }

	void SetFrame(int index, const AnimationFrame2 &frame)
	{
		m_heights[index] = frame.m_carPosition[1];
		m_spline.SetPoint(index, Vector2(frame.m_carPosition[0], frame.m_carPosition[2]));
		Restart();
	}
	AnimationFrame2 GetFrame(int index)
	{
		AnimationFrame2 frame;
		const Vector2 &point = m_spline.m_points[index];
		frame.m_carPosition[0] = point.x;
		frame.m_carPosition[1] = m_heights[index];
		frame.m_carPosition[2] = point.y;
		return frame;
	}

	SharedArray<AnimationFrame2> m_frames;	// +0x04
	Array<float> m_heights;					// +0x10
	Spline<Vector2> m_spline;				// +0x1C
	float m_unk78;							// +0x78
};

// name: inferred - every frame lasts for its own time
// VTABLE: FLATOUT 0x00662ab0
// INSTANCE: FLATOUT 0x0047f520 ??_GCameraAnimation3@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004848e0 ??0CameraAnimation3@@QAE@XZ
class CameraAnimation3 : public CameraAnimation
{
public:
	CameraAnimation3() : m_restart(true), m_time(0), m_length(0) {}

	virtual CameraAnimation *Clone();
	virtual void Update(float time);
	virtual void GetFrame(int &frame, float &fraction);
	virtual void Restart();
	virtual int GetType() { return 3; }
	virtual void SetNumFrames(int count);
	virtual bool Unk1C() { return false; }

	void UpdateLength();
	void SetFrame(int index, const AnimationFrame3 &frame)
	{
		(*m_frames)[index] = frame;
		UpdateLength();
	}

	SharedArray<AnimationFrame3> m_frames;	// +0x04
	bool m_restart;							// +0x10
	float m_time;							// +0x14
	float m_length;							// +0x18
};

// name: inferred - active frame of the classes below, set for all of them by Camera::UpdateFrame
// VTABLE: FLATOUT 0x0066299c
// INSTANCE: FLATOUT 0x0047f280 ??_GCameraKey@@UAEPAXI@Z
class CameraKey
{
public:
	CameraKey() : m_frame(0), m_fraction(0), m_time(0) {}
	virtual ~CameraKey() {}

	int m_frame;		// +0x04
	float m_fraction;	// +0x08
	float m_time;		// +0x0C
};

// name: string - "PositionType" 0x663134; places the camera
// INSTANCE: FLATOUT 0x00662a6c ??_7CameraPosition@@6BCameraObject@@@
// INSTANCE: FLATOUT 0x0047f2a0 ??_GCameraPosition@@UAEPAXI@Z
class CameraPosition : public CameraKey, public CameraObject
{
public:
	CameraPosition() : m_unk18(false) {}
	virtual ~CameraPosition() {}

	virtual CameraPosition *Clone() = 0;
	virtual void SetUnk14(int value);
	virtual Vector3 GetPosition() = 0;
	virtual Vector3 &GetOffset(Vector3 &offset) = 0;	// name: inferred - 0x488c60 and 0x4883e0 read the result through the returned pointer
	virtual bool HasMatrix() { return false; }
	virtual void GetMatrix(Matrix &matrix) {}
	virtual float Unk1C(float value);
	virtual int GetType() = 0;
	virtual unsigned int GetNumFrames() = 0;
	virtual void SetNumFrames(int count) = 0;
	virtual void UpdateFrames() {}

	int m_unk14;	// +0x14
	bool m_unk18;	// +0x18
};

// name: inferred - on a curve through fixed positions
// VTABLE: FLATOUT 0x00662a30
// INSTANCE: FLATOUT 0x00662a2c ??_7CameraPosition1@@6BCameraObject@@@
// INSTANCE: FLATOUT 0x0047f700 ??_GCameraPosition1@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x00484940 ??0CameraPosition1@@QAE@XZ
class CameraPosition1 : public CameraPosition
{
public:
	CameraPosition1() : m_length(-1.0f), m_speed(-9999.0f) {}
	CameraPosition1(const CameraPosition1 &position);

	virtual CameraPosition *Clone();
	virtual Vector3 GetPosition();	// 0x00480bd0
	virtual Vector3 &GetOffset(Vector3 &offset);	// 0x00480dc0
	virtual int GetType() { return 1; }
	virtual unsigned int GetNumFrames();
	virtual void SetNumFrames(int count);
	virtual void UpdateFrames();

	void SetFrame(int index, const PositionFrame1 &frame)
	{
		m_spline.SetPoint(index, frame.GetPosition());
		m_spline.UpdateLengths(500);
	}

	Spline<Vector3> m_spline;	// +0x1C
	float m_length;			// +0x88, along the curve
	float m_speed;			// +0x8C, length in a second
	float m_acceleration;			// +0x90
	float m_error;			// +0x94, wanted length minus m_length
};

// name: inferred - offsets from the car
// VTABLE: FLATOUT 0x00662a7c
// INSTANCE: FLATOUT 0x00662a78 ??_7CameraPosition2@@6BCameraObject@@@
// INSTANCE: FLATOUT 0x0047f820 ??_GCameraPosition2@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0047f860 ??1CameraPosition2@@UAE@XZ
// INSTANCE: FLATOUT 0x004849b0 ??0CameraPosition2@@QAE@XZ
class CameraPosition2 : public CameraPosition
{
public:
	virtual CameraPosition *Clone();
	virtual Vector3 GetPosition();	// 0x00480eb0
	virtual Vector3 &GetOffset(Vector3 &offset);	// 0x00481430
	virtual int GetType() { return 2; }
	virtual unsigned int GetNumFrames();
	virtual void SetNumFrames(int count);

	void SetFrame(int index, const PositionFrame2 &frame) { (*m_frames)[index] = frame; }

	SharedArray<PositionFrame2> m_frames;	// +0x1C
};

// name: inferred - offsets from the car
// VTABLE: FLATOUT 0x006629c8
// INSTANCE: FLATOUT 0x006629c4 ??_7CameraPosition3@@6BCameraObject@@@
// INSTANCE: FLATOUT 0x0047f950 ??_GCameraPosition3@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0047f990 ??1CameraPosition3@@UAE@XZ
// INSTANCE: FLATOUT 0x00484a10 ??0CameraPosition3@@QAE@XZ
class CameraPosition3 : public CameraPosition
{
public:
	virtual CameraPosition *Clone();
	virtual Vector3 GetPosition();	// 0x00481b40
	virtual Vector3 &GetOffset(Vector3 &offset);
	virtual bool HasMatrix() { return true; }
	virtual void GetMatrix(Matrix &matrix);	// 0x00481c40
	virtual int GetType() { return 3; }
	virtual unsigned int GetNumFrames() { return m_frames->GetCount(); }
	virtual void SetNumFrames(int count)
	{
		m_frames->Clear();
		m_frames->Resize(count);
	}

	void GetFrame(int index, PositionFrame3 &frame) const { frame = (*m_frames)[index]; }
	void SetFrame(int index, const PositionFrame3 &frame) { (*m_frames)[index] = frame; }

	SharedArray<PositionFrame3> m_frames;	// +0x1C
};

// name: inferred - offsets from the car
// VTABLE: FLATOUT 0x006629fc
// INSTANCE: FLATOUT 0x006629f8 ??_7CameraPosition4@@6BCameraObject@@@
// INSTANCE: FLATOUT 0x0047fb00 ??_GCameraPosition4@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0047fb40 ??1CameraPosition4@@UAE@XZ
// INSTANCE: FLATOUT 0x00484a70 ??0CameraPosition4@@QAE@XZ
class CameraPosition4 : public CameraPosition
{
public:
	virtual CameraPosition *Clone();
	virtual Vector3 GetPosition();	// 0x00481750
	virtual Vector3 &GetOffset(Vector3 &offset)
	{
		PositionFrame4 frame;
		GetFrame(m_frame, frame);
		offset = frame.GetOffset();
		return offset;
	}
	virtual bool HasMatrix() { return true; }
	virtual void GetMatrix(Matrix &matrix);	// 0x00481850
	virtual int GetType();
	virtual unsigned int GetNumFrames() { return m_frames->GetCount(); }
	virtual void SetNumFrames(int count)
	{
		m_frames->Clear();
		m_frames->Resize(count);
	}

	void GetFrame(int index, PositionFrame4 &frame) const { frame = (*m_frames)[index]; }
	void SetFrame(int index, const PositionFrame4 &frame) { (*m_frames)[index] = frame; }

	SharedArray<PositionFrame4> m_frames;	// +0x1C
};

// name: string - "TargetType" 0x663128; the point the camera looks at
// INSTANCE: FLATOUT 0x00662994 ??_7CameraTarget@@6BCameraObject@@@
// INSTANCE: FLATOUT 0x0047f2f0 ??_GCameraTarget@@UAEPAXI@Z
class CameraTarget : public CameraKey, public CameraObject
{
public:
	virtual ~CameraTarget() {}

	virtual CameraTarget *Clone() = 0;
	virtual Vector3 GetTarget() = 0;
	virtual void SetUnk14(int value) { m_unk14 = value; }
	virtual int GetType() = 0;
	virtual unsigned int GetNumFrames() = 0;
	virtual void SetNumFrames(int count) = 0;

	int m_unk14;	// +0x14
};

// name: inferred - fixed positions
// VTABLE: FLATOUT 0x00662b60
// INSTANCE: FLATOUT 0x00662b5c ??_7CameraTarget1@@6BCameraObject@@@
// INSTANCE: FLATOUT 0x0047fc50 ??_GCameraTarget1@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0047fc90 ??1CameraTarget1@@UAE@XZ
// INSTANCE: FLATOUT 0x00484ad0 ??0CameraTarget1@@QAE@XZ
class CameraTarget1 : public CameraTarget
{
public:
	virtual CameraTarget *Clone();
	virtual Vector3 GetTarget();	// 0x00481cc0
	virtual int GetType() { return 1; }
	virtual unsigned int GetNumFrames();
	virtual void SetNumFrames(int count);

	void SetFrame(int index, const TargetFrame1 &frame) { (*m_frames)[index] = frame; }

	SharedArray<TargetFrame1> m_frames;	// +0x18
};

// name: inferred - offsets from the car
// VTABLE: FLATOUT 0x006629a8
// INSTANCE: FLATOUT 0x006629a4 ??_7CameraTarget2@@6BCameraObject@@@
// INSTANCE: FLATOUT 0x0047fdf0 ??_GCameraTarget2@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0047fe30 ??1CameraTarget2@@UAE@XZ
// INSTANCE: FLATOUT 0x00484b30 ??0CameraTarget2@@QAE@XZ
class CameraTarget2 : public CameraTarget
{
public:
	virtual CameraTarget *Clone();
	virtual Vector3 GetTarget();	// 0x00481fe0
	virtual int GetType() { return 2; }
	virtual unsigned int GetNumFrames() { return m_frames->GetCount(); }
	virtual void SetNumFrames(int count)
	{
		m_frames->Clear();
		m_frames->Resize(count);
	}

	void SetFrame(int index, const TargetFrame2 &frame) { (*m_frames)[index] = frame; }

	SharedArray<TargetFrame2> m_frames;	// +0x18
};

// name: string - "ZoomType" 0x66310c
// INSTANCE: FLATOUT 0x0066298c ??_7CameraZoom@@6BCameraObject@@@
// INSTANCE: FLATOUT 0x0047f340 ??_GCameraZoom@@UAEPAXI@Z
class CameraZoom : public CameraKey, public CameraObject
{
public:
	virtual ~CameraZoom() {}

	virtual CameraZoom *Clone() = 0;
	virtual float GetFov(float value) = 0;
	virtual bool Unk0C() = 0;
	virtual void SetUnk14(int value) { m_unk14 = value; }
	virtual int GetType() = 0;
	virtual unsigned int GetNumFrames() = 0;
	virtual void SetNumFrames(int count) = 0;

	int m_unk14;	// +0x14
};

// name: inferred - field of view for each frame
// VTABLE: FLATOUT 0x00662ad4
// INSTANCE: FLATOUT 0x00662ad0 ??_7CameraZoom1@@6BCameraObject@@@
// INSTANCE: FLATOUT 0x0047ff90 ??_GCameraZoom1@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x0047ffd0 ??1CameraZoom1@@UAE@XZ
// INSTANCE: FLATOUT 0x00484b90 ??0CameraZoom1@@QAE@XZ
class CameraZoom1 : public CameraZoom
{
public:
	virtual CameraZoom *Clone();
	virtual float GetFov(float value);	// 0x00482560
	virtual bool Unk0C() { return false; }
	virtual int GetType() { return 1; }
	virtual unsigned int GetNumFrames();
	virtual void SetNumFrames(int count);

	void SetFrame(int index, const ZoomFrame1 &frame) { (*m_frames)[index] = frame; }

	SharedArray<ZoomFrame1> m_frames;	// +0x18
};

// name: inferred - field of view and "VirtualDistance" for each frame
// VTABLE: FLATOUT 0x00662b1c
// INSTANCE: FLATOUT 0x00662b18 ??_7CameraZoom2@@6BCameraObject@@@
// INSTANCE: FLATOUT 0x00480140 ??_GCameraZoom2@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x00480180 ??1CameraZoom2@@UAE@XZ
// INSTANCE: FLATOUT 0x00484bf0 ??0CameraZoom2@@QAE@XZ
class CameraZoom2 : public CameraZoom
{
public:
	virtual CameraZoom *Clone();
	virtual float GetFov(float value);	// 0x004826a0
	virtual bool Unk0C() { return true; }
	virtual int GetType() { return 2; }
	virtual unsigned int GetNumFrames();
	virtual void SetNumFrames(int count);

	void SetFrame(int index, const ZoomFrame2 &frame) { (*m_frames)[index] = frame; }

	SharedArray<ZoomFrame2> m_frames;	// +0x18
};

// name: inferred - four times in 0x482560, the scripts give the field of view in degrees
inline float DegreesToRadians(float degrees)
{
	return degrees * (3.1415927f / 180.0f);
}

// name: inferred - angle at which the picture of a frame from its "VirtualDistance" is seen from another distance, four times in 0x4826a0
inline float GetViewAngle(const ZoomFrame2 &frame, float distance)
{
	float fov = DegreesToRadians(frame.m_fov);
	float size = tanf(fov * 0.5f) * frame.m_virtualDistance;
	return atanf(size / distance);
}

// name: inferred - expanded in 0x4829a0
inline float MinFloat(float a, float b)
{
	return a < b ? a : b;
}
inline float MaxFloat(float a, float b)
{
	return a > b ? a : b;
}

// name: string - "Area" 0x663074; a polygon on the ground in which the camera is used
// VTABLE: FLATOUT 0x00662a60
// INSTANCE: FLATOUT 0x00480230 ??_GCameraArea@@UAEPAXI@Z
class CameraArea : public CameraObject
{
public:
	CameraArea() {}
	CameraArea(const CameraArea &area);
	virtual ~CameraArea() {}	// 0x480230 stores the virtual table of the class first

	virtual CameraArea *Clone();

	int GetNumPoints() const { return m_points.GetCount(); }
	Vector2 &GetPoint(int index) { return m_points[index]; }
	void UpdateBounds();
	bool Contains(const Vector2 &point) const;	// 0x00482a60
	void AddPoint(const Vector2 &point)
	{
		m_points.Add(point);
		UpdateBounds();
	}

	Array<Vector2> m_points;	// +0x04
	Vector2 m_min;				// +0x10
	Vector2 m_max;				// +0x18
};

// VTABLE: FLATOUT 0x00667188
// INSTANCE: FLATOUT 0x004f2fd0 ??_GCameraView@@UAEPAXI@Z
// name: inferred - the place and the lens from that a part of the screen is drawn. The constructor 0x4f2f70 calls the one of Dummy
class CameraView : public Dummy
{
public:
	CameraView();				// 0x004f2f70
	void ResetMatrices();		// 0x004f3030
	void UpdateMatrices();		// 0x004f30e0

	ViewVolume m_volume;		// +0x0F0
	float m_nearClipping;		// +0x10C
	float m_farClipping;		// +0x110
	float m_fov;				// +0x114
	float m_aspectRatio;		// +0x118, 0x4c8a80 divides 1 by it
	float m_unk11C;				// +0x11C, 1 in the constructor
	Vector3 m_velocity;			// +0x120, change of the position in a second
	int m_unk12C;				// +0x12C
	Matrix m_viewMatrices[8];	// +0x130, the inverse of the matrix now and in the seven updates before
};

// name: string - "TrackerType" 0x6630c4; moves the view to what position, target and zoom ask for
class CameraTracker : public CameraObject
{
public:
	CameraTracker(Camera *camera) : m_camera(camera) {}

	virtual CameraTracker *Clone() = 0;
	virtual bool Update(float time, CameraView *view) = 0;
	virtual void Reset(CameraView *view, const Matrix *carMatrix, const Matrix *targetMatrix) = 0;
	virtual int GetType() = 0;
	void SetView(const Vector3 &position, const Vector3 &target, CameraView *view);	// 0x004875e0

	Camera *m_camera;	// +0x04
};

// name: inferred - see CameraTracker
// VTABLE: FLATOUT 0x00662bc4
class CameraTracker1 : public CameraTracker
{
public:
	CameraTracker1(Camera *camera) : CameraTracker(camera) {}

	virtual CameraTracker *Clone();
	virtual bool Update(float time, CameraView *view);	// 0x00487940
	virtual void Reset(CameraView *view, const Matrix *carMatrix, const Matrix *targetMatrix) {}
	virtual int GetType();
};

// name: inferred - the only one with "TrackerData"
// VTABLE: FLATOUT 0x00662bb0
// INSTANCE: FLATOUT 0x00484d20 ??_GCameraTracker2@@UAEPAXI@Z
class CameraTracker2 : public CameraTracker
{
public:
	CameraTracker2(Camera *camera) : CameraTracker(camera) {}
	CameraTracker2(const CameraTracker2 &tracker);

	virtual CameraTracker *Clone();
	virtual bool Update(float time, CameraView *view);	// 0x00487b80
	virtual void Reset(CameraView *view, const Matrix *carMatrix, const Matrix *targetMatrix);	// 0x00488340
	virtual int GetType();

	CameraTrackerData &GetData() { return m_data; }

	Vector3 m_unk8;				// +0x08, offset of the camera with x and z negated, as in CameraTracker3
	Vector3 m_unk14;			// +0x14, angles, y is the direction of the target
	float m_unk20;				// +0x20
	CameraTrackerData m_data;	// +0x24
};

// VTABLE: FLATOUT 0x00662bd8
// name: inferred - turns around the driver who has left the car
// INSTANCE: FLATOUT 0x00486e50 ??_GCameraTracker3@@UAEPAXI@Z
class CameraTracker3 : public CameraTracker
{
public:
	CameraTracker3(Camera *camera) : CameraTracker(camera) {}

	// INSTANCE: FLATOUT 0x00486df0 ?Clone@CameraTracker3@@UAEPAVCameraTracker@@XZ
	virtual CameraTracker *Clone() { return new CameraTracker3(m_camera); }
	virtual bool Update(float time, CameraView *view);	// 0x004883e0
	virtual void Reset(CameraView *view, const Matrix *carMatrix, const Matrix *targetMatrix);	// 0x00488c60
	virtual int GetType();
	bool FindGround(const Vector3 &position, float *height);	// 0x00487890

	Vector3 m_unk8;				// +0x08, offset of the camera with x and z negated, m_unk8.y follows the ground in Update
	Vector3 m_unk14;			// +0x14, angles, y is the direction of the car
	float m_startAngle;			// +0x20
	float m_endAngle;			// +0x24
	float m_unk28;				// +0x28, highest distance from the ground at which it still counts
	float m_unk2C;				// +0x2C, smallest distance from the ground
	int m_unk30;				// +0x30
	Vector3 m_unk34;			// +0x34, 0.2, 0.6 or 0.1, and 0.1, see 0x4883e0
	float m_time;				// +0x40, since Reset
};

// name: inferred - base of Camera: 0x47ee60 and 0x47eef0 store these two members before the vtable of Camera
class CameraBase : public CameraObject
{
public:
	CameraBase() : m_nearClipping(0.5f), m_farClipping(1000.0f) {}

	float m_nearClipping;	// +0x04
	float m_farClipping;	// +0x08
};

// name: inferred - a camera of the scripts, made of one part for each "...Type"
// VTABLE: FLATOUT 0x00662974
// INSTANCE: FLATOUT 0x0047eeb0 ??_GCamera@@UAEPAXI@Z
class Camera : public CameraBase
{
public:
	Camera();
	Camera(const Camera &camera);
	~Camera();

	virtual void Update(float time);	// 0x0047f070
	virtual int GetUnk24();
	virtual void Reset(CameraView *view, const Matrix *carMatrix, const Matrix *targetMatrix);
	virtual Camera *Clone();

	void UpdateFrame();

	void SetAnimation(CameraAnimation *animation)
	{
		delete m_animation;
		m_animation = animation;
		UpdateParts();
	}
	void SetPosition(CameraPosition *position)
	{
		delete m_position;
		m_position = position;
		UpdateParts();
	}
	void SetTarget(CameraTarget *target)
	{
		delete m_target;
		m_target = target;
		UpdateParts();
	}
	void SetZoom(CameraZoom *zoom)
	{
		delete m_zoom;
		m_zoom = zoom;
		UpdateParts();
	}
	void SetTracker(CameraTracker *tracker)
	{
		delete m_tracker;
		m_tracker = tracker;
		m_tracker->Reset(NULL, NULL, NULL);
	}
	void SetArea(CameraArea *area)
	{
		delete m_area;
		m_area = area;
	}
	void UpdateParts()
	{
		if (m_animation)
			m_animation->Restart();
		if (m_position)
			m_position->UpdateFrames();
	}

	CameraPosition *m_position;		// +0x0C
	CameraTarget *m_target;			// +0x10
	CameraZoom *m_zoom;				// +0x14
	CameraAnimation *m_animation;	// +0x18
	CameraArea *m_area;				// +0x1C
	CameraTracker *m_tracker;		// +0x20
	int m_unk24;					// +0x24
	bool m_enabled;					// +0x28
	int m_fixedFrame;				// +0x2C, -1: the animation gives the frame
	int m_unk30;					// +0x30
	int m_unk34;					// +0x34
	float m_minDisplayTime;			// +0x38
	float m_maxDisplayTime;			// +0x3C
	int m_numUpdates;				// +0x40
};

// name: inferred - changes the parts of one camera
// INSTANCE: FLATOUT 0x00489260 ??_GCameraEditor@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00662d28
class CameraEditor
{
public:
	CameraEditor() {}
	virtual ~CameraEditor() {}

	virtual void SetMatrices(const Matrix *carMatrix, const Matrix *targetMatrix);
	virtual int GetCurrent() = 0;
	virtual void Select(int index) = 0;
	virtual int GetNumCameras() = 0;
	virtual int AddFromTemplate(int index) = 0;
	virtual int AddCamera() = 0;
	virtual void Load() = 0;
	virtual void LoadAll() = 0;
	virtual void Save() = 0;
	virtual void Unk28() = 0;
	virtual void BeginSave() = 0;
	virtual void EndSave() = 0;
	virtual Camera *GetCamera();
	virtual void RemoveTarget();
	virtual void RemoveZoom();
	virtual void SetProperties(const CameraProperties &properties);
	virtual void SetAnimationType(int numFrames, int type);
	virtual void SetPositionType(int numFrames, int type);
	virtual void SetTargetType(int numFrames, int type);
	virtual void SetZoomType(int numFrames, int type);
	virtual void Enable();
	virtual void SetTrackerType(int type);
	virtual void SetAnimationFrame2(int index, const AnimationFrame2 &frame);
	virtual void SetAnimationFrame3(int index, const AnimationFrame3 &frame);
	virtual void SetPositionFrame3(int index, const PositionFrame3 &frame);
	virtual void SetPositionFrame4(int index, const PositionFrame4 &frame);
	virtual void SetPositionFrame2(int index, const PositionFrame2 &frame);
	virtual void SetPositionFrame1(int index, const PositionFrame1 &frame);
	virtual void SetTargetFrame2(int index, const TargetFrame2 &frame);
	virtual void SetTargetFrame1(int index, const TargetFrame1 &frame);
	virtual void SetZoomFrame2(int index, const ZoomFrame2 &frame);
	virtual void SetZoomFrame1(int index, const ZoomFrame1 &frame);
	virtual void SetTrackerData(const CameraTrackerData &data);
	virtual unsigned int GetNumFrames();
	virtual void GetProperties(CameraProperties &properties);
	virtual void GetAnimationFrame2(int index, AnimationFrame2 &frame);
	virtual void GetAnimationFrame3(int index, AnimationFrame3 &frame);
	virtual void GetPositionFrame3(int index, PositionFrame3 &frame);	// 0x00485b10
	virtual void GetPositionFrame4(int index, PositionFrame4 &frame);
	virtual void GetPositionFrame2(int index, PositionFrame2 &frame);	// 0x00485b10
	virtual void GetPositionFrame1(int index, PositionFrame1 &frame);
	virtual void GetTargetFrame2(int index, TargetFrame2 &frame);	// 0x00485e10
	virtual void GetTargetFrame1(int index, TargetFrame1 &frame);	// 0x00485cb0
	virtual void GetZoomFrame2(int index, ZoomFrame2 &frame);
	virtual void GetZoomFrame1(int index, ZoomFrame1 &frame);
	virtual void GetTrackerData(CameraTrackerData &data);
	virtual void ConvertPosition(int type);
	virtual void ConvertTarget(int type);
	virtual void ConvertZoom(int type);

	CameraAnimation2 *GetAnimation2() const
	{
		CameraAnimation *animation = m_camera->m_animation;
		if (animation && animation->GetType() == 2)
			return (CameraAnimation2 *)animation;
		return NULL;
	}
	CameraAnimation3 *GetAnimation3() const
	{
		CameraAnimation *animation = m_camera->m_animation;
		if (animation && animation->GetType() == 3)
			return (CameraAnimation3 *)animation;
		return NULL;
	}
	CameraTarget1 *GetTarget1() const
	{
		CameraTarget *target = m_camera->m_target;
		if (target && target->GetType() == 1)
			return (CameraTarget1 *)target;
		return NULL;
	}
	CameraTarget2 *GetTarget2() const
	{
		CameraTarget *target = m_camera->m_target;
		if (target && target->GetType() == 2)
			return (CameraTarget2 *)target;
		return NULL;
	}
	CameraZoom1 *GetZoom1() const
	{
		CameraZoom *zoom = m_camera->m_zoom;
		if (zoom && zoom->GetType() == 1)
			return (CameraZoom1 *)zoom;
		return NULL;
	}
	CameraZoom2 *GetZoom2() const
	{
		CameraZoom *zoom = m_camera->m_zoom;
		if (zoom && zoom->GetType() == 2)
			return (CameraZoom2 *)zoom;
		return NULL;
	}
	CameraTracker2 *GetTracker2() const
	{
		CameraTracker *tracker = m_camera->m_tracker;
		if (tracker && tracker->GetType() == 2)
			return (CameraTracker2 *)tracker;
		return NULL;
	}

	Camera *m_camera;				// +0x04
	const Matrix *m_carMatrix;		// +0x08
	const Matrix *m_targetMatrix;	// +0x0C
};

// name: inferred - reads the cameras of a script and writes them back
// INSTANCE: FLATOUT 0x004893d0 ??_GCameraScript@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00662c58
class CameraScript : public CameraEditor
{
public:
	CameraScript(const char *fileName, PointerList<Camera *> *cameras);
	~CameraScript();

	virtual int GetCurrent();
	virtual void Select(int index);
	virtual int GetNumCameras();
	virtual int AddFromTemplate(int index);
	virtual int AddCamera();
	virtual void Load();
	virtual void LoadAll();
	virtual void Save();
	virtual void Unk28() {}
	virtual void BeginSave();
	virtual void EndSave();
	virtual int GetNumTemplates();
	virtual const char *GetTemplateName(int index);

private:
	void LoadCamera(const LuaValue &value);
	void LoadPositionFrames(int numFrames, int type, const LuaValue &frames);
	void LoadTargetFrames(int numFrames, int type, const LuaValue &frames);
	void LoadZoomFrames(int numFrames, int type, const LuaValue &frames);
	void LoadAnimationFrames(int numFrames, int type, const LuaValue &frames);
	void LoadTracker(int type, const LuaValue &value);
	void LoadArea(const LuaValue &value);
	void LoadTemplates();
	void SaveCamera(int index);
	void SavePositionFrames(int type);
	void SaveTargetFrames(int type);
	void SaveZoomFrames(int type);
	void SaveAnimationFrames(int type);
	void SaveTracker(int type);
	void SaveArea();
	void Print(const char *format, ...);

	LuaState *m_script;				// +0x10
	LuaState m_templateScript;		// +0x14
	PointerList<Camera *> *m_cameras;	// +0x20
	String m_fileName;				// +0x24
	int m_current;					// +0x40
	bool m_saving;					// +0x44
	int m_numSaved;					// +0x48
	File m_file;					// +0x4C
	Array<String *> m_templates;	// +0x74
};

// FUNCTION: FLATOUT 0x0047f800
// name: inferred - number of key frames, the same code for all frames of 12 bytes
inline unsigned int CameraPosition2::GetNumFrames()
{
	return m_frames->GetCount();
}

// FUNCTION: FLATOUT 0x00480280
// name: inferred - no meaning known, always 1 here
inline float CameraPosition::Unk1C(float value)
{
	return 1.0f;
}

// FUNCTION: FLATOUT 0x00480290
// name: inferred - stores the member at +0x14
inline void CameraPosition::SetUnk14(int value)
{
	m_unk14 = value;
}

// FUNCTION: FLATOUT 0x00484cb0
// name: inferred - number of the class, 0x48b140 writes it
inline int CameraTracker1::GetType()
{
	return 1;
}

// FUNCTION: FLATOUT 0x00484d10
// name: inferred - see CameraTracker1
inline int CameraTracker2::GetType()
{
	return 2;
}

// FUNCTION: FLATOUT 0x00486e40
// name: inferred - see CameraTracker1
inline int CameraTracker3::GetType()
{
	return 3;
}

#endif
