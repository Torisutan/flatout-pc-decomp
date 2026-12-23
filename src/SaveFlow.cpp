// The steps of loading and saving that the save menu runs through, one step for each call of UpdateSaveFlow.
// File name: inferred (functions 0x444240..0x4455a0 in address order, called by 0x4441b0).
#include <string.h>
#include "Application.h"
#include "Controller.h"
#include "Game.h"
#include "SaveScript.h"
#include "Settings.h"

enum
{
	SAVE_MESSAGE_TIME = 1000	// name: inferred - milliseconds, 0x444620 and 0x444c10 wait so long after formatting
};

// name: inferred - options part of a saved game
void __stdcall DecodeOptions(HighScores *destination, const unsigned char *source);	// 0x00446840
void __stdcall EncodeOptions(HighScores *source, unsigned char *destination);	// 0x00446890

// FUNCTION: FLATOUT 0x00444240
// name: inferred - asks the device for its state, 0 while it is still working
int Game::UpdateDeviceStatus()
{
	int ready = 0;
	if (!m_unk2C7C)
	{
		g_saveDevice->Refresh();
		m_unk2C7C = 1;
	}
	else if (g_saveDevice->IsIdle())
	{
		m_unk2C7C = 0;
		ready = 1;
		switch (g_saveDevice->m_state)
		{
		case SAVE_DEVICE_OK:
		case SAVE_DEVICE_NOT_ENOUGH_SPACE:
			m_saveFlowDeviceStatus = SAVEFLOW_DEVICESTATUS_OK;
			break;
		case SAVE_DEVICE_CHANGED:
			m_saveGameInfoValid = 0;
			m_saveFlowDeviceStatus = SAVEFLOW_DEVICESTATUS_CHANGED;
			break;
		case SAVE_DEVICE_UNFORMATTED:
			m_saveGameInfoValid = 0;
			m_saveFlowDeviceStatus = SAVEFLOW_DEVICESTATUS_UNFORMATTED;
			break;
		case SAVE_DEVICE_NOT_AVAILABLE:
			m_saveFlowDeviceStatus = SAVEFLOW_DEVICESTATUS_NOTAVAILABLE;
			m_saveGameInfoValid = 0;
			break;
		default:
			m_saveFlowDeviceStatus = SAVEFLOW_DEVICESTATUS_NOTAVAILABLE;
			break;
		}
	}
	return ready;
}

// FUNCTION: FLATOUT 0x004442f0
// name: inferred - a changed device counts as a good one from now on, its saved games have to be read again
void Game::ClearDeviceChanged()
{
	if (m_saveFlowDeviceStatus == SAVEFLOW_DEVICESTATUS_CHANGED)
	{
		m_saveFlowDeviceStatus = SAVEFLOW_DEVICESTATUS_OK;
		m_saveGameInfoValid = 0;
		m_unk2954 = 0;
	}
}

// FUNCTION: FLATOUT 0x00444310
// name: inferred - does the same as the script function "SavePlayerProfile"
void Game::StartSavePlayerProfile(int slot)
{
	if (m_saveFlowState != SAVEFLOW_SAVEPLAYERPROFILE && m_saveFlowState != SAVEFLOW_LOADPLAYERPROFILE)
	{
		m_unk2C90 = 0;
		m_unk2950 = 0;
		m_saveFlowSlot = slot;
		m_saveFlowState = SAVEFLOW_SAVEPLAYERPROFILE;
		m_saveFlowStep = 10;
		m_unk2938 = 0;
	}
}

// FUNCTION: FLATOUT 0x00444350
// name: inferred - sets the state in which 0x4441b0 calls AdvanceLoadOptions
void Game::StartLoadOptions(int afterProfile)
{
	m_unk2C90 = 0;
	m_unk2930 = afterProfile;
	m_saveFlowState = 4;
	m_saveFlowStep = 48;
}

// FUNCTION: FLATOUT 0x00444380
// name: inferred - sets the state in which 0x4441b0 calls AdvanceSaveOptions
void Game::StartSaveOptions(int afterProfile)
{
	m_saveFlowStep = 39;
	m_saveFlowState = 5;
	if (m_unk2918)
		m_unk2930 = afterProfile;
}

