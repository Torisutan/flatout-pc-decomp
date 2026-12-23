// Results of the drivers while a race, derby or stunt event is running.
// File name: inferred (functions 0x453c60..0x456d50 in address order).
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <wchar.h>
#include "Car.h"
#include "FontManager.h"
#include "Game.h"
#include "HighScores.h"
#include "IngameMenu.h"
#include "Material.h"
#include "Phrases.h"
#include "Race.h"
#include "RenderDevice.h"
#include "Texture.h"
#include "Track.h"
#include "NetworkScoring.h"

float g_smashMoney[10];
float g_smashNitro[10];
int g_smashObjects[10];
ScoringManager *g_scoringManager;

// FUNCTION: FLATOUT 0x00453c80
// name: inferred - returns the member
bool LocalDriverResult::IsFinished()
{
	return m_finished;
}

// FUNCTION: FLATOUT 0x00453c90
// name: inferred - returns the member
bool LocalDriverResult::IsOut()
{
	return m_out;
}

// FUNCTION: FLATOUT 0x00453ca0
// name: inferred - returns the member
int LocalDriverResult::GetEndTime()
{
	return m_endTime;
}

// FUNCTION: FLATOUT 0x00453cb0
// name: inferred - returns the member
float LocalDriverResult::GetDistance()
{
	return m_distance;
}

// FUNCTION: FLATOUT 0x00453cc0
// name: inferred - returns the member
int LocalDriverResult::GetNumLaps()
{
	return m_numLaps;
}

static int __cdecl CompareResults(const void *first, const void *second);

// FUNCTION: FLATOUT 0x00453cd0
// name: inferred - true when this result comes first
bool LocalDriverResult::IsBetterThan(DriverResult *other)
{
	LocalDriverResult *a = this;
	LocalDriverResult *b = (LocalDriverResult *)other;
	return CompareResults(&a, &b) == -1;
}

// FUNCTION: FLATOUT 0x00453d00
// name: inferred - true when the results are equal
bool LocalDriverResult::IsEqualTo(DriverResult *other)
{
	LocalDriverResult *a = this;
	LocalDriverResult *b = (LocalDriverResult *)other;
	return CompareResults(&a, &b) == 0;
}

// FUNCTION: FLATOUT 0x00453d50
// name: inferred - returns the member
DriverResult **LocalScoring::GetResults()
{
	return (DriverResult **)m_results;
}

// FUNCTION: FLATOUT 0x00453d60
// name: inferred - back to the start, the points of earlier rounds stay
void LocalDriverResult::Reset()
{
	m_unk24 = 1e9f;
	m_unk28 = 1e9f;
	m_position = m_index + 1;
	m_finished = false;
	m_out = false;
	m_unk1C = 0;
	m_unk20 = 0;
	m_section = 0;
	m_time = 0;
	m_endTime = INT_MAX;
	m_numLaps = 0;
	m_numLapTimes = 0;
	m_unkC = 0;
	m_unk10 = 0;
	m_unk14 = INT_MAX;
	m_lapDistance = 0.0f;
	m_distance = 0.0f;
	m_unk64 = 0;
	if (g_scoringManager->m_scoring->m_takeTurns && m_round != -1 && g_scoringManager->m_scoring->GetCurrentRound() != -1)
	{
		m_unk44 += m_unk38[m_round];
		m_unk48 += m_unk4C[m_round];
	}
	else
	{
		int i;
		m_unk44 = 0;
		m_unk48 = 0;
		for (i = 0; i < 10; i++)
			m_lapTimes[i] = INT_MAX;
		for (i = 0; i < 3; i++)
		{
			m_unk38[i] = 0;
			m_unk4C[i] = 0;
		}
	}
	m_round = g_scoringManager->m_scoring->GetCurrentRound();
}

// FUNCTION: FLATOUT 0x00453e50
// name: inferred - comparison for qsort, -1 when the first result is better
static int __cdecl CompareResults(const void *first, const void *second)
{
	const LocalDriverResult *a = *(const LocalDriverResult *const *)first;
	const LocalDriverResult *b = *(const LocalDriverResult *const *)second;
	int result = 0;
	if (g_game->m_eventType != EVENTTYPE_STUNT && g_game->m_eventType != EVENTTYPE_DERBY)
	{
		if (a->m_finished != b->m_finished)
			result = a->m_finished ? -1 : 1;
		else if (a->m_finished)
		{
			if (a->m_endTime < b->m_endTime)
				result = -1;
			else if (a->m_endTime > b->m_endTime)
				result = 1;
			else
				result = a->m_index < b->m_index ? -1 : 1;
		}
		else if (a->m_numLaps > b->m_numLaps)
			result = -1;
		else if (a->m_numLaps < b->m_numLaps)
			result = 1;
		else if (a->m_lapDistance > b->m_lapDistance)
			result = -1;
		else if (a->m_lapDistance < b->m_lapDistance)
			result = 1;
	}
	if (g_game->m_eventType == EVENTTYPE_STUNT)
	{
		if (g_game->m_subEventType == SUBEVENTTYPE_STUNT_HIGHJUMP || g_game->m_subEventType == SUBEVENTTYPE_STUNT_LONGJUMP)
		{
			if (a->GetUnk38Sum() > b->GetUnk38Sum())
				result = -1;
			else if (a->GetUnk38Sum() < b->GetUnk38Sum())
				result = 1;
			else
				result = a->m_index < b->m_index ? -1 : 1;
		}
		else
		{
			if (a->GetUnk4CSum() > b->GetUnk4CSum())
				result = -1;
			else if (a->GetUnk4CSum() < b->GetUnk4CSum())
				result = 1;
			else
				result = a->m_index < b->m_index ? -1 : 1;
		}
	}
	if (g_game->m_eventType == EVENTTYPE_DERBY)
	{
		if (a->m_out != b->m_out)
			result = b->m_out ? -1 : 1;
		else if (a->m_out)
		{
			if (a->m_endTime > b->m_endTime)
				result = -1;
			else if (a->m_endTime < b->m_endTime)
				result = 1;
			else
				result = a->m_index < b->m_index ? -1 : 1;
		}
		else if (a->m_numLaps > b->m_numLaps)
			result = -1;
		else if (a->m_numLaps < b->m_numLaps)
			result = 1;
		else if (a->m_lapDistance > b->m_lapDistance)
			result = -1;
		else if (a->m_lapDistance < b->m_lapDistance)
			result = 1;
	}
	return result;
}

