// The car. Only the members proven so far; the rest is open.
// File name: inferred (class name from the script table "Car").
#ifndef CAR_H
#define CAR_H

#include "Array.h"
#include "Drivetrain.h"
#include "DynamicObject.h"
#include "EngineSound.h"
#include "Material.h"
#include "Player.h"
#include "Ragdoll.h"
#include "SkidMarks.h"
#include "Sound.h"

struct CarLight;

// name: inferred - what a wheel stands on, 0x4092d0 takes the largest values of the four wheels
struct WheelSurface
{
	char m_pad0[0x30];				// +0x00
	float m_unk30;					// +0x30, grip for braking
	char m_pad34[4];				// +0x34
	float m_unk38;					// +0x38, grip in curves
	char m_pad3C[4];				// +0x3C
	float m_unk40;					// +0x40, multiplied by the speed
};

// name: inferred - one of the four entries that 0x41c1d0 constructs with 0x434a30 at Car+0x5D0
struct CarWheel
{
	char m_pad0[0x170];				// +0x000
	int m_unk170;					// +0x170, 0x407ff0 and 0x408160 look for an entry where it is set
	char m_pad174[0x10];			// +0x174
	WheelSurface *m_surface;		// +0x184
	char m_pad188[0x58];			// +0x188
};

// name: inferred - what a recorder does, 0x433d70 stores a frame every 100 ms or moves the car along the stored ones
enum RecorderState
{
	RECORDER_OFF,
	RECORDER_RECORD,
	RECORDER_PLAY
};

// name: inferred - movement of the car or of its driver over time, frames of 0x2E bytes
class MotionRecorder
{
public:
	MotionRecorder()
	{
		m_maxFrames = 0;
		m_numFrames = 0;
		m_frames = 0;
		m_lastFrame = 0;
		m_currentFrame = 0;
		m_unk14 = 0;
		m_state = RECORDER_OFF;
	}

	// name: inferred - inlined twice in 0x428e30
	void Start(int state)
	{
		if (state == RECORDER_RECORD)
		{
			m_currentFrame = 0;
			m_lastFrame = 0;
			m_numFrames = 0;
			m_unk14 = 0;
		}
		m_currentFrame = m_frames;
		m_state = state;
		m_numFrames = 0;
	}
	void Stop() { m_state = RECORDER_OFF; }

	int m_maxFrames;		// +0x00
	int m_numFrames;		// +0x04
	char *m_frames;			// +0x08
	char *m_lastFrame;		// +0x0C
	char *m_currentFrame;	// +0x10
	int m_unk14;			// +0x14
	int m_state;			// +0x18, a RecorderState
};

// name: community - nya-common-fo1 "Car", re-checked: the constructor 0x41c1d0 builds CarPerformance at +0x350
class Car
{
public:
	// name: inferred - inlined in 0x406cf0
	void SetThrottle(float throttle, float value)
	{
		m_throttle = throttle;
		m_unk12B4 = value;
	}
	// name: inferred - inlined twice in 0x406cf0
	void SetBrake(float brake)
	{
		if (m_unk12A4)
			m_brake = 1.0f;
		else
			m_brake = brake;
	}

	~Car();	// 0x0041cf90
	void StartSounds();	// 0x004141a0
	void Unk414220(int time);	// 0x00414220
	void SetRecorderState(int state);	// 0x00428e30
	void Unk42c400(int a);	// 0x0042c400
	void UpdateLights();	// 0x004235b0
	void Unk418120(int a, int timeStep);	// 0x00418120
	float Unk416e40() const;	// 0x00416e40
	void CollectContacts();	// 0x00415b00
	void SetReflection(int a, int texture);	// 0x0041ed30

