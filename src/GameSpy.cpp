// Sessions in the internet.
// File name: string - "StartGameSpy" 0x6633b4 is the script function that creates the objects.
#include "GameSpy.h"

// FUNCTION: FLATOUT 0x004a5c80
// name: inferred - the script function of this name calls this virtual function
Session *GameSpySession::Reset()
{
	delete g_session;
	g_session = NULL;
	new (g_sessionMemory) GameSpySession;
	return g_session;
}

// FUNCTION: FLATOUT 0x004a5ce0
// name: inferred - the script function of this name calls this virtual function
bool GameSpySession::CreateSession()
{
	return Session::CreateSession();
}

// FUNCTION: FLATOUT 0x004a5cf0
// name: inferred - the script function of this name calls this virtual function
void Session::StartRace()
{
	g_network->StartRace();
	m_progress = SESSION_STARTING;
}

// FUNCTION: FLATOUT 0x004a5d10
// name: inferred - unknown purpose, the base class does the work
void GameSpySession::Unk8(bool unk)
{
	Session::Unk8(unk);
}

// FUNCTION: FLATOUT 0x004a5d20
// name: inferred - the script function of this name calls this virtual function
bool GameSpySession::Update()
{
	Session::Update();
	return true;
}

// FUNCTION: FLATOUT 0x004a5d30
// name: inferred - as in the base class
void GameSpySession::SetSessionInfo(const SessionInfo &info)
{
	Session::SetSessionInfo(info);
}

// FUNCTION: FLATOUT 0x004a5d40
// name: inferred - the script function of this name calls this virtual function
SessionInfo GameSpySessionList::GetSessionInfo()
{
	return SessionInfo();
}

// FUNCTION: FLATOUT 0x004a5d60
// name: inferred - the script function of this name calls this virtual function
NetworkId GameSpySessionList::GetSessionId()
{
	return NetworkId();
}

// FUNCTION: FLATOUT 0x004a5d70
// name: inferred - the script function of this name calls this virtual function
WideString GameSpySessionList::GetSessionName()
{
	return L"";
}