// FUNCTION: FLATOUT 0x00454000
// name: inferred - checkpoints, laps and distance of a driver, and whether the event is over for them
void LocalDriverResult::Update(Player *player, RaceTrack *track, int time)
{
	if (m_finished || m_out)
		return;
	time -= time % 10;
	bool passed = false;
	const float *place = player->m_car->m_body.m_matrix.m[3];
	Vector3 position(place[0], 0.0f, place[2]);
	int numCheckpoints = track->m_numCheckpoints;
	m_time = time;
	const RaceCheckpoint &checkpoint = track->m_checkpoints[m_numLaps % numCheckpoints];
	Vector3 offset = position - checkpoint.m_position;
	if (offset.Dot(offset) <= checkpoint.m_radius * checkpoint.m_radius)
	{
		float distance = (position - checkpoint.m_position).Dot(checkpoint.m_normal);
		if (fabsf(distance) < 3.0f)
		{
			if (m_unk1C && distance * m_unk24 <= 0.0f)
				passed = true;
			m_unk24 = distance;
			m_unk1C = 1;
		}
	}
	else
	{
		m_unk1C = 0;
		m_unk24 = 1e9f;
	}

	int eventType = g_game->m_eventType;
	if (eventType == EVENTTYPE_RACE)
	{
		if (g_game->m_subEventType == SUBEVENTTYPE_RACE_SMASHYSMASH)
		{
			if (time >= 300000)
				m_finished = true;
		}
		else
		{
			m_lapTimes[m_numLapTimes] = time;
			if (passed)
			{
				m_numLaps++;
				if (m_numLaps % numCheckpoints == 0)
				{
					m_lapTimes[m_numLapTimes] = m_time;
					m_numLapTimes++;
					m_lapTimes[m_numLapTimes] = 0;
					int numRounds = g_scoringManager->m_scoring->m_numRounds;
					if (m_numLapTimes == numRounds)
					{
						m_endTime = m_time;
						m_finished = true;
						if (g_game->m_subEventType == SUBEVENTTYPE_RACE_CAREER)
						{
							Car *car = g_race->GetLocalPlayer(0)->m_car;
							for (int i = 0; i < 10; i++)
							{
								g_game->m_profile.m_smashScores[i].m_unk0 = car->m_unk0[i];
								g_game->m_profile.m_smashScores[i].m_money = (int)(car->m_unk0[i] * g_smashMoney[i]);
							}
						}
					}
					else if (m_position > 1 || g_game->m_subEventType == SUBEVENTTYPE_RACE_TIMETRIAL)
					{
						m_unkC = 1;
						m_unk14 = m_time;
					}
					if (m_numLapTimes > numRounds)
						m_numLapTimes = numRounds;
				}
			}
		}
	}

	DriverList *drivers = g_driverList;
	if (eventType == EVENTTYPE_STUNT)
	{
		if (player->m_unk34C && !player->m_unk33C)
			m_out = true;
	}
	else
	{
		TrackSection *section = drivers->FindSection(position, player->m_trackPosition.m_unk8, 50.0f);
		m_section = section;
		if (section)
		{
			float distance = section->GetPart(position) * section->m_length + section->m_distance - track->m_checkpoints[numCheckpoints - 1].m_distance;
			m_lapDistance = distance;
			float length = drivers->m_length;
			if (distance > length)
				m_lapDistance = distance - length;
			else if (distance < 0.0f)
				m_lapDistance = distance + length;
			m_distance = m_numLapTimes * length + m_lapDistance;
		}
	}
	if (eventType == EVENTTYPE_DERBY)
	{
		if (player->m_unk33C)
		{
			m_endTime = m_time;
			m_out = true;
		}
		else if (drivers->GetCount() == 1)
		{
			m_finished = true;
			m_endTime = m_time;
		}
	}
}

// FUNCTION: FLATOUT 0x00454360
// name: inferred - makes the object for the game mode and starts it, stunt events have 3 rounds
void ScoringManager::Start(int numResults, int numRounds, int takeTurns)
{
	delete m_scoring;
	m_scoring = 0;
	if (g_game->m_gameMode != GAMEMODE_HOST && g_game->m_gameMode != GAMEMODE_JOIN)
		m_scoring = new LocalScoring;
	else
	{
		if (g_game->m_eventType == EVENTTYPE_RACE)
			m_scoring = new NetworkRaceScoring;
		if (g_game->m_eventType == EVENTTYPE_DERBY)
			m_scoring = new NetworkDerbyScoring;
		if (g_game->m_subEventType == SUBEVENTTYPE_RACE_DOUBLESMASH)
			m_scoring = new NetworkDoubleSmashScoring;
	}
	if (takeTurns)
		numRounds = 3;
	m_scoring->Start(numResults, numRounds, takeTurns);
}

// FUNCTION: FLATOUT 0x004544a0
// name: inferred - 1 when no driver is still on the way
int ScoringManager::IsEveryoneFinished() const
{
	Scoring *scoring = m_scoring;
	int count = scoring->m_numResults;
	bool finished = true;
	for (int i = 0; i < count; i++)
		finished = finished && (scoring->GetResults()[i]->IsFinished() || scoring->GetResults()[i]->Unk18());
	return finished;
}

// FUNCTION: FLATOUT 0x004544f0
// name: inferred - the same for the drivers whose member +0x328 is 1
int ScoringManager::AreLocalPlayersFinished() const
{
	Scoring *scoring = m_scoring;
	int count = scoring->m_numResults;
	bool finished = true;
	for (int i = 0; i < count; i++)
	{
		if (g_race->GetPlayer(i)->m_unk328 == 1)
			finished = finished && (scoring->GetResults()[i]->IsFinished() || scoring->GetResults()[i]->Unk18());
	}
	return finished;
}

// FUNCTION: FLATOUT 0x004545d0
// name: inferred - pictures behind the scores of a stunt event
void LocalScoring::Unk28()
{
	if (!m_takeTurns)
		return;
	Material *material = new Material("stuntscore");
	m_unk6C = material;
	material->m_texture = g_textureManager->Load("data/menu/stunt_scoreholder.tga", 1, 4);
	material->m_unk14 = 1;
	material->m_unk40.x = 1.0f;
	material->m_unk40.y = 1.0f;
	material->m_unk40.z = 1.0f;
	material->m_unk40.w = 1.0f;
	material->m_unk20.x = 1.0f;
	material->m_unk20.y = 1.0f;
	material->m_unk20.z = 1.0f;
	material->m_unk20.w = 1.0f;
	material->m_flags = 0x42;
	material->m_shader = g_renderDevice->GetShader(SHADER_SPRITE);
	material = new Material("stuntbox");
	m_unk70 = material;
	material->m_texture = g_textureManager->Load("data/menu/big_box.tga", 1, 4);
	material->m_unk14 = 1;
	material->m_unk40.x = 1.0f;
	material->m_unk40.y = 1.0f;
	material->m_unk40.z = 1.0f;
	material->m_unk40.w = 1.0f;
	material->m_unk20.x = 1.0f;
	material->m_unk20.y = 1.0f;
	material->m_unk20.z = 1.0f;
	material->m_unk20.w = 1.0f;
	material->m_flags = 0x42;
	material->m_shader = g_renderDevice->GetShader(SHADER_SPRITE);
}