// FUNCTION: FLATOUT 0x004443b0
// name: inferred - steps of "GetSaveInfo", 0 at the end
int Game::AdvanceGetSaveInfo()
{
	int busy = 1;
	switch (m_saveFlowStep)
	{
	case 0:
		UpdateDeviceStatus();
		m_saveFlowStep = 1;
		break;
	case 1:
		if (UpdateDeviceStatus())
		{
			if (m_saveFlowDeviceStatus == SAVEFLOW_DEVICESTATUS_CHANGED)
			{
				ClearDeviceChanged();
				m_saveFlowStep = 0;
			}
			else
			{
				if (m_saveFlowDeviceStatus == m_unk2C84 && m_saveGameInfoValid)
				{
					m_saveFlowResult = SAVEFLOW_OK;
					busy = 0;
				}
				else
				{
					ReadSaveGameInfo();
					m_saveFlowResult = SAVEFLOW_OK;
					busy = 0;
				}
			}
		}
		break;
	default:
		__debugbreak();	// evidence: int 3 at 0x4443c9
		break;
	}
	return busy;
}

// FUNCTION: FLATOUT 0x00444450
// name: inferred - steps of "LoadPlayerProfile", goes on with the options; 0 at the end
int Game::AdvanceLoadPlayerProfile()
{
	int busy = 1;
	switch (m_saveFlowStep)
	{
	case 2:
		m_saveFile = 0;
		UpdateDeviceStatus();
		m_saveFlowStep = 3;
		break;
	case 3:
		if (UpdateDeviceStatus())
		{
			if (m_saveFlowDeviceStatus == SAVEFLOW_DEVICESTATUS_OK)
			{
				int slot = m_saveFlowSlot;
				if (g_saveDevice->SaveExists(1, slot))
				{
					m_saveFile = g_saveDevice->Load(1, slot);
					if (!m_saveFile)
					{
						m_unk2938 = g_saveDevice->m_lastError;
						m_saveFlowStep = 7;
					}
					else
					{
						m_unk293C = g_application->m_timer.m_time;
						m_saveFlowStep = 4;
					}
				}
				else
					m_saveFlowStep = 7;
			}
			else
				m_saveFlowStep = 8;
		}
		break;
	case 4:
		m_saveFlowStep = 5;
		break;
	case 5:
		if (g_saveDevice->IsIdle())
		{
			m_unk2938 = g_saveDevice->m_lastError;
			if (!m_unk2938)
			{
				unsigned char *data = m_saveFile->m_data;
				int size = m_profile.Load(data);
				memcpy(&m_highScores.m_career, data + size, sizeof(m_highScores.m_career));
				m_lastSaveSlot = m_saveFile->m_slot;
				m_profile.m_data.m_autosaveSlot = m_lastSaveSlot;
				m_profile.m_data.m_autosaveEnabled = 1;
				m_saveFile->Close();
				m_saveFile = 0;
				m_saveFlowResult = SAVEFLOW_OK;
				m_saveFlowStep = 6;
				m_unk293C = g_application->m_timer.m_time;
				StartLoadOptions(1);
			}
			else
				m_saveFlowStep = 7;
		}
		break;
	case 6:
		busy = 0;
		break;
	case 7:
	case 8:
	case 9:
		m_saveGameInfoValid = 0;
		m_saveFlowResult = SAVEFLOW_USER_BACK;
		busy = 0;
		break;
	default:
		__debugbreak();	// evidence: int 3 at 0x4445f6
		break;
	}
	return busy;
}

