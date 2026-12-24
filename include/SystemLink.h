// Sessions in the local network.
// File name: string - "StartSystemLink" 0x663410 is the script function that creates the objects.
#ifndef SYSTEMLINK_H
#define SYSTEMLINK_H

#include "Array.h"
#include "Session.h"

// INSTANCE: FLATOUT 0x004910f0 ??_GSystemLinkSession@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00663318
// name: inferred - made by the script function StartSystemLink 0x491430
class SystemLinkSession : public Session
{
public:
	SystemLinkSession() { m_unk10 = NULL; }
	virtual ~SystemLinkSession() {}

	virtual Session *Reset();		// 0x004910b0
	virtual bool CreateSession();	// 0x0048b920
	virtual void DeleteSession();	// 0x0048bb10
};

#pragma pack(push, 1)

// name: inferred - a session that answered. Packed: 0x49caf0 steps by 93 bytes
struct SystemLinkSessionEntry
{
	SessionInfoMessage m_message;	// +0x00
	bool m_old;						// +0x5C, name: inferred - set by Refresh, entries that still have it at the end of the search are dropped
};

#pragma pack(pop)

// VTABLE: FLATOUT 0x00663bd8
// name: inferred - made by the script function StartSystemLink 0x491430
class SystemLinkSessionList : public SessionList
{
public:
	SystemLinkSessionList();	// 0x0049c830

	virtual NetId GetNetId();			// 0x0049c900
	virtual NetworkId GetSessionId();	// 0x0049c930
	virtual WideString GetSessionName();	// 0x0049c950
	virtual int GetTrackNum();			// 0x0049c990
	virtual int GetMaxPublicSlots();	// 0x0049c9a0
	virtual int GetMaxPrivateSlots() { return 0; }
	virtual int GetPublicFilledSlots();	// 0x0049c9c0
	virtual int GetPrivateFilledSlots() { return 0; }
	virtual int GetNumSessions();		// 0x0049c9e0
	virtual bool Update() { return true; }
	virtual void Refresh();				// 0x0049ca00
	virtual bool IsRefreshCompleted();	// 0x0049ca60
	virtual void RefreshConnectionQuality() {}
	virtual bool IsRefreshConnectionQualityCompleted() { return true; }
	virtual SessionInfo GetSessionInfo();	// 0x0049cac0
	~SystemLinkSessionList();	// 0x0049c890

	int FindSession(const NetworkId &sessionId);	// 0x0049cb80
	static void OnSearchCompleted(void *list);	// 0x0049ca70
	static void OnSessionFound(void *list, const SessionInfoMessage *message);	// 0x0049caf0

	// INSTANCE: FLATOUT 0x0049cbf0 ?Grow@?$Array@USystemLinkSessionEntry@@@@QAEXXZ
	Array<SystemLinkSessionEntry> m_sessions;	// +0x08
	bool m_refreshCompleted;					// +0x14
};

#endif
