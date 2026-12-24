// A driver on another machine.
// File name: inferred (class with vtable 0x663500).
#ifndef NETWORKPLAYER_H
#define NETWORKPLAYER_H

#include "Array.h"
#include "Network.h"
#include "Player.h"

// VTABLE: FLATOUT 0x006605f0
// name: inferred - message with the state of the car, another thread reads it
class CarMessageBuffer : public LockedObject
{
public:
	CarMessageBuffer() : m_isNew(false) {}
	// INSTANCE: FLATOUT 0x0044a6b0 ?Lock@CarMessageBuffer@@UAEPAUCarMessage@@XZ
	virtual CarMessage *Lock()
	{
		EnterCriticalSection(&m_lock);
		return &m_message;
	}

	bool m_isNew;			// +0x1C
	char m_pad1D[3];		// +0x1D
	CarMessage m_message;	// +0x20
};

// name: inferred - 0x43efc0 makes one for every player of the session that is not on this machine
// VTABLE: FLATOUT 0x00663500
class NetworkPlayer : public Player
{
public:
	NetworkPlayer(int index);					// 0x004918e0
	// evidence: no destructor of its own, 0x491990 does not store the table of this class
	virtual void Unk4(float time);				// 0x00491b10
	virtual void Unk10(int a, int timeStep);	// 0x004919c0
	virtual void Unk28();						// 0x00491a80
	virtual int Unk40();						// 0x00492080
	virtual void Unk44(const CarMessage *message);	// 0x00491bd0
	virtual void Unk48(const CarInputMessage *message);	// 0x00491e80
	virtual bool Unk4C();						// 0x004918c0
	virtual bool Unk50();						// 0x004918d0

	void Unk491ce0();							// 0x00491ce0
	void Unk491d40(const CarMessage *message);	// 0x00491d40
	void Unk491f20();							// 0x00491f20
	void Unk4920a0();							// 0x004920a0

	int m_unk4D0;				// +0x4D0
	int m_unk4D4;				// +0x4D4
	int m_inputTime;			// +0x4D8, name: inferred - of the last CarInputMessage
	bool m_unk4DC;				// +0x4DC
	int m_unk4E0;				// +0x4E0, the time step
	CarMessage m_message;		// +0x4E4
	Array<CarMessage> m_messages;	// +0x518, sorted by time
	bool m_unk524;				// +0x524, set when the player has disconnected
	bool m_unk525;				// +0x525
	int m_unk528[2];			// +0x528
};

extern float g_unk68BDD8;	// 0x0068bdd8, largest change of the steering in a second

#endif