// FUNCTION: FLATOUT 0x00444620
// name: inferred - steps of "SavePlayerProfile", goes on with the options; 0 at the end
int Game::AdvanceSavePlayerProfile()
{
	int busy = 1;
	switch (m_saveFlowStep)
	{
	case 10:
		m_saveFile = 0;
		UpdateDeviceStatus();
		m_saveFlowStep = 11;
		break;
	case 11:
		if (UpdateDeviceStatus())
		{
			m_unk293C = g_application->m_timer.m_time;
			m_saveFlowStep = 12;
		}
		break;
	case 12:
		if (m_saveFlowDeviceStatus == SAVEFLOW_DEVICESTATUS_OK && !m_unk2954)
		{
			if (m_saveFlowSlot == -1)
			{
				if (!g_saveDevice->GetNumFreeSlots(1) && !m_profile.m_data.m_autosaveEnabled)
				{
					m_saveFlowResult = SAVEFLOW_OK;
					return 0;
				}
				m_profile.m_data.m_autosaveEnabled = 1;
				m_saveFile = g_saveDevice->SaveNew(1, m_profile.m_data.m_name);
			}
			else if (!m_saveGameInfo[m_saveFlowSlot].m_unk50 && !m_unk2950)
				m_saveFlowStep = 23;
			else
				m_saveFile = g_saveDevice->Save(1, m_saveFlowSlot, m_profile.m_data.m_name);
			m_saveFlowStep = m_saveFile ? 13 : 16;
		}
		else if (m_saveFlowDeviceStatus == SAVEFLOW_DEVICESTATUS_NOTAVAILABLE && !m_profile.m_data.m_autosaveEnabled)
		{
			m_saveFlowResult = SAVEFLOW_OK;
			busy = 0;
		}
		else
		{
			if (m_unk2954 && m_saveFlowDeviceStatus == SAVEFLOW_DEVICESTATUS_OK)
				m_saveFlowDeviceStatus = SAVEFLOW_DEVICESTATUS_CHANGED;
			m_saveFlowStep = 17;
		}
		break;
	case 13:
		if (g_saveDevice->IsIdle())
		{
			m_unk2938 = g_saveDevice->m_lastError;
			if (!m_unk2938)
			{
				unsigned char *data = m_saveFile->m_data;
				m_lastSaveSlot = m_saveFile->m_slot;
				m_profile.m_data.m_autosaveSlot = m_lastSaveSlot;
				m_profile.m_data.m_autosaveEnabled = 1;
				int size = m_profile.Save(data);
				memcpy(data + size, &m_highScores.m_career, sizeof(m_highScores.m_career));
				m_saveFile->Write();
				m_unk293C = g_application->m_timer.m_time;
				m_saveFlowStep = 14;
			}
			else
				m_saveFlowStep = 16;
		}
		break;
	case 14:
		if (g_saveDevice->IsIdle())
		{
			m_unk2938 = g_saveDevice->m_lastError;
			if (!m_unk2938)
			{
				m_saveFile->Close();
				m_saveFile = 0;
				m_unk293C = g_application->m_timer.m_time;
				m_saveFlowStep = 15;
				m_saveGameInfoValid = 0;
				m_saveFlowResult = SAVEFLOW_OK;
				m_unk2918 = 1;
				StartSaveOptions(1);
			}
			else
				m_saveFlowStep = 16;
		}
		break;
	case 15:
		m_saveGameInfoValid = 0;
		busy = 0;
		break;
	case 16:
		m_saveGameInfoValid = 0;
		m_saveFlowResult = SAVEFLOW_OK;
		busy = 0;
		break;
	case 17:
		switch (m_saveFlowDeviceStatus)
		{
		case SAVEFLOW_DEVICESTATUS_OK:
			m_saveFlowStep = 10;
			break;
		case SAVEFLOW_DEVICESTATUS_UNFORMATTED:
			if (g_controllerManager->IsActionPressed(2))
				m_saveFlowStep = 18;
			else if (g_controllerManager->IsActionPressed(8))
				m_saveFlowStep = 10;
			else if (g_controllerManager->IsActionPressed(3))
			{
				m_saveFlowResult = SAVEFLOW_OK;
				busy = 0;
			}
			break;
		case SAVEFLOW_DEVICESTATUS_NOTAVAILABLE:
			if (g_controllerManager->IsActionPressed(9))
			{
				m_profile.m_data.m_autosaveEnabled = 0;
				m_saveFlowResult = SAVEFLOW_OK;
				busy = 0;
			}
			else if (g_controllerManager->IsActionPressed(8))
				m_saveFlowStep = 10;
			break;
		case SAVEFLOW_DEVICESTATUS_CHANGED:
			if (g_controllerManager->IsActionPressed(8))
			{
				m_unk2950 = 1;
				ClearDeviceChanged();
				m_saveFlowStep = 10;
			}
			else if (g_controllerManager->IsActionPressed(9))
			{
				m_unk2954 = 1;
				m_saveFlowResult = SAVEFLOW_OK;
				busy = 0;
			}
			break;
		case SAVEFLOW_DEVICESTATUS_NOTENOUGHSPACE:
			m_saveFlowResult = SAVEFLOW_USER_BACK;
			busy = 0;
			break;
		}
		break;
	case 18:
		UpdateDeviceStatus();
		m_saveFlowStep = 19;
		break;
	case 19:
		if (UpdateDeviceStatus())
		{
			if (m_saveFlowDeviceStatus == SAVEFLOW_DEVICESTATUS_UNFORMATTED)
			{
				g_saveDevice->Format();
				m_saveFlowStep = 20;
			}
			else
				m_saveFlowStep = 10;
		}
		break;
	case 20:
		if (g_saveDevice->IsIdle())
		{
			m_unk2938 = g_saveDevice->m_lastError;
			if (!m_unk2938)
			{
				m_unk293C = g_application->m_timer.m_time;
				m_saveFlowStep = 21;
			}
			else
				m_saveFlowStep = 22;
		}
		break;
	case 21:
		if (g_application->m_timer.m_time > m_unk293C + SAVE_MESSAGE_TIME)
		{
			m_saveGameInfoValid = 0;
			m_saveFlowStep = 10;
		}
		break;
	case 22:
		if (g_controllerManager->IsActionPressed(9))
		{
			m_saveFlowStep = 10;
			m_saveGameInfoValid = 0;
		}
		break;
	case 23:
		m_saveGameInfo[m_saveFlowSlot].m_unk50 = 1;
		m_unk2950 = 1;
		m_saveFlowStep = 12;
		break;
	default:
		__debugbreak();	// evidence: int 3 at 0x444a50
		break;
	}
	return busy;
}