// FUNCTION: FLATOUT 0x004546e0
// name: inferred - deletes the pictures of a stunt event
void LocalScoring::Unk2C()
{
	if (m_takeTurns)
	{
		if (m_unk6C)
		{
			delete m_unk6C;
			m_unk6C = NULL;
		}
		if (m_unk70)
		{
			delete m_unk70;
			m_unk70 = NULL;
		}
	}
}

// FUNCTION: FLATOUT 0x00454780
// name: inferred - 1 when another player has a turn in this round
int LocalScoring::IsPlayerLeft()
{
	return m_currentPlayer < m_numResults - 1;
}

// FUNCTION: FLATOUT 0x004547a0
// name: inferred - 1 when a round has begun and it is not the last one
int LocalScoring::IsRoundLeft()
{
	return m_currentRound < m_numRounds - 1 && m_currentRound >= 0;
}

// FUNCTION: FLATOUT 0x004547c0
// name: inferred - makes the results; when the players take turns there is one for each of them
void LocalScoring::Start(int numResults, int numRounds, int takeTurns)
{
	Free();
	m_isHighScore = 0;
	m_takeTurns = takeTurns;
	m_numResults = numResults;
	if (takeTurns)
	{
		m_numResults = g_game->m_unk2C;
		m_currentPlayer = -1;
		m_currentRound = -1;
	}
	m_running = 1;
	m_numRounds = numRounds;
	m_lastSortTime = -500;
	m_unk18 = 0;
	m_results = new LocalDriverResult *[m_numResults];
	for (int i = 0; i < m_numResults; i++)
		m_results[i] = new LocalDriverResult(i);
}

// FUNCTION: FLATOUT 0x00454870
// name: inferred - goes on to the next player or round, or starts again; without a current round (-1) the sums are cleared too
void LocalScoring::Reset()
{
	if (m_takeTurns && m_currentRound >= 0)
	{
		m_currentPlayer++;
		if (m_currentPlayer > m_numResults - 1)
		{
			m_currentPlayer = 0;
			if (m_currentRound < m_numRounds - 1)
				m_currentRound++;
			else
			{
				m_currentRound = -1;
				m_isHighScore = 0;
				for (int i = 0; i < m_numResults; i++)
					m_results[i]->Reset();
				m_currentRound = 0;
			}
		}
	}
	else
	{
		m_currentPlayer = 0;
		m_isHighScore = 0;
		m_currentRound = 0;
	}
	for (int i = 0; i < m_numResults; i++)
		m_results[i]->Reset();
	m_unk18 = 0;
	m_running = 1;
	m_lastSortTime = -500;
	g_game->m_unk30 = m_currentPlayer;
}

// FUNCTION: FLATOUT 0x00454920
// name: inferred - after the last turn of a stunt event the best result goes into the table
void LocalScoring::EnterHighScore()
{
	if (m_takeTurns && !IsPlayerLeft() && !IsRoundLeft())
	{
		HighScore score;
		Sort();
		score.m_car = g_race->GetLocalPlayer(0)->m_unk2C4 + 1;
		LocalDriverResult *best = m_results[0];
		wcscpy(score.m_name, g_game->m_stuntModePlayerNames[best->m_index]);
		score.m_unk2C = best->m_unk64;
		if (g_game->m_subEventType >= SUBEVENTTYPE_STUNT_LONGJUMP && g_game->m_subEventType <= SUBEVENTTYPE_STUNT_HIGHJUMP)
			score.m_score = m_results[0]->GetUnk38Sum();
		else
		{
			score.m_score = m_results[0]->GetUnk4CSum();
			score.m_time = 36000;
		}
		m_isHighScore = g_game->m_highScores.Add(&score, g_game->m_currentLevel, 0);
	}
}

// FUNCTION: FLATOUT 0x00454a00
// name: inferred - deletes the results
void LocalScoring::Free()
{
	if (m_results)
	{
		for (int i = 0; i < m_numResults; i++)
			delete m_results[i];
	}
	delete[] m_results;
	m_results = 0;
}

// FUNCTION: FLATOUT 0x00454a40
// name: inferred - sorts the results twice a second until everyone is finished
void LocalScoring::Update(int time)
{
	if (m_running && !g_scoringManager->IsEveryoneFinished() && !m_takeTurns && time >= m_lastSortTime + 500)
	{
		Sort();
		if (g_game->m_subEventType != SUBEVENTTYPE_RACE_TIMETRIAL)
		{
			LocalDriverResult *first = m_results[0];
			LocalDriverResult *second = m_results[1];
			if (second->m_unkC && !first->m_unk10)
			{
				first->m_unk10 = 1;
				first->m_unk14 = time;
			}
		}
		m_lastSortTime = time;
	}
}

// FUNCTION: FLATOUT 0x00454ab0
// name: inferred - sorts the results and numbers the positions
void LocalScoring::Sort()
{
	qsort(m_results, m_numResults, sizeof(LocalDriverResult *), CompareResults);
	for (int i = 0; i < m_numResults; i++)
		m_results[i]->m_position = i + 1;
}

