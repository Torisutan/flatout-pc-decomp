// The main window of the program and its clock.
// File name: inferred (class with the vtable 0x666ff8, the program's own class with 0x65ec60 is derived from it).
#ifndef APPLICATION_H
#define APPLICATION_H

#include "Timer.h"

// name: inferred - constructed by 0x62ee40, which stores its address in 0x6c009c
class Application
{
public:
	virtual ~Application();		// slot 0
	virtual void Unk4() = 0;	// slot 1
	virtual void Unk8() = 0;	// slot 2
	virtual void UnkC() = 0;	// slot 3

	Timer m_timer;		// +0x08
	int m_unk28;		// +0x28
	int m_unk2C;		// +0x2C, the loops of the game end when it is set
	int m_unk30;		// +0x30
	int m_unk34;		// +0x34
	int m_unk38;		// +0x38
	int m_unk3C;		// +0x3C
};

extern Application *g_application;	// 0x006c009c

#endif