// FUNCTION: FLATOUT 0x00444c10
// name: inferred - steps of looking at the device before the first saved game, offers to format it; 0 at the end
int Game::AdvanceCheckSaveDevice()
{
	int busy = 1;
	switch (m_saveFlowStep)
	{
	case 24:
		if (!m_unk2944 || g_controllerManager->IsActionPressed(8))
			m_saveFlowStep = 25;
		break;
	case 25:
		UpdateDeviceStatus();
		m_saveFlowStep = 26;
		break;
	case 26:
		if (UpdateDeviceStatus())
		{
			m_unk293C = g_application->m_timer.m_time;
			m_saveFlowStep = m_unk2944 ? 28 : 27;
		}
		break;
	case 28:
		m_saveFlowStep = 27;
		break;
	case 27:
		if (m_saveFlowDeviceStatus == SAVEFLOW_DEVICESTATUS_OK)
		{
			if (m_unk2948)
				m_unk294C = 0;
			m_profile.m_data.m_autosaveEnabled = 1;
			if (m_unk2944)
			{
				m_unk2944 = 0;
				m_saveFlowStep = 35;
			}
			else
			{
				m_saveFlowResult = SAVEFLOW_OK;
				m_unk2944 = 0;
				busy = 0;
			}
		}
		else
			m_saveFlowStep = 29;
		break;
	case 38:
		if (g_controllerManager->IsActionPressed(9))
		{
			m_unk2944 = 0;
			m_saveFlowResult = SAVEFLOW_USER_BACK;
			busy = 0;
		}
		break;
	case 37:
		m_unk2944 = 0;
		m_saveFlowResult = SAVEFLOW_USER_BACK;
		busy = 0;
		break;
	case 29:
		switch (m_saveFlowDeviceStatus)
		{
		case SAVEFLOW_DEVICESTATUS_OK:
			m_saveFlowResult = SAVEFLOW_OK;
			m_unk2944 = 0;
			busy = 0;
			break;
		case SAVEFLOW_DEVICESTATUS_CHANGED:
			ClearDeviceChanged();
			m_saveFlowStep = 25;
			break;
		case SAVEFLOW_DEVICESTATUS_NOTAVAILABLE:
			if (!m_profile.m_data.m_autosaveEnabled && !m_unk2944)
			{
				m_saveFlowResult = SAVEFLOW_OK;
				busy = 0;
			}
			else if (g_controllerManager->IsActionPressed(9))
			{
				m_profile.m_data.m_autosaveEnabled = 0;
				m_saveFlowResult = SAVEFLOW_OK;
				m_unk2944 = 0;
				busy = 0;
			}
			else if (g_controllerManager->IsActionPressed(8))
				m_saveFlowStep = 25;
			break;
		case SAVEFLOW_DEVICESTATUS_NOTENOUGHSPACE:
			m_unk294C = g_saveDevice->m_info.m_unk10 + g_saveDevice->m_info.m_unkC;
			break;
		case SAVEFLOW_DEVICESTATUS_UNFORMATTED:
			if (m_unk2944)
			{
				if (g_controllerManager->IsActionPressed(2))
				{
					m_saveFlowStep = 30;
					break;
				}
				if (g_controllerManager->IsActionPressed(8))
				{
					m_saveFlowStep = 25;
					break;
				}
				if (!g_controllerManager->IsActionPressed(3))
					break;
			}
			m_saveFlowResult = SAVEFLOW_OK;
			busy = 0;
			break;
		default:
			m_saveFlowResult = SAVEFLOW_OK;
			busy = 0;
			break;
		}
		break;
	case 30:
		UpdateDeviceStatus();
		m_saveFlowStep = 31;
		break;
	case 31:
		if (UpdateDeviceStatus())
		{
			if (m_saveFlowDeviceStatus == SAVEFLOW_DEVICESTATUS_UNFORMATTED)
			{
				g_saveDevice->Format();
				m_saveFlowStep = 32;
			}
			else
				m_saveFlowStep = 25;
		}
		break;
	case 32:
		if (g_saveDevice->IsIdle())
		{
			m_unk2938 = g_saveDevice->m_lastError;
			if (!m_unk2938)
			{
				m_unk293C = g_application->m_timer.m_time;
				m_saveFlowStep = 33;
			}
			else
				m_saveFlowStep = 34;
		}
		break;
	case 33:
		if (g_application->m_timer.m_time > m_unk293C + SAVE_MESSAGE_TIME)
			m_saveFlowStep = 36;
		break;
	case 34:
		if (g_controllerManager->IsActionPressed(9))
			m_saveFlowStep = 25;
		break;
	case 35:
	case 36:
		m_unk2944 = 0;
		m_saveFlowResult = SAVEFLOW_OK;
		busy = 0;
		break;
	default:
		__debugbreak();	// evidence: int 3 at 0x444f56
		break;
	}
	return busy;
}