// FUNCTION: FLATOUT 0x00454af0
// name: inferred - time of the race in the corner of the screen
void LocalScoring::Unk24()
{
	if (m_unk18 || g_game->m_gameMode == GAMEMODE_SPLITSCREEN || g_game->m_eventType == EVENTTYPE_STUNT)
		return;
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	Font *font = g_fontManager->GetFont("Ingame10");
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_scaleX = scaleX;
	font->m_color.m_value = g_palette[2];
	font->m_scaleY = scaleY;
	font->SetAlignment(0);
	font->DrawFormatted(4.0f * scaleX, 4.0f * scaleY, GetPhrase(0x309));
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;

	font = g_fontManager->GetFont("Ingame24");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[3];
	int time = g_race->m_unk1E24C;
	if (time < 0)
		time = 0;
	int subEventType = g_game->m_subEventType;
	if (subEventType == SUBEVENTTYPE_RACE_SMASHYSMASH)
		time = 300000 - time;
	time /= 10;
	font->SetAlignment(0);
	if (subEventType == SUBEVENTTYPE_RACE_TIMETRIAL && g_scoringManager->AreLocalPlayersFinished())
		time = GetResults()[0]->GetEndTime() / 10;
	font->DrawFormatted(4.0f * scaleX, 20.0f * scaleY, L"%02d'%02d''%02d", time / 6000, time / 100 % 60, time % 100);
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	device->Unk44();
}

// FUNCTION: FLATOUT 0x00454d00
// name: inferred - slot 16 of the vtable, a derby shows nothing here
void LocalScoring::Draw(Player *player)
{
	if (m_unk18)
		return;
	switch (g_game->m_eventType)
	{
	case EVENTTYPE_RACE:
		DrawRace(player);
		break;
	case EVENTTYPE_STUNT:
		DrawStunt(player);
		break;
	}
}

// FUNCTION: FLATOUT 0x00454d40
// name: inferred - position, lap and times of a driver
void LocalScoring::DrawRace(Player *player)
{
	int subEventType = g_game->m_subEventType;
	if (subEventType == SUBEVENTTYPE_RACE_SMASHYSMASH)
		return;
	RenderDevice *device = g_renderDevice;
	LocalDriverResult *result = NULL;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	int position;
	for (position = 0; position < m_numResults; position++)
	{
		result = m_results[position];
		if (result->m_index == player->m_index - 1)
			break;
	}
	position++;
	RaceViewport area;
	if (!GetScreenArea(player, &area))
		return;
	int timeTrial = subEventType == SUBEVENTTYPE_RACE_TIMETRIAL;
	device->Unk40();
	if (g_game->m_gameMode == GAMEMODE_SPLITSCREEN && g_game->m_eventType != EVENTTYPE_STUNT)
	{
		Font *font = g_fontManager->GetFont("Ingame10");
		unsigned int oldColor = font->m_color.m_value;
		float oldScaleX = font->m_scaleX;
		float oldScaleY = font->m_scaleY;
		font->m_color.m_value = g_palette[2];
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
		int manyPlayers = g_game->m_numSplitScreenPlayers > 2;
		int left = area.m_x < 0 && manyPlayers;
		int top = area.m_y < 0;
		const wchar_t *positionText = GetPhrase(0x30C);
		const wchar_t *lapText = GetPhrase(0x30E);
		float positionWidth = font->GetTextWidth(positionText);
		float lapWidth = font->GetTextWidth(lapText);
		float line;
		if (top)
			line = 0.0f;
		else if (manyPlayers)
			line = 1.0f;
		else
			line = 21.0f;
		float y = (float)area.m_y;
		float border = 4.0f * scaleX;
		if (left)
		{
			float x = area.m_x + border;
			font->Draw(x, line * scaleY + y, 0, 0.0f, positionText);
			font->Draw(x, (line + 30.0f) * scaleY + y, 0, 0.0f, lapText);
		}
		else
		{
			float x = (float)(area.m_x + area.m_width) - border;
			font->Draw(x - positionWidth, line * scaleY + y, 0, 0.0f, positionText);
			font->Draw(x - lapWidth, (line + 30.0f) * scaleY + y, 0, 0.0f, lapText);
		}
		font->m_scaleX = oldScaleX;
		font->m_scaleY = oldScaleY;
		font->m_color.m_value = oldColor;

		font = g_fontManager->GetFont("Ingame12");
		oldScaleX = font->m_scaleX;
		oldScaleY = font->m_scaleY;
		oldColor = font->m_color.m_value;
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
		font->m_color.m_value = g_palette[3];
		int lap = result->m_numLapTimes + 1;
		if (lap > m_numRounds)
			lap = m_numRounds;
		const wchar_t *endings[4] = { L"th", L"st", L"nd", L"rd" };
		int ending = position > 3 ? 0 : position;
		if (left)
		{
			float x = area.m_x + border;
			font->DrawFormatted(x, (line + 12.0f) * scaleY + y, L"%d%s", position, endings[ending]);
			font->DrawFormatted(x, (line + 42.0f) * scaleY + y, L"%d/%d", lap, m_numRounds);
		}
		else
		{
			positionWidth = font->GetTextWidth(L"%d%s", position, endings[ending]);
			lapWidth = font->GetTextWidth(L"%d/%d", lap, m_numRounds);
			float x = (float)(area.m_x + area.m_width) - border;
			font->DrawFormatted(x - positionWidth, (line + 12.0f) * scaleY + y, L"%d%s", position, endings[ending]);
			font->DrawFormatted(x - lapWidth, (line + 42.0f) * scaleY + y, L"%d/%d", lap, m_numRounds);
		}
		font->m_scaleX = oldScaleX;
		font->m_scaleY = oldScaleY;
		font->m_color.m_value = oldColor;
	}
	else
	{
		Font *font = g_fontManager->GetFont("Ingame10");
		float oldScaleX = font->m_scaleX;
		float oldScaleY = font->m_scaleY;
		font->m_color.m_value = g_palette[2];
		font->SetAlignment(0);
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
		if (g_game->m_gameMode != GAMEMODE_SPLITSCREEN && g_game->m_numSplitScreenPlayers != 4)
			font->Draw(4.0f * scaleX + area.m_x, 48.0f * scaleY + area.m_y, 0, 0.0f, GetPhrase(0x30A));
		float y;
		float right;
		float x;
		if (timeTrial)
		{
			float width = font->GetTextWidth(GetPhrase(0x30B));
			y = (float)area.m_y;
			right = (float)(area.m_x + area.m_width);
			x = right - 16.0f * scaleX;
			font->Draw(x - width, 4.0f * scaleY + y, 0, 0.0f, GetPhrase(0x30B));
		}
		else
		{
			float width = font->GetTextWidth(GetPhrase(0x30C));
			y = (float)area.m_y;
			right = (float)(area.m_x + area.m_width);
			x = right - 16.0f * scaleX;
			font->DrawFormatted(x - width, 4.0f * scaleY + y, GetPhrase(0x30C));
		}
		float width = font->GetTextWidth(GetPhrase(0x30E));
		font->DrawFormatted(x - width, 61.0f * scaleY + y, GetPhrase(0x30E));

		font = g_fontManager->GetFont("Ingame24");
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
		float roundsWidth = font->GetTextWidth(L"/%d", m_numRounds);
		const wchar_t *endings[4] = { L"th", L"st", L"nd", L"rd" };
		float endingWidth = font->GetTextWidth(L"%s", position > 3 ? L"th" : endings[position]);

		font = g_fontManager->GetFont("Ingame36");
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
		font->m_color.m_value = g_palette[3];
		if (!timeTrial)
		{
			width = font->GetTextWidth(L"%d", position);
			font->DrawFormatted(x - (width + endingWidth + scaleX), 18.0f * scaleY + y, L"%d", position);
		}
		int lap = result->m_numLapTimes + 1;
		if (lap > m_numRounds)
			lap = m_numRounds;
		width = font->GetTextWidth(L"%d", lap);
		font->DrawFormatted(x - (3.0f * scaleX + width + roundsWidth), 75.0f * scaleY + y, L"%d", lap);

		font = g_fontManager->GetFont("Ingame24");
		font->m_color.m_value = g_palette[3];
		font->DrawFormatted(x - roundsWidth, 87.0f * scaleY + y, L"/%d", m_numRounds);
		if (timeTrial)
		{
			HighScore score = g_game->m_highScores.m_arcade[g_game->m_currentLevel];
			int time = 0;
			if (score.m_set)
				time = score.m_time / 10;
			width = font->GetTextWidth(L"%02d'%02d''%02d", time / 6000, time / 100 % 60, time % 100);
			font->DrawFormatted(right - 20.0f * scaleX - width, 21.0f * scaleY + y, L"%02d'%02d''%02d", time / 6000, time / 100 % 60, time % 100);
		}
		else
			font->DrawFormatted(x - endingWidth, 30.0f * scaleY + y, L"%s", position > 3 ? L"th" : endings[position]);

		int numTimes = result->m_numLapTimes == m_numRounds ? result->m_numLapTimes : result->m_numLapTimes + 1;
		int times[10];
		int best = INT_MAX;
		for (int i = 0; i < numTimes; i++)
		{
			times[i] = result->m_lapTimes[i];
			if (i != 0)
				times[i] -= result->m_lapTimes[i - 1];
			if (i != result->m_numLapTimes && times[i] < best)
				best = times[i];
		}
		float timeX = 4.0f * scaleX;
		float timeY = 65.0f * scaleY;
		int time = times[numTimes - 1] > 0 ? times[numTimes - 1] / 10 : 0;
		if (timeTrial && result->m_unkC)
		{
			if (result->m_time < result->m_unk14 + 3000)
				time = times[numTimes - 2] > 0 ? times[numTimes - 2] / 10 : 0;
			else
				result->m_unkC = 0;
		}
		if (g_game->m_gameMode != GAMEMODE_SPLITSCREEN && g_game->m_numSplitScreenPlayers != 4)
			font->DrawFormatted(area.m_x + timeX, timeY + y, L"%02d'%02d''%02d", time / 6000, time / 100 % 60, time % 100);
		font->m_scaleX = oldScaleX;
		font->m_scaleY = oldScaleY;
	}
	if (result->IsFinished())
		m_ingameMenu->DrawFinish((float)area.m_x, (float)area.m_y, (float)area.m_width, (float)area.m_height, g_race->m_unk1E24C - result->m_endTime);
	device->Unk44();
}

