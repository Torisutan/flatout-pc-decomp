// The main window of the program and its clock.
// File name: inferred (class with the vtable 0x666ff8, the program's own class with 0x65ec60 is derived from it).
#ifndef APPLICATION_H
#define APPLICATION_H

#include <windows.h>
#include "Timer.h"

class Application;

extern Application *g_application;	// 0x006c009c

// INSTANCE: FLATOUT 0x00666ff8 ??_7Application@@6B@
// name: inferred - base of the class below, its vtable 0x666ff8 has three pure functions
class Application
{
public:
	Application()
	{
		g_application = this;
		m_unk28 = 0;
		m_unk2C = 0;
		m_unk30 = 0;
		m_unk34 = 0;
	}
	virtual ~Application()		// slot 0
	{
		g_application = NULL;
	}
	virtual LRESULT HandleMessage(HWND window, UINT message, WPARAM wParam, LPARAM lParam) = 0;	// slot 1
	virtual int PumpMessages(int wait) = 0;	// slot 2
	virtual void UnkC() = 0;	// slot 3

	Timer m_timer;		// +0x08
	int m_unk28;		// +0x28
	int m_unk2C;		// +0x2C, the loops of the game end when it is set
	int m_unk30;		// +0x30, first argument of WM_ACTIVATEAPP
	int m_unk34;		// +0x34, 0 while the window is minimized
};

// name: inferred - the class of the object 0x694ae0, constructed by 0x62ee40, vtable 0x65ec60
class GameApplication : public Application
{
public:
	GameApplication()
	{
		m_unk38 = 0;
		m_unk3C = 0;
	}
	virtual LRESULT HandleMessage(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
	virtual int PumpMessages(int wait);
	virtual void UnkC()
	{
	}

	int Start(HINSTANCE instance, int showDialog, int dialogOnly);	// 0x004384b0
	void Stop();	// 0x00438e40

	int m_unk38;		// +0x38
	int m_unk3C;		// +0x3C
	int m_unk40;		// +0x40
	HINSTANCE m_instance;	// +0x44
};

// function the compiler made for the class
// INSTANCE: FLATOUT 0x004382d0 ??_GGameApplication@@UAEPAXI@Z

extern GameApplication g_unk694AE0;	// 0x00694ae0

#endif