// FUNCTION: FLATOUT 0x00444fb0
// name: inferred - steps of loading the options, alone or after a player's data; 0 at the end
int Game::AdvanceLoadOptions()
{
	int busy = 1;
	bool finished = false;
	SaveInfo info;
	g_settings.Load("SaveGame/options.cfg");
	switch (m_saveFlowStep)
	{
	case 48:
		if (g_saveDevice->SaveExists(0, 0))
		{
			if (!m_unk2930)
				UpdateDeviceStatus();
			m_saveFlowStep = 49;
		}
		else
		{
			m_saveFlowResult = SAVEFLOW_OK;
			finished = true;
		}
		break;
	case 49:
		if (m_unk2930 || UpdateDeviceStatus())
		{
			if (!m_unk2930)
			{
				if (m_saveFlowDeviceStatus == SAVEFLOW_DEVICESTATUS_OK)
				{
					g_saveDevice->GetSaveInfo(0, 0, &info);
					if (!info.m_used)
						m_saveFlowStep = 54;
					else
					{
						m_saveFile = g_saveDevice->Load(0, 0);
						if (m_saveFile)
						{
							m_unk293C = g_application->m_timer.m_time;
							m_saveFlowStep = 50;
						}
						else
							m_saveFlowStep = 53;
					}
				}
				else
					m_saveFlowStep = 53;
			}
			else
			{
				g_saveDevice->GetSaveInfo(0, 0, &info);
				if (!info.m_used)
					m_saveFlowStep = 54;
				else
				{
					m_saveFile = g_saveDevice->Load(0, 0);
					if (m_saveFile)
						m_saveFlowStep = 51;
					else
					{
						m_saveFlowResult = SAVEFLOW_OK;
						m_saveFlowState = SAVEFLOW_LOADPLAYERPROFILE;
						m_saveFlowStep = 7;
					}
				}
			}
		}
		break;
	case 50:
		m_saveFlowStep = 51;
		break;
	case 51:
		if (g_saveDevice->IsIdle())
		{
			if (m_unk2930)
				m_unk2918 = 1;
			if (!g_saveDevice->m_lastError)
			{
				DecodeOptions(&m_highScores, m_saveFile->m_data);
				m_saveFile->Close();
				m_saveFile = 0;
				if (m_unk2930)
					finished = true;
				else
				{
					m_unk293C = g_application->m_timer.m_time;
					m_saveFlowStep = 52;
				}
			}
			else if (m_unk2930)
			{
				m_saveFlowResult = SAVEFLOW_OK;
				m_saveFlowState = SAVEFLOW_LOADPLAYERPROFILE;
				m_saveFlowStep = 7;
			}
			else
				m_saveFlowStep = 53;
		}
		break;
	case 52:
		m_saveFlowResult = SAVEFLOW_OK;
		finished = true;
		break;
	case 53:
		m_saveGameInfoValid = 0;
		finished = true;
		break;
	case 54:
		m_unk2C90 = 1;
		m_unk2C94 = 4;
		m_unk2C98 = 48;
		StartSaveOptions(0);
		break;
	default:
		__debugbreak();	// evidence: int 3 at 0x445235
		break;
	}
	if (finished)
	{
		busy = 0;
		m_saveFlowResult = SAVEFLOW_OK;
		if (m_unk2930)
		{
			m_saveFlowState = SAVEFLOW_LOADPLAYERPROFILE;
			m_saveFlowStep = 6;
			m_unk293C = g_application->m_timer.m_time;
			busy = 1;
		}
	}
	return busy;
}