// FUNCTION: FLATOUT 0x00455860
// name: inferred - a column with the name and the rounds of each player
void LocalScoring::DrawStunt(Player *player)
{
	for (int i = 0; i < m_numResults; i++)
	{
		LocalDriverResult *result = NULL;
		for (int j = 0; j < m_numResults; j++)
		{
			result = m_results[j];
			if (result->m_index == i)
				break;
		}
		Font *font = g_fontManager->GetFont("Ingame10");
		unsigned int oldColor = font->m_color.m_value;
		if (i == m_currentPlayer)
			font->m_color.m_value = g_palette[9];
		else
			font->m_color.m_value = g_palette[2];
		RenderDevice *device = g_renderDevice;
		float scaleX = device->m_width * (1.0f / 640.0f);
		float scaleY = device->m_height * (1.0f / 480.0f);
		device->Unk40();
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
		float x = i * 110.0f;
		x *= scaleX;
		font->Draw(x + 5.0f * scaleX, 4.0f * scaleY, 0, 0.0f, g_game->m_stuntModePlayerNames[i]);
		g_game->UpdateStuntHits();
		switch (g_game->m_subEventType)
		{
		case SUBEVENTTYPE_STUNT_LONGJUMP:
			DrawLongJump(result, player);
			break;
		case SUBEVENTTYPE_STUNT_BOWLING:
			DrawBowling(result, player);
			break;
		case SUBEVENTTYPE_STUNT_DARTS:
			DrawDarts(result, player);
			break;
		case SUBEVENTTYPE_STUNT_CURLING:
			DrawCurling(result, player);
			break;
		case SUBEVENTTYPE_STUNT_HIGHJUMP:
			DrawHighJump(result, player);
			break;
		case SUBEVENTTYPE_STUNT_CLOWN:
			DrawClown(result, player);
			break;
		}
		device->Unk44();
		font->m_color.m_value = oldColor;
	}
}

// FUNCTION: FLATOUT 0x00455a40
// name: inferred - length of the jump in cm, counted until the driver lies still
void LocalScoring::DrawLongJump(LocalDriverResult *result, Player *player)
{
	Font *font = g_fontManager->GetFont("Ingame10");
	unsigned int oldColor = font->m_color.m_value;
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	float x = result->m_index * 110.0f;
	x *= scaleX;
	for (int i = 0; i < g_scoringManager->m_scoring->m_numRounds; i++)
	{
		if (result->m_index == m_currentPlayer && i == g_scoringManager->m_scoring->GetCurrentRound())
		{
			const RaceCheckpoint &start = g_race->m_unk1E248->m_checkpoints[g_race->m_unk1E248->m_numCheckpoints - 1];
			Car *car = player->m_car;
			if (car->m_ragdoll.m_isSimulated && !result->m_finished && !result->m_out && result->m_endTime == INT_MAX)
			{
				const float *place = car->m_ragdoll.m_bodies->m_matrix.m[3];
				int length = (int)((Vector3(place[0], place[1], place[2]) - start.m_position).Dot(start.m_normal) * 100.0f);
				if (length < 0)
					length = 0;
				if (car->m_unk1E3C)
					result->m_endTime = result->m_time;
				else
					result->m_unk38[g_scoringManager->m_scoring->GetCurrentRound()] = length;
			}
			else if (car->m_unk1E3C && result->m_time - result->m_endTime > 8000)
				result->m_finished = true;
		}
		if (result->m_index == g_scoringManager->m_scoring->GetCurrentPlayer() && i == g_scoringManager->m_scoring->GetCurrentRound())
			font->m_color.m_value = g_palette[9];
		else
			font->m_color.m_value = g_palette[2];
		int value = result->m_unk38[i];
		float line = i * font->m_lineHeight * font->m_scaleY;
		if (i <= g_scoringManager->m_scoring->GetCurrentRound()
			&& !(i == g_scoringManager->m_scoring->GetCurrentRound() && result->m_index > g_scoringManager->m_scoring->GetCurrentPlayer()))
			font->DrawFormatted(5.0f * scaleX + x, 21.0f * scaleY + line, L"%d.%d%dm", value / 100, value / 10 % 10, value % 10);
		else
			font->Draw(5.0f * scaleX + x, 21.0f * scaleY + line, 0, 0.0f, L"--");
	}
	device->Unk44();
	font->m_color.m_value = oldColor;
}

