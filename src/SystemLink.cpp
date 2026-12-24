// Sessions in the local network.
// File name: string - "StartSystemLink" 0x663410 is the script function that creates the objects.
#include "CommandLine.h"
#include "Random.h"
#include "StringStream.h"
#include "SystemLink.h"

// FUNCTION: FLATOUT 0x0048b920
// name: inferred - the script function of this name calls this virtual function
bool SystemLinkSession::CreateSession()
{
	Session::CreateSession();
	g_network->m_unkF = true;

	SessionInfo info = m_info;
	info.m_sessionId = NetworkId(GetRandom());
	if (m_useNewSessionId && g_commandLine)
	{
		int option = g_commandLine->Find("-oldsessionid");
		if (option != -1)
			info.m_oldSessionId = FromString<unsigned __int64>(g_commandLine->m_values[option]);
	}
	else
	{
		info.m_oldSessionId = 0;
	}
	SetSessionInfo(info);
	m_progress = SESSION_SUCCESS;
	return true;
}

// FUNCTION: FLATOUT 0x0048bb10
// name: inferred - the script function of this name calls this virtual function
void SystemLinkSession::DeleteSession()
{
	m_isHost = false;
	m_unk9 = false;
	g_network->m_unkF = false;
	m_progress = SESSION_IDLE;
}

// FUNCTION: FLATOUT 0x004910b0
// name: inferred - the script function of this name calls this virtual function
Session *SystemLinkSession::Reset()
{
	delete g_session;
	g_session = NULL;
	new (g_sessionMemory) SystemLinkSession;
	return g_session;
}

// FUNCTION: FLATOUT 0x0049c830
// name: inferred - constructor
SystemLinkSessionList::SystemLinkSessionList()
{
	g_network->m_searchCompletedObject = this;
	g_network->m_sessionFoundObject = this;
	g_network->m_searchCompleted = OnSearchCompleted;
	g_network->m_sessionFound = OnSessionFound;
	m_refreshCompleted = true;
}

// INSTANCE: FLATOUT 0x0049c880 ??_GSystemLinkSessionList@@UAEPAXI@Z
// FUNCTION: FLATOUT 0x0049c890
// name: inferred - destructor
SystemLinkSessionList::~SystemLinkSessionList()
{
	g_network->m_searchCompleted = NULL;
	g_network->m_searchCompletedObject = NULL;
	g_network->m_sessionFound = NULL;
	g_network->m_sessionFoundObject = NULL;
}

// FUNCTION: FLATOUT 0x0049c900
// name: inferred - the script function of this name calls this virtual function
NetId SystemLinkSessionList::GetNetId()
{
	return m_sessions[m_sessionNum].m_message.m_info.m_netId;
}

// FUNCTION: FLATOUT 0x0049c930
// name: inferred - the script function of this name calls this virtual function
NetworkId SystemLinkSessionList::GetSessionId()
{
	return NetworkId(m_sessions[m_sessionNum].m_message.m_info.m_sessionId);
}

// FUNCTION: FLATOUT 0x0049c950
// name: inferred - the script function of this name calls this virtual function
WideString SystemLinkSessionList::GetSessionName()
{
	return m_sessions[m_sessionNum].m_message.m_info.m_sessionName;
}

// FUNCTION: FLATOUT 0x0049c990
// name: inferred - the script function of this name calls this virtual function
int SystemLinkSessionList::GetTrackNum()
{
	return m_sessions[m_sessionNum].m_message.m_info.m_stageNr;
}

// FUNCTION: FLATOUT 0x0049c9a0
// name: inferred - the script function of this name calls this virtual function
int SystemLinkSessionList::GetMaxPublicSlots()
{
	return m_sessions[m_sessionNum].m_message.m_info.m_maxPublicSlots;
}

// FUNCTION: FLATOUT 0x0049c9c0
// name: inferred - the script function of this name calls this virtual function
int SystemLinkSessionList::GetPublicFilledSlots()
{
	return m_sessions[m_sessionNum].m_message.m_info.m_filledPublicSlots;
}

// FUNCTION: FLATOUT 0x0049c9e0
// name: inferred - the script function of this name calls this virtual function
int SystemLinkSessionList::GetNumSessions()
{
	return m_sessions.GetCount();
}

// FUNCTION: FLATOUT 0x0049ca00
// name: inferred - the script function of this name calls this virtual function
void SystemLinkSessionList::Refresh()
{
	for (unsigned int i = 0; i < m_sessions.GetCount(); i++)
		m_sessions[i].m_old = true;
	g_network->SearchSessions();
	m_refreshCompleted = false;
}

// FUNCTION: FLATOUT 0x0049ca60
// name: inferred - the script function of this name calls this virtual function
bool SystemLinkSessionList::IsRefreshCompleted()
{
	return m_refreshCompleted;
}

// FUNCTION: FLATOUT 0x0049ca70
// name: inferred - stored in NetworkManager::m_searchCompleted, drops the sessions that did not answer
void SystemLinkSessionList::OnSearchCompleted(void *list)
{
	SystemLinkSessionList *sessionList = (SystemLinkSessionList *)list;
	sessionList->m_refreshCompleted = true;
	SystemLinkSessionEntry *entry = sessionList->m_sessions.m_begin;
	while (entry != sessionList->m_sessions.m_end)
	{
		if (entry->m_old)
			sessionList->m_sessions.Remove(entry);
		else
			entry++;
	}
}

// FUNCTION: FLATOUT 0x0049cac0
// name: inferred - the script function of this name calls this virtual function
SessionInfo SystemLinkSessionList::GetSessionInfo()
{
	return UnpackSessionInfo(m_sessions[m_sessionNum].m_message.m_info);
}

// FUNCTION: FLATOUT 0x0049caf0
// name: inferred - stored in NetworkManager::m_sessionFound
void SystemLinkSessionList::OnSessionFound(void *list, const SessionInfoMessage *message)
{
	SystemLinkSessionList *sessionList = (SystemLinkSessionList *)list;
	NetworkId sessionId(message->m_info.m_sessionId);
	int index = sessionList->FindSession(sessionId);
	SystemLinkSessionEntry entry;
	entry.m_message = *message;
	entry.m_old = false;
	if (index == -1)
		sessionList->m_sessions.Add(entry);
	else
		sessionList->m_sessions[index] = entry;
}

// FUNCTION: FLATOUT 0x0049cb80
// name: inferred - index of the session with this id, -1 if there is none
int SystemLinkSessionList::FindSession(const NetworkId &sessionId)
{
	for (unsigned int i = 0; i < m_sessions.GetCount(); i++)
	{
		if (memcmp(&sessionId, &m_sessions[i].m_message.m_info.m_sessionId, sizeof(NetworkId)) == 0)
			return i;
	}
	return -1;
}