// FUNCTION: FLATOUT 0x00445260
// name: inferred - steps of saving the options, alone or after a player's data; 0 at the end
int Game::AdvanceSaveOptions()
{
	int busy = 1;
	bool finished = false;
	SaveInfo info;
	g_settings.Save("SaveGame/options.cfg");
	switch (m_saveFlowStep)
	{
	case 39:
		if (!m_unk2930)
			UpdateDeviceStatus();
		m_saveFlowStep = 40;
		break;
	case 40:
		if (m_unk2930 || UpdateDeviceStatus())
		{
			if (m_saveFlowDeviceStatus == SAVEFLOW_DEVICESTATUS_OK)
			{
				g_saveDevice->GetSaveInfo(0, 0, &info);
				if (g_saveDevice->SaveExists(0, 0) && (!g_saveDevice->SaveExists(0, 0) || !info.m_used) && !m_unk2950 && !m_unk2C90)
					m_saveFlowStep = 46;
				else
				{
					m_saveFile = g_saveDevice->Save(0, 0, L"Options");
					if (m_saveFile)
						m_saveFlowStep = 41;
					else if (m_unk2930)
					{
						m_saveFlowState = SAVEFLOW_SAVEPLAYERPROFILE;
						m_saveFlowStep = 16;
					}
					else
						m_saveFlowStep = 45;
				}
			}
			else if (m_unk2930)
			{
				m_saveFlowState = SAVEFLOW_SAVEPLAYERPROFILE;
				m_saveFlowStep = 17;
			}
			else
				m_saveFlowStep = 45;
		}
		break;
	case 41:
		if (g_saveDevice->IsIdle())
		{
			if (!g_saveDevice->m_lastError)
			{
				EncodeOptions(&m_highScores, m_saveFile->m_data);
				m_saveFile->Write();
				m_unk293C = g_application->m_timer.m_time;
				m_saveFlowStep = 42;
			}
			else
			{
				m_saveFlowResult = SAVEFLOW_ERROR;
				finished = true;
			}
		}
		break;
	case 42:
		m_saveFlowStep = 43;
		break;
	case 43:
		if (g_saveDevice->IsIdle())
		{
			if (!g_saveDevice->m_lastError)
			{
				m_saveFile->Close();
				m_saveFile = 0;
				if (m_unk2930)
				{
					m_saveFlowResult = SAVEFLOW_OK;
					finished = true;
				}
				else
				{
					m_unk293C = g_application->m_timer.m_time;
					m_saveFlowStep = 44;
				}
			}
			else
			{
				m_saveFlowResult = SAVEFLOW_ERROR;
				finished = true;
			}
		}
		break;
	case 44:
		if (m_unk2C90)
		{
			m_unk2C90 = 0;
			m_saveFlowState = m_unk2C94;
			m_saveFlowStep = m_unk2C98;
		}
		else
		{
			m_saveFlowResult = SAVEFLOW_OK;
			finished = true;
		}
		break;
	case 45:
		m_saveFlowResult = SAVEFLOW_ERROR;
		finished = true;
		break;
	case 46:
		m_unk2950 = 1;
		m_saveFlowStep = 39;
		break;
	default:
		__debugbreak();	// evidence: int 3 at 0x445558
		break;
	}
	if (finished)
	{
		busy = 0;
		if (m_unk2930)
		{
			busy = 1;
			m_unk293C = g_application->m_timer.m_time;
			m_saveFlowState = SAVEFLOW_SAVEPLAYERPROFILE;
			m_saveFlowStep = m_saveFlowResult == SAVEFLOW_ERROR ? 16 : 15;
		}
		else
			m_saveFlowResult = SAVEFLOW_OK;
	}
	return busy;
}