// FUNCTION: FLATOUT 0x00455d20
// name: inferred - best field that the driver has hit
void LocalScoring::DrawDarts(LocalDriverResult *result, Player *player)
{
	Font *font = g_fontManager->GetFont("Ingame10");
	unsigned int oldColor = font->m_color.m_value;
	font->m_color.m_value = g_palette[2];
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	float x = result->m_index * 110.0f;
	x *= scaleX;
	for (int i = 0; i < g_scoringManager->m_scoring->m_numRounds; i++)
	{
		if (result->m_index == m_currentPlayer && i == g_scoringManager->m_scoring->GetCurrentRound())
		{
			Car *car = player->m_car;
			if (car->m_ragdoll.m_isSimulated && !result->m_finished && !result->m_out && result->m_endTime == INT_MAX)
			{
				int best = 0;
				for (int type = 10; type <= 70; type++)
				{
					if (g_game->m_eventInfo.m_hits[type] > 0)
					{
						int points;
						if (type == 70)
							points = 50;
						else if (type >= 30 && type <= 49)
							points = (type - 29) * 2;
						else if (type >= 50 && type <= 69)
							points = (type - 49) * 3;
						else
							points = type - 9;
						if (points > best)
							best = points;
					}
				}
				result->m_unk4C[i] = best;
				if (car->m_unk1E3C)
					result->m_endTime = result->m_time;
			}
			else if (car->m_unk1E3C && result->m_time - result->m_endTime > 5000)
				result->m_finished = true;
		}
		if (result->m_index == g_scoringManager->m_scoring->GetCurrentPlayer() && i == g_scoringManager->m_scoring->GetCurrentRound())
			font->m_color.m_value = g_palette[9];
		else
			font->m_color.m_value = g_palette[2];
		int value = result->m_unk4C[i];
		float line = i * font->m_lineHeight;
		line *= font->m_scaleY;
		if (i <= g_scoringManager->m_scoring->GetCurrentRound()
			&& !(i == g_scoringManager->m_scoring->GetCurrentRound() && result->m_index > g_scoringManager->m_scoring->GetCurrentPlayer()))
			font->DrawFormatted(5.0f * scaleX + x, 21.0f * scaleY + line, L"%d", value);
		else
			font->Draw(5.0f * scaleX + x, 21.0f * scaleY + line, 0, 0.0f, L"--");
	}
	device->Unk44();
	font->m_color.m_value = oldColor;
}

// FUNCTION: FLATOUT 0x00455fe0
// name: inferred - number of pins that have fallen
void LocalScoring::DrawBowling(LocalDriverResult *result, Player *player)
{
	Font *font = g_fontManager->GetFont("Ingame10");
	unsigned int oldColor = font->m_color.m_value;
	font->m_color.m_value = g_palette[2];
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	float x = result->m_index * 110.0f;
	x *= scaleX;
	for (int i = 0; i < g_scoringManager->m_scoring->m_numRounds; i++)
	{
		if (result->m_index == m_currentPlayer && i == g_scoringManager->m_scoring->GetCurrentRound())
		{
			Car *car = player->m_car;
			if (car->m_ragdoll.m_isSimulated && !result->m_finished && !result->m_out)
			{
				int pins = 0;
				for (int pin = 0; pin < 10; pin++)
					pins += g_game->m_eventInfo.m_hits[pin];
				result->m_unk4C[i] = pins;
				if (car->m_unk1E3C && result->m_endTime == INT_MAX)
					result->m_endTime = result->m_time;
				else if (car->m_unk1E3C && result->m_time - result->m_endTime > 7000)
					result->m_finished = true;
			}
			else if (car->m_unk1E3C && result->m_time - result->m_endTime > 7000)
				result->m_finished = true;
		}
		if (result->m_index == g_scoringManager->m_scoring->GetCurrentPlayer() && i == g_scoringManager->m_scoring->GetCurrentRound())
			font->m_color.m_value = g_palette[9];
		else
			font->m_color.m_value = g_palette[2];
		int value = result->m_unk4C[i];
		float line = i * font->m_lineHeight;
		line *= font->m_scaleY;
		if (i <= g_scoringManager->m_scoring->GetCurrentRound()
			&& !(i == g_scoringManager->m_scoring->GetCurrentRound() && result->m_index > g_scoringManager->m_scoring->GetCurrentPlayer()))
			font->DrawFormatted(5.0f * scaleX + x, 21.0f * scaleY + line, L"%d", value);
		else
			font->Draw(5.0f * scaleX + x, 21.0f * scaleY + line, 0, 0.0f, L"--");
	}
	device->Unk44();
	font->m_color.m_value = oldColor;
}

