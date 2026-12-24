// Reading and writing of saved games.
// File name: inferred (functions 0x443d90..0x4441b0 in address order).
#include <string.h>
#include "Game.h"
#include "SaveScript.h"

SaveDevice *g_saveDevice;

// FUNCTION: FLATOUT 0x00443d90
// name: inferred - ends the running request when the device is idle; the states without a name in the scripts are numbers
int Game::UpdateSaveState()
{
	int state = m_saveState;
	if (state == SAVESTATE_NONE)
		return SAVESTATE_NONE;
	int idle = g_saveDevice->IsIdle();
	if (idle)
	{
		if (g_saveDevice->m_lastError == 0)
		{
			switch (state)
			{
			case SAVESTATE_LOADPLAYER:
				m_saveState = 2;
				FinishReadPlayerData();
				m_saveState = SAVESTATE_LOADFINISHED;
				break;
			case SAVESTATE_SAVEPLAYER:
				m_saveState = 5;
				FinishWritePlayerData();
				break;
			case SAVESTATE_FORMAT:
				m_saveState = SAVESTATE_FORMATFINISHED;
				g_saveDevice->Refresh();
				while (!g_saveDevice->IsIdle())
					;
				break;
			case 13:
				m_saveState = 14;
				FinishReadSystemData();
				m_saveState = SAVESTATE_LOADFINISHED;
				break;
			case 10:
				m_saveState = SAVESTATE_SAVEFINISHED;
				m_saveFile->Close();
				m_saveFile = 0;
				break;
			}
		}
		else
		{
			switch (state)
			{
			case SAVESTATE_LOADPLAYER:
			case 13:
				m_saveState = SAVESTATE_LOADERROR;
				m_saveFile->Close();
				m_saveFile = 0;
				break;
			case SAVESTATE_SAVEPLAYER:
			case 10:
				m_saveState = SAVESTATE_SAVEERROR;
				m_saveFile->Close();
				m_saveFile = 0;
				break;
			case SAVESTATE_FORMAT:
				m_saveState = SAVESTATE_FORMATERROR;
				break;
			}
		}
	}
	return m_saveState;
}

// FUNCTION: FLATOUT 0x00443f10
// name: inferred - starts to read the options, returns the error of the device
int Game::ReadSystemData()
{
	g_saveDevice->Refresh();
	while (!g_saveDevice->IsIdle())
		;
	SaveFile *file = g_saveDevice->Load(0, 0);
	int error = g_saveDevice->m_lastError;
	if (file && !error)
	{
		m_saveFile = file;
		m_saveState = 13;
	}
	return error;
}

// FUNCTION: FLATOUT 0x00443f60
// name: inferred - the options have been read
void Game::FinishReadSystemData()
{
	m_highScores.ReadArcade(m_saveFile->m_data);
	m_saveFile->Close();
	m_saveFile = 0;
}

// FUNCTION: FLATOUT 0x00443fc0
// name: inferred - starts to write the saved game "Options", returns the error of the device
int Game::WriteSystemData()
{
	g_saveDevice->Refresh();
	while (!g_saveDevice->IsIdle())
		;
	SaveFile *file = g_saveDevice->Save(0, 0, L"Options");
	while (!g_saveDevice->IsIdle())
		;
	int error = g_saveDevice->m_lastError;
	if (file && !error)
	{
		m_highScores.WriteArcade(file->m_data);
		file->Write();
		m_saveFile = file;
		m_saveState = 10;
	}
	return error;
}

// FUNCTION: FLATOUT 0x00444040
// name: inferred - takes over a player's data; the first part is 4 bytes shorter in files older than version 0x12
void Game::FinishReadPlayerData()
{
	unsigned char *data = m_saveFile->m_data;
	int size = m_profile.Load(data);
	memcpy(&m_highScores.m_career, data + size, sizeof(m_highScores.m_career));
	m_lastSaveSlot = m_saveFile->m_slot;
	m_profile.m_data.m_autosaveSlot = m_lastSaveSlot;
	m_profile.m_data.m_autosaveEnabled = 1;
	m_saveFile->Close();
	m_saveFile = 0;
}

// FUNCTION: FLATOUT 0x004440b0
// name: inferred - starts to write a player's data, slot -1 makes a new saved game; returns the error of the device
int Game::WritePlayerData(int slot)
{
	SaveFile *file;
	g_saveDevice->Refresh();
	while (!g_saveDevice->IsIdle())
		;
	if (slot == -1)
		file = g_saveDevice->SaveNew(1, m_profile.m_data.m_name);
	else
		file = g_saveDevice->Save(1, slot, m_profile.m_data.m_name);
	while (!g_saveDevice->IsIdle())
		;
	int error = g_saveDevice->m_lastError;
	if (file && !error)
	{
		unsigned char *data = file->m_data;
		int size = m_profile.Save(data);
		memcpy(data + size, &m_highScores.m_career, sizeof(m_highScores.m_career));
		file->Write();
		while (!g_saveDevice->IsIdle())
			;
		m_saveFile = file;
		m_saveState = SAVESTATE_SAVEPLAYER;
	}
	else
		m_saveState = SAVESTATE_SAVEPLAYERERROR;
	return error;
}

// FUNCTION: FLATOUT 0x00444190
// name: inferred - remembers the slot and goes on with the options
int Game::FinishWritePlayerData()
{
	m_lastSaveSlot = m_saveFile->m_slot;
	m_saveFile->Close();
	m_saveFile = 0;
	return WriteSystemData();
}

// FUNCTION: FLATOUT 0x004441b0
// name: inferred - does the next step for the script function UpdateSaveFlow, 0 when nothing is left to do
int Game::AdvanceSaveFlow()
{
	int busy = 0;
	switch (m_saveFlowState)
	{
	case SAVEFLOW_GETSAVEINFO:
		busy = AdvanceGetSaveInfo();
		if (!busy)
		{
			m_saveFlowState = SAVEFLOW_NONE;
			m_saveFlowResult = SAVEFLOW_OK;
		}
		return busy;
	case SAVEFLOW_LOADPLAYERPROFILE:
		busy = AdvanceLoadPlayerProfile();
		break;
	case SAVEFLOW_SAVEPLAYERPROFILE:
		busy = AdvanceSavePlayerProfile();
		break;
	case 6:
		busy = AdvanceCheckSaveDevice();
		break;
	case 5:
		busy = AdvanceSaveOptions();
		break;
	case 4:
		busy = AdvanceLoadOptions();
		break;
	case SAVEFLOW_NONE:
		return 0;
	default:
		return 0;
	}
	if (!busy)
		m_saveFlowState = SAVEFLOW_NONE;
	return busy;
}