	int m_unk0[10];					// +0x0000, counters, 0x41d6a0 clears them and 0x41b9d0 counts them up
	char m_pad28[0x128];			// +0x0028
	RigidBody m_body;				// +0x0150
	char m_pad330[0x18];			// +0x0330
	ObjectNode *m_rootNode;			// +0x0348
	int m_unk34C;					// +0x034C
	CarPerformance m_performance;	// +0x0350
	char m_pad5C4[0xC];				// +0x05C4
	CarWheel m_wheels[4];			// +0x05D0
	char m_padD50[0x38C];			// +0x0D50
	int m_unk10DC;					// +0x10DC
	char m_pad10E0[0x1BC];			// +0x10E0
	float m_unk129C;				// +0x129C
	char m_pad12A0[4];				// +0x12A0
	bool m_unk12A4;					// +0x12A4, full brake
	float m_throttle;				// +0x12A8
	float m_brake;					// +0x12AC
	float m_unk12B0;				// +0x12B0, 0x44a5f0 looks at it together with the nitro
	float m_unk12B4;				// +0x12B4
	float m_steering;				// +0x12B8
	char m_pad12BC[0x14];			// +0x12BC
	Vector3 m_previousSpeed;		// +0x12D0, m_body.m_speed before the update
	char m_pad12DC[0x994];			// +0x12DC
	bool m_unk1C70;					// +0x1C70
	char m_pad1C71[0x26F];			// +0x1C71
	RigidBody *m_driverBodies;		// +0x1EE0, parts of the driver, start of the object that 0x4bf200 constructs
	int m_numDriverBodies;			// +0x1EE4
	char m_pad1EE8[0x18];			// +0x1EE8
	int m_unk1F00;					// +0x1F00
	char m_pad1F04[0xAF4];			// +0x1F04
	SkidMarks m_skidMarks[4];		// +0x29F8, one for each wheel
	int m_unk3698;					// +0x3698
	int m_unk369C;					// +0x369C
	int m_lightTexture;				// +0x36A0, second texture of a light that is off, as in Material::m_unk8
	int m_litTexture;				// +0x36A4, the same for a light that is on
	Array<Material *> m_reflecting;	// +0x36A8, materials that 0x41ed30 changes
	char m_pad36B4[0x68];			// +0x36B4
	Array<CarLight *> m_lights;		// +0x371C
	Player *m_player;				// +0x3728
	MotionRecorder m_driverRecorder;	// +0x372C, 0x418510 gives it to 0x433fd0 with the ragdoll
	MotionRecorder m_recorder;		// +0x3748
	int m_recorderState;			// +0x3764, a RecorderState, a computer driver does nothing while the car is played back
	unsigned int m_flags;			// +0x3768, 1: the driver is recorded too, 0x40: the lights are on
	char m_pad376C[0x14];			// +0x376C
	int m_unk3780;					// +0x3780
	int m_unk3784;					// +0x3784
	int m_unk3788;					// +0x3788
	int m_unk378C;					// +0x378C
	int m_unk3790;					// +0x3790
	int m_unk3794;					// +0x3794, time since m_unk3790 was set
	int m_unk3798;					// +0x3798
	int m_unk379C;					// +0x379C, time since m_unk3798 was set
	float m_unk37A0;					// +0x37A0, a copy of the setting at +0x38
	char m_pad37A4[0x18];			// +0x37A4
	int m_unk37BC;					// +0x37BC, first argument of 0x418120
	int m_timeStep;					// +0x37C0, in ms
	float m_timeStepSeconds;		// +0x37C4
	int m_unk37C8;					// +0x37C8, first argument of 0x418120
	char m_pad37CC[0x2C];			// +0x37CC
	EngineSound m_engineSound;		// +0x37F8
	CarSoundEffects m_soundEffects;	// +0x4258
	Array<Contact> m_contacts;		// +0x4FD4, those of this update
	Array<Contact> m_allContacts;	// +0x4FE0, 0x415b00 collects at most 64 here
};

// name: inferred - the object the physics passes to the callback 0x41b9d0
struct CarContactObject
{
	char m_pad0[0x174];				// +0x000
	unsigned int m_unk174;			// +0x174, selects the counter of the car
};

void CountCarContact(const CarContactObject *object, Car *car);

#endif