// FUNCTION: FLATOUT 0x004562a0
// name: inferred - height of the driver at the bar in cm
void LocalScoring::DrawHighJump(LocalDriverResult *result, Player *player)
{
	Font *font = g_fontManager->GetFont("Ingame10");
	unsigned int oldColor = font->m_color.m_value;
	font->m_color.m_value = g_palette[2];
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	float x = result->m_index * 110.0f;
	x *= scaleX;
	for (int i = 0; i < g_scoringManager->m_scoring->m_numRounds; i++)
	{
		if (result->m_index == m_currentPlayer && i == g_scoringManager->m_scoring->GetCurrentRound())
		{
			Car *car = player->m_car;
			EventInfo info = g_game->m_eventInfo;
			if (car->m_ragdoll.m_isSimulated && !result->m_finished && !result->m_out && result->m_endTime == INT_MAX)
			{
				float x = info.m_positions[0].x - car->m_unk1E48.x;
				float z = info.m_positions[0].z - car->m_unk1E48.z;
				if (sqrtf(x * x + z * z) < 130.0f)
				{
					int height = (int)((car->m_ragdoll.m_bodies->m_matrix.m[3][1] - info.m_positions[0].y) * 100.0f);
					if (height > result->m_unk38[i])
						result->m_unk38[i] = height;
				}
				if (car->m_unk1E3C)
					result->m_endTime = result->m_time;
			}
			else if (car->m_unk1E3C && result->m_time - result->m_endTime > 5000)
				result->m_finished = true;
		}
		if (result->m_index == g_scoringManager->m_scoring->GetCurrentPlayer() && i == g_scoringManager->m_scoring->GetCurrentRound())
			font->m_color.m_value = g_palette[9];
		else
			font->m_color.m_value = g_palette[2];
		int value = result->m_unk38[i];
		float line = i * font->m_lineHeight * font->m_scaleY;
		if (i <= g_scoringManager->m_scoring->GetCurrentRound()
			&& !(i == g_scoringManager->m_scoring->GetCurrentRound() && result->m_index > g_scoringManager->m_scoring->GetCurrentPlayer()))
			font->DrawFormatted(5.0f * scaleX + x, 21.0f * scaleY + line, L"%d.%d%d m", value / 100, value / 10 % 10, value % 10);
		else
			font->Draw(5.0f * scaleX + x, 21.0f * scaleY + line, 0, 0.0f, L"--");
	}
	device->Unk44();
	font->m_color.m_value = oldColor;
}

// FUNCTION: FLATOUT 0x004566f0
// name: inferred - points for the distance from the middle, none from 20 m on
void LocalScoring::DrawCurling(LocalDriverResult *result, Player *player)
{
	Font *font = g_fontManager->GetFont("Ingame10");
	unsigned int oldColor = font->m_color.m_value;
	font->m_color.m_value = g_palette[2];
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	float x = result->m_index * 110.0f;
	x *= scaleX;
	for (int i = 0; i < g_scoringManager->m_scoring->m_numRounds; i++)
	{
		if (result->m_index == m_currentPlayer && i == g_scoringManager->m_scoring->GetCurrentRound())
		{
			Car *car = player->m_car;
			EventInfo info = g_game->m_eventInfo;
			if (car->m_ragdoll.m_isSimulated && !result->m_finished && !result->m_out)
			{
				const float *place = car->m_ragdoll.m_bodies->m_matrix.m[3];
				float x = info.m_positions[0].x - place[0];
				float z = info.m_positions[0].z - place[2];
				int distance = (int)(sqrtf(x * x + z * z) * 100.0f);
				if (distance < 2000)
					result->m_unk38[i] = 2000 - distance;
				if (car->m_unk1E3C && result->m_endTime == INT_MAX)
					result->m_endTime = result->m_time;
			}
			if (car->m_unk1E3C && result->m_time - result->m_endTime > 10000)
				result->m_finished = true;
			result->m_unk4C[i] = (result->m_unk38[i] + 50) / 100 * 5;
		}
		if (result->m_index == g_scoringManager->m_scoring->GetCurrentPlayer() && i == g_scoringManager->m_scoring->GetCurrentRound())
			font->m_color.m_value = g_palette[9];
		else
			font->m_color.m_value = g_palette[2];
		int value = result->m_unk4C[i];
		float line = i * font->m_lineHeight * font->m_scaleY;
		if (i <= g_scoringManager->m_scoring->GetCurrentRound()
			&& !(i == g_scoringManager->m_scoring->GetCurrentRound() && result->m_index > g_scoringManager->m_scoring->GetCurrentPlayer()))
			font->DrawFormatted(5.0f * scaleX + x, 21.0f * scaleY + line, L"%d", value);
		else
			font->Draw(5.0f * scaleX + x, 21.0f * scaleY + line, 0, 0.0f, L"--");
	}
	device->Unk44();
	font->m_color.m_value = oldColor;
}

// FUNCTION: FLATOUT 0x004569e0
// name: inferred - money for the part of the clown that was hit
void LocalScoring::DrawClown(LocalDriverResult *result, Player *player)
{
	Font *font = g_fontManager->GetFont("Ingame10");
	unsigned int oldColor = font->m_color.m_value;
	font->m_color.m_value = g_palette[2];
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	Car *car = player->m_car;
	float x = result->m_index * 110.0f;
	x *= scaleX;
	for (int i = 0; i < g_scoringManager->m_scoring->m_numRounds; i++)
	{
		if (result->m_index == m_currentPlayer && i == g_scoringManager->m_scoring->GetCurrentRound())
		{
			EventInfo info = g_game->m_eventInfo;
			if (car->m_ragdoll.m_isSimulated && !result->m_finished && !result->m_out && result->m_endTime == INT_MAX)
			{
				for (int part = 0; part < 7; part++)
				{
					if (info.m_hits[71 + part])
					{
						result->m_unk4C[i] = info.m_unk480[part];
						result->m_endTime = result->m_time;
					}
				}
				if (car->m_unk1E3C)
					result->m_endTime = result->m_time;
			}
			else if (car->m_unk1E3C && result->m_time - result->m_endTime > 5000)
				result->m_finished = true;
		}
		if (result->m_index == g_scoringManager->m_scoring->GetCurrentPlayer() && i == g_scoringManager->m_scoring->GetCurrentRound())
			font->m_color.m_value = g_palette[9];
		else
			font->m_color.m_value = g_palette[2];
		int value = result->m_unk4C[i];
		float line = i * font->m_lineHeight * font->m_scaleY;
		if (i <= g_scoringManager->m_scoring->GetCurrentRound()
			&& !(i == g_scoringManager->m_scoring->GetCurrentRound() && result->m_index > g_scoringManager->m_scoring->GetCurrentPlayer()))
			font->DrawFormatted(5.0f * scaleX + x, 21.0f * scaleY + line, L"$%d", value);
		else
			font->Draw(5.0f * scaleX + x, 21.0f * scaleY + line, 0, 0.0f, L"--");
	}
	device->Unk44();
	font->m_color.m_value = oldColor;
}