// FUNCTION: FLATOUT 0x004455a0
// name: inferred - reads what the save menu shows about each saved game, an empty slot is put behind the last one
void Game::ReadSaveGameInfo()
{
	memset(m_saveGameInfo, 0, sizeof(m_saveGameInfo));
	int count = 0;
	for (int slot = 0; slot < 7; slot++)
	{
		if (m_saveFlowDeviceStatus == SAVEFLOW_DEVICESTATUS_OK)
		{
			SaveInfo info;
			if (g_saveDevice->GetSaveInfo(1, slot, &info))
			{
				SaveGameInfo &game = m_saveGameInfo[count];
				game.m_unk4 = info.m_unk4;
				wcscpy(game.m_name, info.m_name);
				game.m_unk0 = 1;
				game.m_unk50 = info.m_used;
				game.m_slot = slot;
				if (info.m_used)
				{
					SaveFile *file = g_saveDevice->Load(1, slot);
					while (!g_saveDevice->IsIdle())
						;
					if (file && !g_saveDevice->m_lastError)
					{
						const PlayerProfileData *data = (const PlayerProfileData *)file->m_data;
						game.m_money = data->m_money;
						game.m_car = data->m_carType;
						game.m_difficulty = data->m_easyDifficulty;
						game.m_careerCarSelected = data->m_careerModeCarSelected;
						int racesCompleted = 0;
						for (int level = 0; level < 50; level++)
						{
							if (data->m_levelCompleted[level >> 3] >> (level & 7) & 1)
								racesCompleted++;
						}
						game.m_racesCompleted = racesCompleted;
						file->Close();
					}
				}
				count++;
			}
		}
	}
	if (count < 7)
	{
		memset(&m_saveGameInfo[count], 0, sizeof(m_saveGameInfo[count]));
		m_saveGameInfo[count].m_unk0 = 1;
		m_saveGameInfo[count].m_unk50 = 1;
		m_saveGameInfo[count].m_slot = -1;
	}
	m_saveGameInfoValid = 1;
}
