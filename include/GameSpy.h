// Sessions in the internet.
// File name: string - "StartGameSpy" 0x6633b4 is the script function that creates the objects.
#ifndef GAMESPY_H
#define GAMESPY_H

#include "Session.h"

// VTABLE: FLATOUT 0x00663f30
// INSTANCE: FLATOUT 0x004a5cc0 ??_GGameSpySession@@UAEPAXI@Z
// name: inferred - made by the script function StartGameSpy 0x4914b0
class GameSpySession : public Session
{
public:
	virtual ~GameSpySession() {}	// evidence: 0x4a5cc0 stores the vtable of this class first
	virtual Session *Reset();		// 0x004a5c80
	virtual bool CreateSession();	// 0x004a5ce0
	virtual bool Update();			// 0x004a5d20
	virtual void Unk8(bool unk);		// 0x004a5d10
	virtual void SetSessionInfo(const SessionInfo &info);	// 0x004a5d30
};

// VTABLE: FLATOUT 0x00663f78
// name: inferred - made by the script function StartGameSpy 0x4914b0. Always empty
class GameSpySessionList : public SessionList
{
public:
	virtual NetId GetNetId() { NetId netId; return netId; }
	virtual NetworkId GetSessionId();	// 0x004a5d60
	virtual WideString GetSessionName();	// 0x004a5d70
	virtual int GetTrackNum() { return 0; }
	virtual int GetMaxPublicSlots() { return 0; }
	virtual int GetMaxPrivateSlots() { return 0; }
	virtual int GetPublicFilledSlots() { return 0; }
	virtual int GetPrivateFilledSlots() { return 0; }
	virtual int GetNumSessions() { return 0; }
	virtual bool Update() { return true; }
	virtual void Refresh() {}
	virtual bool IsRefreshCompleted() { return true; }
	virtual void RefreshConnectionQuality() {}
	virtual bool IsRefreshConnectionQualityCompleted() { return true; }
	virtual SessionInfo GetSessionInfo();	// 0x004a5d40
};

#endif