// FUNCTION: FLATOUT 0x00456d50
// name: inferred - finds the result of a driver, counted from 1; the current player when they take turns
DriverResult *LocalScoring::GetResult(int number)
{
	if (g_game->m_eventType == EVENTTYPE_STUNT)
		number = m_currentPlayer + 1;
	for (int i = 0; i < m_numResults; i++)
	{
		LocalDriverResult *result = m_results[i];
		if (result->m_index == number - 1)
			return result;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00456da0
// name: inferred - slot 7 of the vtable, enters the result of the first player into the profile and the high scores
int LocalScoring::Unk1C()
{
	HighScore score;
	wchar_t text[128];
	int i;
	if (m_takeTurns)
	{
		Sort();
		int index = g_race->GetLocalPlayer(0)->m_index - 1;
		LocalDriverResult *result = NULL;
		for (i = 0; i < m_numResults; i++)
		{
			if (m_results[i]->m_index == index)
			{
				result = m_results[i];
				break;
			}
		}
		score.m_car = g_race->GetLocalPlayer(0)->m_unk2C4 + 1;
		LocalDriverResult *best = m_results[0];
		wcscpy(score.m_name, g_game->m_stuntModePlayerNames[best->m_index]);
		score.m_unk2C = best->m_unk64;
		if (g_game->m_subEventType >= SUBEVENTTYPE_STUNT_LONGJUMP && g_game->m_subEventType <= SUBEVENTTYPE_STUNT_HIGHJUMP)
		{
			score.m_score = m_results[0]->GetUnk38Sum();
			score.m_time = 36000;
		}
		else
		{
			score.m_score = m_results[0]->GetUnk4CSum();
			score.m_time = 36000;
		}
		m_isHighScore = g_game->m_highScores.Add(&score, g_game->m_currentLevel, 0);
		if (g_game->m_careerMode)
		{
			int distance = result->GetUnk38Sum();
			int points = result->GetUnk4CSum();
			PlayerProfile *profile = &g_game->m_profile;
			int money = 0;
			switch (g_game->m_subEventType)
			{
			case SUBEVENTTYPE_STUNT_LONGJUMP:
			case SUBEVENTTYPE_STUNT_HIGHJUMP:
				money = g_game->m_eventInfo.GetPrize(distance / 100);
				swprintf(text, L"%d.%02d %s", distance / 100, distance / 10 % 100, GetPhrase(PHRASE_METERS));
				break;
			case SUBEVENTTYPE_STUNT_DARTS:
			case SUBEVENTTYPE_STUNT_CURLING:
			case SUBEVENTTYPE_STUNT_BOWLING:
				money = g_game->m_eventInfo.GetPrize(points);
				swprintf(text, L"%d %s", points, GetPhrase(PHRASE_POINTS));
				break;
			case SUBEVENTTYPE_STUNT_CLOWN:
				money = points;
				swprintf(text, L"%d %s", points, GetPhrase(PHRASE_POINTS));
				break;
			}
			profile->AddMoney(money);
			profile->m_lastRaceWinning = money;
			profile->m_lastRacePosition = 0;
			profile->m_lastStuntScore = text;
			profile->m_lastRaceFinished = 1;
		}
		return 1;
	}

	Sort();
	int index = g_race->GetLocalPlayer(0)->m_index - 1;
	LocalDriverResult *result = NULL;
	for (i = 0; i < m_numResults; i++)
	{
		if (m_results[i]->m_index == index)
		{
			result = m_results[i];
			break;
		}
	}
	if (!result->IsFinished())
		return 0;
	if (g_game->m_careerMode && g_game->m_eventType != EVENTTYPE_STUNT && g_game->m_eventType != EVENTTYPE_DERBY)
	{
		g_game->m_profile.m_data.m_totalKilometers = (unsigned int)(g_game->m_profile.m_data.m_totalKilometers + result->GetDistance() * 0.001f);
		int position = result->m_position;
		if (position > 0)
		{
			PlayerProfile *profile = &g_game->m_profile;
			int winning = g_game->m_winnings[position - 1];
			profile->AddMoney(winning);
			if (!g_game->m_arenaMode && position < 4)
				profile->SetLevelCompleted(g_game->m_currentLevel);
			int level = g_game->m_currentLevel;
			int oldPosition = 0xFF;
			if (level > 0)
				oldPosition = profile->m_data.m_levelPosition[level];
			if (oldPosition > position || !profile->GetLevelPosition(level))
				profile->SetLevelPosition(level, position);
			profile->AddMoney(profile->GetSmashTotalMoney());
			profile->m_lastRaceWinning = winning;
			profile->m_lastRacePosition = position;
			profile->m_lastRaceFinished = 1;
			profile->m_data.m_finishedClass = 0;
			if (profile->m_possibleToFinishClass && position < 4)
			{
				profile->AddMoney(profile->m_classCompletionPrize);
				profile->m_data.m_finishedClass = profile->m_possibleToFinishClass;
			}
		}
	}
	else if (g_game->m_careerMode && g_game->m_eventType == EVENTTYPE_DERBY && result->m_position == 1)
	{
		PlayerProfile *profile = &g_game->m_profile;
		int money = g_game->m_eventInfo.GetTimePrize(result->GetEndTime() / 1000);
		int time = result->GetEndTime() / 10;
		swprintf(text, L"%02d'%02d''%02d", time / 6000, time / 100 % 60, time % 100);
		profile->AddMoney(money);
		profile->m_lastRaceWinning = money;
		profile->m_lastRacePosition = result->m_position;
		profile->m_lastStuntScore = text;
		profile->m_lastRaceFinished = 1;
	}
	score.m_car = g_game->m_profile.m_data.m_carType;
	for (i = 0; i < 16; i++)
	{
		score.m_name[i] = g_game->m_profile.m_data.m_name[i];
		if (score.m_name[i] == 0)
			break;
	}
	score.m_name[15] = 0;
	score.m_unk2C = result->m_unk64;
	if (g_game->m_eventType == EVENTTYPE_STUNT)
	{
		if (g_game->m_subEventType >= SUBEVENTTYPE_STUNT_LONGJUMP && g_game->m_subEventType <= SUBEVENTTYPE_STUNT_HIGHJUMP)
		{
			score.m_score = result->GetUnk38Sum();
			score.m_time = 36000;
		}
		else
		{
			score.m_score = result->GetUnk4CSum();
			score.m_time = 36000;
		}
	}
	else
	{
		score.m_time = result->m_endTime;
		score.m_score = 0;
	}
	m_isHighScore = g_game->m_highScores.Add(&score, g_game->m_currentLevel, result->m_position);
	return 1;
}
