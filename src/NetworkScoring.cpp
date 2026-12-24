// Results of the drivers in a network game.
// File name: inferred (functions 0x492110..0x494620, the network counterpart of Scoring.cpp).
#include <limits.h>
#include <stdlib.h>
#include "NetworkScoring.h"
#include "Car.h"
#include "FontManager.h"
#include "Game.h"
#include "IngameMenu.h"
#include "Phrases.h"
#include "Race.h"
#include "RenderDevice.h"
#include "Session.h"

static int CompareRaceResults(const void *first, const void *second);
static int CompareDerbyResults(const void *first, const void *second);
static int __cdecl CompareDoubleSmashResults(const void *first, const void *second);

// FUNCTION: FLATOUT 0x00492110
// name: inferred - returns the member
bool NetworkRaceResult::Unk18()
{
	return m_gone;
}

// FUNCTION: FLATOUT 0x00492120
// name: inferred - as LocalDriverResult::IsBetterThan
bool NetworkRaceResult::IsBetterThan(DriverResult *other)
{
	NetworkRaceResult *a = this;
	NetworkRaceResult *b = (NetworkRaceResult *)other;
	return CompareRaceResults(&a, &b) == -1;
}

// FUNCTION: FLATOUT 0x00492150
// name: inferred - as LocalDriverResult::IsEqualTo
bool NetworkRaceResult::IsEqualTo(DriverResult *other)
{
	NetworkRaceResult *a = this;
	NetworkRaceResult *b = (NetworkRaceResult *)other;
	return CompareRaceResults(&a, &b) == 0;
}

// FUNCTION: FLATOUT 0x00492180
// name: inferred - returns the member
bool NetworkDerbyResult::Unk18()
{
	return m_gone;
}

// FUNCTION: FLATOUT 0x00492190
// name: inferred - as LocalDriverResult::IsBetterThan
bool NetworkDerbyResult::IsBetterThan(DriverResult *other)
{
	NetworkDerbyResult *a = this;
	NetworkDerbyResult *b = (NetworkDerbyResult *)other;
	return CompareDerbyResults(&a, &b) == -1;
}

// FUNCTION: FLATOUT 0x004921c0
// name: inferred - as LocalDriverResult::IsEqualTo
bool NetworkDerbyResult::IsEqualTo(DriverResult *other)
{
	NetworkDerbyResult *a = this;
	NetworkDerbyResult *b = (NetworkDerbyResult *)other;
	return CompareDerbyResults(&a, &b) == 0;
}

// FUNCTION: FLATOUT 0x004921f0
// name: inferred - as LocalDriverResult::IsBetterThan
bool NetworkDoubleSmashResult::IsBetterThan(DriverResult *other)
{
	NetworkDoubleSmashResult *a = this;
	NetworkDoubleSmashResult *b = (NetworkDoubleSmashResult *)other;
	return CompareDoubleSmashResults(&a, &b) == -1;
}

// FUNCTION: FLATOUT 0x00492220
// name: inferred - as LocalDriverResult::IsEqualTo
bool NetworkDoubleSmashResult::IsEqualTo(DriverResult *other)
{
	NetworkDoubleSmashResult *a = this;
	NetworkDoubleSmashResult *b = (NetworkDoubleSmashResult *)other;
	return CompareDoubleSmashResults(&a, &b) == 0;
}

// FUNCTION: FLATOUT 0x00492280
// name: inferred - for a driver of this machine, tells the others about laps and the distance
void NetworkRaceResult::Update(Player *player, RaceTrack *track, int time)
{
	if (m_finished || IsOut())
		return;
	if (player->m_unk320)
	{
		DriverResult *local = &m_local;
		int numLaps = local->GetNumLaps();
		int numLapTimes = m_local.m_numLapTimes;
		local->Update(player, track, time);
		if (m_timeLimit && time > m_timeLimit && !m_timeLimitSent)
		{
			m_timeLimitSent = true;
			RaceMessage message(0x86, 5, player->m_index, time);
			g_network->SendRaceMessage(&message);
		}
		else
		{
			for (int laps = local->GetNumLaps() - numLaps; laps > 0; laps--)
			{
				int index = player->m_index;
				RaceMessage message(0x83, 5, index, time);
				g_network->SendRaceMessage(&message);
			}
			if (m_local.m_numLapTimes > numLapTimes)
			{
				RaceMessage message(0x85, 5, player->m_index, time);
				g_network->SendRaceMessage(&message);
			}
			if (time >= m_nextSendTime)
			{
				RaceValueMessage message(0x84, player->m_index, time, m_local.m_lapDistance);
				g_network->SendRaceMessage(&message);
				m_nextSendTime += 500;
			}
		}
	}
	m_lapTimes[m_numLapTimes] = time;
}

// FUNCTION: FLATOUT 0x00492400
// name: inferred - back to the start
void NetworkRaceResult::Reset()
{
	DriverResult *local = &m_local;
	local->Reset();
	m_endTime = INT_MAX;
	m_numLaps = 0;
	m_finished = false;
	m_lapDistance = 0.0f;
	m_numLapTimes = 0;
	for (int i = 0; i < 10; i++)
		m_lapTimes[i] = INT_MAX;
	m_nextSendTime = 500;
	m_gone = false;
	m_timeLimitSent = false;
}

// FUNCTION: FLATOUT 0x00492490
// name: inferred - returns the member
bool NetworkRaceResult::IsFinished()
{
	return m_finished;
}

// FUNCTION: FLATOUT 0x004924a0
// name: inferred - out when one of the two members is set
bool NetworkRaceResult::IsOut()
{
	return m_gone || m_unkE5;
}

// FUNCTION: FLATOUT 0x004924c0
// name: inferred - returns the member
int NetworkRaceResult::GetEndTime()
{
	return m_endTime;
}

// FUNCTION: FLATOUT 0x004924d0
// name: inferred - laps times the length of the track and the part of the current lap
float NetworkRaceResult::GetDistance()
{
	return m_numLapTimes * g_driverList->m_length + m_lapDistance;
}

// FUNCTION: FLATOUT 0x004924f0
// name: inferred - returns the member
int NetworkRaceResult::GetNumLaps()
{
	return m_numLaps;
}

// FUNCTION: FLATOUT 0x00492500
// name: inferred - -1 when the first result is better
static int CompareRaceResults(const void *first, const void *second)
{
	NetworkRaceResult *a = *(NetworkRaceResult *const *)first;
	NetworkRaceResult *b = *(NetworkRaceResult *const *)second;
	int result = 0;
	if (a->m_finished != b->m_finished)
		result = a->m_finished ? -1 : 1;
	if (a->IsOut() != b->IsOut())
		result = a->IsOut() ? 1 : -1;
	else if (a->m_finished && !a->IsOut())
	{
		if (a->m_endTime < b->m_endTime)
			result = -1;
		else if (a->m_endTime > b->m_endTime)
			result = 1;
	}
	else if (a->m_numLaps > b->m_numLaps)
		result = -1;
	else if (a->m_numLaps < b->m_numLaps)
		result = 1;
	else if (a->m_lapDistance > b->m_lapDistance)
		result = -1;
	else if (a->m_lapDistance < b->m_lapDistance)
		result = 1;
	return result;
}

// FUNCTION: FLATOUT 0x004925d0
// name: inferred - comparison for qsort, the start position decides when the results are equal
static int __cdecl SortRaceResults(const void *first, const void *second)
{
	const NetworkRaceResult *a = *(const NetworkRaceResult *const *)first;
	const NetworkRaceResult *b = *(const NetworkRaceResult *const *)second;
	int result = CompareRaceResults(first, second);
	if (!result)
		result = a->m_index < b->m_index ? -1 : 1;
	return result;
}

// FUNCTION: FLATOUT 0x00492630
// name: inferred - makes the results, a driver whose machine is gone stays out
void NetworkRaceScoring::Start(int numResults, int numRounds, int takeTurns)
{
	Free();
	m_takeTurns = takeTurns;
	m_running = 1;
	m_numResults = numResults;
	m_numRounds = numRounds;
	m_lastSortTime = -100;
	m_unk18 = 0;
	m_firstEndTime = 0;
	m_results = new DriverResult *[numResults];
	for (int i = 0; i < m_numResults; i++)
	{
		NetworkRaceResult *result = new NetworkRaceResult(i);
		m_results[i] = result;
		if (g_session->m_players[i]->IsDisconnected())
			result->m_gone = true;
	}
}

// FUNCTION: FLATOUT 0x00492770
// name: inferred - reads the messages about the drivers and sorts the results ten times a second
void NetworkRaceScoring::Update(int time)
{
	NetworkMessage *message = g_network->GetRaceMessage();
	while (message)
	{
		if (message->m_type == 0x83)
		{
			NetworkRaceResult *result = (NetworkRaceResult *)GetResult(((RaceMessage *)message)->m_player);
			if (!result->IsOut())
				result->m_numLaps++;
		}
		else if (message->m_type == 0x84)
		{
			NetworkRaceResult *result = (NetworkRaceResult *)GetResult(((RaceValueMessage *)message)->m_player);
			if (!result->IsOut())
				result->m_lapDistance = ((RaceValueMessage *)message)->m_value;
		}
		else if (message->m_type == 0x85)
		{
			NetworkRaceResult *result = (NetworkRaceResult *)GetResult(((RaceMessage *)message)->m_player);
			if (!result->IsOut())
			{
				int lapTime = ((RaceMessage *)message)->m_time;
				result->m_lapTimes[result->m_numLapTimes] = lapTime;
				result->m_numLapTimes++;
				if (result->m_numLapTimes == g_scoringManager->m_scoring->m_numRounds)
				{
					result->m_endTime = lapTime;
					result->m_finished = true;
				}
			}
		}
		else if (message->m_type == 0x86)
		{
			NetworkRaceResult *result = (NetworkRaceResult *)GetResult(((RaceMessage *)message)->m_player);
			if (!result->IsFinished())
			{
				result->m_unkE5 = true;
				result->m_finished = true;
				result->m_endTime = ((RaceMessage *)message)->m_time;
			}
		}
		else if (message->m_type == 0x88)
		{
			for (int i = 0; i < m_numResults; i++)
			{
				int player = m_results[i]->m_index;
				if (g_race->GetPlayer(player)->m_unk4BC == ((ConnectionLostMessage *)message)->m_connection && !m_results[i]->IsFinished())
					((NetworkRaceResult *)m_results[i])->m_gone = true;
			}
		}
		message = g_network->GetRaceMessage();
	}
	if (!m_firstEndTime)
	{
		for (int i = 0; i < m_numResults; i++)
		{
			if (m_results[i]->IsFinished())
			{
				m_firstEndTime = m_results[i]->GetEndTime();
				for (int j = 0; j < m_numResults; j++)
					((NetworkRaceResult *)m_results[j])->m_timeLimit = m_firstEndTime + 60000;
				break;
			}
		}
	}
	if (m_running && !g_scoringManager->IsEveryoneFinished() && time >= m_lastSortTime + 100)
	{
		Sort();
		m_lastSortTime = time;
	}
}

// FUNCTION: FLATOUT 0x00492a00
// name: inferred - sorts the results and numbers the positions, equal results get the same one
void NetworkRaceScoring::Sort()
{
	qsort(m_results, m_numResults, sizeof(DriverResult *), SortRaceResults);
	for (int i = 0; i < m_numResults; i++)
	{
		m_results[i]->m_position = i + 1;
		if (i > 0 && m_results[i]->IsEqualTo(m_results[i - 1]))
			m_results[i]->m_position = m_results[i - 1]->m_position;
	}
}

// FUNCTION: FLATOUT 0x00492a70
// name: inferred - slot of LocalScoring::EnterHighScore 0x454920. Only sorts, there is no table for network games
void NetworkScoring::EnterHighScore()
{
	Sort();
	int index = g_race->GetLocalPlayer(0)->m_index - 1;
	DriverResult *result = NULL;
	for (int i = 0; i < m_numResults; i++)
	{
		DriverResult *candidate = m_results[i];
		if (index == candidate->m_index)
		{
			result = candidate;
			break;
		}
	}
	result->IsFinished();
}

// FUNCTION: FLATOUT 0x00492ae0
// name: inferred - deletes the results
void NetworkScoring::Free()
{
	if (m_results)
	{
		for (int i = 0; i < m_numResults; i++)
			delete m_results[i];
	}
	delete[] m_results;
	m_results = 0;
}

// FUNCTION: FLATOUT 0x00492b20
// name: inferred - as LocalScoring::Unk24, time of the race in the corner of the screen
void NetworkRaceScoring::Unk24()
{
	if (m_unk18)
		return;
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	Font *font = g_fontManager->GetFont("Ingame10");
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_color.m_value = g_palette[2];
	font->m_scaleX = scaleX;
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
	if (g_game->m_subEventType == SUBEVENTTYPE_RACE_SMASHYSMASH)
		time = 300000 - time;
	time /= 10;
	font->SetAlignment(0);
	font->DrawFormatted(4.0f * scaleX, 18.0f * scaleY, L"%02d'%02d''%02d", time / 6000, time / 100 % 60, time % 100);
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	device->Unk44();
}

// FUNCTION: FLATOUT 0x00492cc0
// name: inferred - as LocalScoring::DrawRace: position, lap and times of a driver
void NetworkRaceScoring::Draw(Player *player)
{
	RaceViewport area;
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	int driverIndex = player->m_index - 1;
	NetworkRaceResult *result = NULL;
	int i;
	for (i = 0; i < m_numResults; i++)
	{
		result = (NetworkRaceResult *)m_results[i];
		if (result->m_index == driverIndex)
			break;
	}
	int position = i + 1;
	if (!GetScreenArea(player, &area))
		return;
	device->Unk40();
	Font *font = g_fontManager->GetFont("Ingame10");
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[2];
	font->SetAlignment(0);
	font->Draw(area.m_x + 4.0f * scaleX, 48.0f * scaleY + area.m_y, 0, 0.0f, GetPhrase(0x30A));
	if (!result->IsFinished() && result->m_timeLimit && !result->m_timeLimitSent)
		font->Draw(4.0f * scaleX, 92.0f * scaleY, 0, 0.0f, GetPhrase(0x18E));
	float width = font->GetTextWidth(GetPhrase(0x30C));
	font->DrawFormatted(area.m_x + area.m_width - 16.0f * scaleX - width, 4.0f * scaleY + area.m_y, GetPhrase(0x30C));
	width = font->GetTextWidth(GetPhrase(0x30E));
	font->DrawFormatted(area.m_x + area.m_width - 16.0f * scaleX - width, 61.0f * scaleY + area.m_y, GetPhrase(0x30E));

	font = g_fontManager->GetFont("Ingame24");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	float roundsWidth = font->GetTextWidth(L"/%d", m_numRounds);
	const wchar_t *endings[4] = { L"th", L"st", L"nd", L"rd" };
	float endingWidth = font->GetTextWidth(L"%s", position <= 3 ? endings[position] : L"th");

	font = g_fontManager->GetFont("Ingame36");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[3];
	float positionWidth = font->GetTextWidth(L"%d", position);
	font->DrawFormatted(area.m_x + area.m_width - 16.0f * scaleX - (positionWidth + endingWidth + scaleX), 18.0f * scaleY + area.m_y, L"%d", position);
	int lap = result->m_numLapTimes + 1;
	if (lap > m_numRounds)
		lap = m_numRounds;
	float lapWidth = font->GetTextWidth(L"%d", lap);
	font->DrawFormatted(area.m_x + area.m_width - 16.0f * scaleX - (lapWidth + roundsWidth + 3.0f * scaleX), 75.0f * scaleY + area.m_y, L"%d", lap);

	font = g_fontManager->GetFont("Ingame24");
	font->m_color.m_value = g_palette[3];
	font->DrawFormatted(area.m_x + area.m_width - 16.0f * scaleX - roundsWidth, 87.0f * scaleY + area.m_y, L"/%d", m_numRounds);
	font->DrawFormatted(area.m_x + area.m_width - 16.0f * scaleX - endingWidth, 30.0f * scaleY + area.m_y, L"%s", position <= 3 ? endings[position] : L"th");

	int numTimes = result->m_numLapTimes == m_numRounds ? result->m_numLapTimes : result->m_numLapTimes + 1;
	int times[10];
	int best = INT_MAX;
	for (i = 0; i < numTimes; i++)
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
	font->DrawFormatted(area.m_x + timeX, area.m_y + timeY, L"%02d'%02d''%02d", time / 6000, time / 100 % 60, time % 100);
	time = (result->m_timeLimit - g_race->m_unk1E24C) / 10;
	if (!result->IsFinished() && result->m_timeLimit && !result->m_timeLimitSent)
	{
		font->m_color.m_value = g_palette[6];
		font->DrawFormatted(4.0f * scaleX, 109.0f * scaleY, L"%02d'%02d''%02d", time / 6000, time / 100 % 60, time % 100);
		font->m_color.m_value = g_palette[3];
	}
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	if (result->IsFinished())
		m_ingameMenu->DrawFinish((float)area.m_x, (float)area.m_y, (float)area.m_width, (float)area.m_height, g_race->m_unk1E24C - result->m_endTime);
	device->Unk44();
}

// FUNCTION: FLATOUT 0x00493310
// name: inferred - for a driver of this machine, tells the others about the value that 0x416e40 gives for the car and the end of the driver
void NetworkDerbyResult::Update(Player *player, RaceTrack *track, int time)
{
	if (m_finished || m_out || !player->m_unk320)
		return;
	float value = player->m_car->Unk416e40();
	if (value != m_sentValue && time <= m_timeLimit)
	{
		RaceValueMessage message(0x89, player->m_index, time, value);
		g_network->SendRaceMessage(&message);
		m_sentValue = value;
	}
	if (!m_outSent && player->m_unk33C && time <= m_timeLimit)
	{
		RaceMessage message(0x87, 5, player->m_index, time);
		g_network->SendRaceMessage(&message);
		m_outSent = true;
	}
	if (time > m_timeLimit && !m_timeLimitSent)
	{
		m_timeLimitSent = true;
		RaceMessage message(0x86, 5, player->m_index, time);
		g_network->SendRaceMessage(&message);
	}
}

// FUNCTION: FLATOUT 0x00493420
// name: inferred - back to the start
void NetworkDerbyResult::Reset()
{
	m_finished = false;
	m_out = false;
	m_outTime = 0;
	m_value = 0.0f;
	m_sentValue = 0.0f;
	m_outSent = false;
	m_gone = false;
	m_timeLimitSent = false;
	m_endTime = 0;
}

// FUNCTION: FLATOUT 0x00493440
// name: inferred - returns the member
bool NetworkDerbyResult::IsFinished()
{
	return m_finished;
}

// FUNCTION: FLATOUT 0x00493450
// name: inferred - returns the member
bool NetworkDerbyResult::IsOut()
{
	return m_out;
}

// FUNCTION: FLATOUT 0x00493460
// name: inferred - the time when the driver was out or the end of the derby
int NetworkDerbyResult::GetEndTime()
{
	if (m_outTime)
		return m_outTime;
	return m_endTime;
}

// FUNCTION: FLATOUT 0x00493470
// name: inferred - -1 when the first result is better, a driver that is still driving is better than one that is out
static int CompareDerbyResults(const void *first, const void *second)
{
	const NetworkDerbyResult *a = *(const NetworkDerbyResult *const *)first;
	const NetworkDerbyResult *b = *(const NetworkDerbyResult *const *)second;
	int result = 0;
	if (a->m_out && b->m_out)
	{
		if (a->m_outTime > b->m_outTime)
			result = -1;
		else if (a->m_outTime < b->m_outTime)
			result = 1;
	}
	else if (a->m_out)
		result = 1;
	else if (b->m_out)
		result = -1;
	else if (a->m_value < b->m_value)
		result = -1;
	else if (a->m_value > b->m_value)
		result = 1;
	return result;
}

// FUNCTION: FLATOUT 0x004934e0
// name: inferred - comparison for qsort, the start position decides when the results are equal
static int __cdecl SortDerbyResults(const void *first, const void *second)
{
	const NetworkDerbyResult *a = *(const NetworkDerbyResult *const *)first;
	const NetworkDerbyResult *b = *(const NetworkDerbyResult *const *)second;
	int result = CompareDerbyResults(first, second);
	if (!result)
		result = a->m_index < b->m_index ? -1 : 1;
	return result;
}

// FUNCTION: FLATOUT 0x00493540
// name: inferred - makes the results, a driver whose machine is gone is out from the start
void NetworkDerbyScoring::Start(int numResults, int numRounds, int takeTurns)
{
	Free();
	m_takeTurns = takeTurns;
	m_running = 1;
	m_numResults = numResults;
	m_numRounds = numRounds;
	m_lastSortTime = -100;
	m_unk18 = 0;
	SessionInfo info = g_session->GetSessionInfo();
	m_timeLimit = info.m_lapsOrTimeLimit * 60000;
	m_results = new DriverResult *[numResults];
	for (int i = 0; i < m_numResults; i++)
	{
		m_results[i] = new NetworkDerbyResult(i);
		((NetworkDerbyResult *)m_results[i])->m_timeLimit = m_timeLimit;
		if (g_session->m_players[i]->IsDisconnected())
		{
			((NetworkDerbyResult *)m_results[i])->m_out = true;
			((NetworkDerbyResult *)m_results[i])->m_finished = true;
			((NetworkDerbyResult *)m_results[i])->m_outTime = 0;
		}
	}
}

// FUNCTION: FLATOUT 0x004936b0
// name: inferred - reads the messages about the drivers and sorts the results ten times a second. The last driver that is left has won
void NetworkDerbyScoring::Update(int time)
{
	NetworkMessage *message = g_network->GetRaceMessage();
	while (message)
	{
		if (message->m_type == 0x86)
		{
			NetworkDerbyResult *result = (NetworkDerbyResult *)GetResult(((RaceMessage *)message)->m_player);
			result->m_out = false;
			result->m_endTime = m_timeLimit;
			result->m_finished = true;
		}
		else if (message->m_type == 0x89)
		{
			NetworkDerbyResult *result = (NetworkDerbyResult *)GetResult(((RaceValueMessage *)message)->m_player);
			result->m_value = ((RaceValueMessage *)message)->m_value;
		}
		else if (message->m_type == 0x87 || message->m_type == 0x88)
		{
			int endTime = 0;
			if (message->m_type == 0x87)
			{
				NetworkDerbyResult *result = (NetworkDerbyResult *)GetResult(((RaceMessage *)message)->m_player);
				endTime = ((RaceMessage *)message)->m_time;
				if (endTime <= m_timeLimit)
				{
					result->m_out = true;
					result->m_finished = true;
					result->m_outTime = endTime;
				}
			}
			else if (message->m_type == 0x88)
			{
				endTime = ((ConnectionLostMessage *)message)->m_time;
				if (endTime <= m_timeLimit)
				{
					for (int i = 0; i < m_numResults; i++)
					{
						NetworkDerbyResult *result = (NetworkDerbyResult *)m_results[i];
						int player = result->m_index;
						if (g_race->GetPlayer(player)->m_unk4BC == ((ConnectionLostMessage *)message)->m_connection)
						{
							result->m_out = true;
							result->m_finished = true;
							result->m_outTime = ((ConnectionLostMessage *)message)->m_time;
							result->m_gone = true;
						}
					}
				}
			}
			int numResults = g_scoringManager->m_scoring->m_numResults;
			for (int i = 0; i < numResults; i++)
			{
				bool last = true;
				for (int j = 0; j < numResults; j++)
				{
					if (m_results[i] != m_results[j] && !m_results[j]->IsOut())
						last = false;
				}
				if (last)
				{
					NetworkDerbyResult *result = (NetworkDerbyResult *)m_results[i];
					result->m_endTime = endTime;
					result->m_finished = true;
					break;
				}
			}
		}
		message = g_network->GetRaceMessage();
	}
	if (m_running && !g_scoringManager->IsEveryoneFinished() && time >= m_lastSortTime + 100)
	{
		Sort();
		m_lastSortTime = time;
	}
}

// FUNCTION: FLATOUT 0x00493910
// name: inferred - sorts the results and numbers the positions, equal results get the same one
void NetworkDerbyScoring::Sort()
{
	qsort(m_results, m_numResults, sizeof(DriverResult *), SortDerbyResults);
	for (int i = 0; i < m_numResults; i++)
	{
		m_results[i]->m_position = i + 1;
		if (i > 0 && m_results[i]->IsEqualTo(m_results[i - 1]))
			m_results[i]->m_position = m_results[i - 1]->m_position;
	}
}

// FUNCTION: FLATOUT 0x00493980
// name: inferred - all results back to the start
void NetworkScoring::Reset()
{
	for (int i = 0; i < m_numResults; i++)
		m_results[i]->Reset();
	m_running = 1;
	m_unk18 = 0;
	m_lastSortTime = -100;
}

// FUNCTION: FLATOUT 0x004939c0
// name: inferred - position of a driver in the derby
void NetworkDerbyScoring::Draw(Player *player)
{
	RaceViewport area;
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	int driverIndex = player->m_index - 1;
	NetworkDerbyResult *result = NULL;
	int i;
	for (i = 0; i < m_numResults; i++)
	{
		result = (NetworkDerbyResult *)m_results[i];
		if (result->m_index == driverIndex)
			break;
	}
	int position = i + 1;
	if (!GetScreenArea(player, &area))
		return;
	device->Unk40();
	Font *font = g_fontManager->GetFont("Ingame10");
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[2];
	font->SetAlignment(0);
	float width = font->GetTextWidth(GetPhrase(0x30C));
	font->DrawFormatted(area.m_x + area.m_width - 16.0f * scaleX - width, 4.0f * scaleY + area.m_y, GetPhrase(0x30C));

	font = g_fontManager->GetFont("Ingame24");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	const wchar_t *endings[4] = { L"th", L"st", L"nd", L"rd" };
	float endingWidth = font->GetTextWidth(L"%s", position <= 3 ? endings[position] : L"th");

	font = g_fontManager->GetFont("Ingame36");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[3];
	float positionWidth = font->GetTextWidth(L"%d", position);
	font->DrawFormatted(area.m_x + area.m_width - 16.0f * scaleX - (positionWidth + endingWidth + scaleX), 18.0f * scaleY + area.m_y, L"%d", position);

	font = g_fontManager->GetFont("Ingame24");
	font->m_color.m_value = g_palette[3];
	font->DrawFormatted(area.m_x + area.m_width - 16.0f * scaleX - endingWidth, 30.0f * scaleY + area.m_y, L"%s", position <= 3 ? endings[position] : L"th");
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	if (result->IsFinished() && !result->IsOut() && result->m_position != 1)
		m_ingameMenu->DrawFinish((float)area.m_x, (float)area.m_y, (float)area.m_width, (float)area.m_height, g_race->m_unk1E24C - result->m_endTime);
	device->Unk44();
}

// FUNCTION: FLATOUT 0x00493cc0
// name: inferred - as LocalScoring::Unk24, the time that is left in the corner of the screen
void NetworkDerbyScoring::Unk24()
{
	if (m_unk18)
		return;
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	Font *font = g_fontManager->GetFont("Ingame10");
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_color.m_value = g_palette[2];
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->SetAlignment(0);
	font->DrawFormatted(4.0f * scaleX, 4.0f * scaleY, GetPhrase(0x18E));
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;

	font = g_fontManager->GetFont("Ingame24");
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = g_palette[3];
	font->SetAlignment(0);
	int time = (m_timeLimit - g_race->m_unk1E24C) / 10;
	if (time > m_timeLimit / 10)
		time = m_timeLimit / 10;
	if (time < 0)
		time = 0;
	font->m_color.m_value = g_palette[6];
	font->DrawFormatted(4.0f * scaleX, 18.0f * scaleY, L"%02d'%02d''%02d", time / 6000, time / 100 % 60, time % 100);
	font->m_color.m_value = g_palette[3];
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	device->Unk44();
}

// FUNCTION: FLATOUT 0x00493ea0
// name: inferred - for a driver of this machine, tells the others about the value at Player+0x310
void NetworkDoubleSmashResult::Update(Player *player, RaceTrack *track, int time)
{
	if (m_finished || !player->m_unk320)
		return;
	float value = player->m_unk310;
	if (value != m_sentValue)
	{
		RaceValueMessage message(0x8A, player->m_index, time, value);
		g_network->SendRaceMessage(&message);
		m_sentValue = value;
	}
}

// FUNCTION: FLATOUT 0x00493f20
// name: inferred - back to the start
void NetworkDoubleSmashResult::Reset()
{
	m_finished = false;
	m_out = false;
	m_endTime = 0;
	m_sentValue = 0.0f;
}

// FUNCTION: FLATOUT 0x00493f30
// name: inferred - comparison for qsort, -1 when the first result is better. It compares the value of the first result with itself where the
// one of the second was meant
static int __cdecl CompareDoubleSmashResults(const void *first, const void *second)
{
	const NetworkDoubleSmashResult *a = *(const NetworkDoubleSmashResult *const *)first;
	const NetworkDoubleSmashResult *b = *(const NetworkDoubleSmashResult *const *)second;
	int result = 0;
	if (!a->m_out && !b->m_out)
	{
		if (a->m_finished && b->m_finished)
		{
			if (a->m_endTime < b->m_endTime)
				result = -1;
			else if (a->m_endTime > b->m_endTime)
				result = 1;
			else
			{
				if (a->m_value > a->m_value)
					result = -1;
				if (a->m_value < b->m_value)
					result = 1;
			}
		}
		else if (a->m_value > a->m_value)
			result = -1;
		else if (a->m_value < b->m_value)
			result = 1;
	}
	else
	{
		if (a->m_out)
			result = 1;
		if (b->m_out)
			result = -1;
	}
	return result;
}

// FUNCTION: FLATOUT 0x00493ff0
// name: inferred - makes the results
void NetworkDoubleSmashScoring::Start(int numResults, int numRounds, int takeTurns)
{
	Free();
	m_takeTurns = takeTurns;
	m_running = 1;
	m_numResults = numResults;
	m_numRounds = numRounds;
	m_lastSortTime = -100;
	m_unk18 = 0;
	m_results = new DriverResult *[numResults];
	for (int i = 0; i < m_numResults; i++)
		m_results[i] = new NetworkDoubleSmashResult(i);
}

// FUNCTION: FLATOUT 0x00494070
// name: inferred - reads the messages about the drivers and sorts the results ten times a second
void NetworkDoubleSmashScoring::Update(int time)
{
	NetworkMessage *message = g_network->GetRaceMessage();
	while (message)
	{
		if (message->m_type == 0x8A)
		{
			NetworkDoubleSmashResult *result = (NetworkDoubleSmashResult *)GetResult(((RaceValueMessage *)message)->m_player);
			int valueTime = ((RaceValueMessage *)message)->m_time;
			float value = ((RaceValueMessage *)message)->m_value;
			result->m_value = value;
			if (value - 0.99f >= 0.0f)
				result->m_finished = true;
			result->m_endTime = valueTime;
		}
		else if (message->m_type == 0x88)
		{
			for (int i = 0; i < m_numResults; i++)
			{
				NetworkDoubleSmashResult *result = (NetworkDoubleSmashResult *)m_results[i];
				int player = result->m_index;
				if (g_race->GetPlayer(player)->m_unk4BC == ((ConnectionLostMessage *)message)->m_connection && !result->m_finished)
				{
					result->m_out = true;
					result->m_finished = true;
				}
			}
		}
		message = g_network->GetRaceMessage();
	}
	if (m_running && !g_scoringManager->IsEveryoneFinished() && time >= m_lastSortTime + 100)
	{
		Sort();
		m_lastSortTime = time;
	}
}

// FUNCTION: FLATOUT 0x004941f0
// name: inferred - sorts the results and numbers the positions, equal results get the same one
void NetworkDoubleSmashScoring::Sort()
{
	qsort(m_results, m_numResults, sizeof(DriverResult *), CompareDoubleSmashResults);
	for (int i = 0; i < m_numResults; i++)
	{
		m_results[i]->m_position = i + 1;
		if (i > 0 && CompareDoubleSmashResults(m_results[i], m_results[i - 1]) == 0)
			m_results[i]->m_position = m_results[i - 1]->m_position;
	}
}

// FUNCTION: FLATOUT 0x00494260
// name: inferred - as LocalScoring::Unk24, time of the event in the corner of the screen
void NetworkDoubleSmashScoring::Unk24()
{
	RenderDevice *device = g_renderDevice;
	float screenWidth = (float)device->m_width;
	float scaleX = screenWidth * (1.0f / 640.0f);
	float screenHeight = (float)device->m_height;
	float scaleY = screenHeight * (1.0f / 480.0f);
	device->Unk40();
	Font *font = g_fontManager->GetFont("Ingame14");
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	float fontScaleX = screenWidth * (1.0f / 1024.0f);
	font->m_scaleX = fontScaleX;
	float fontScaleY = screenHeight * (1.0f / 768.0f);
	font->m_scaleY = fontScaleY;
	font->m_color.m_value = 0xFFFFC800;
	font->SetAlignment(0);
	font->DrawFormatted(4.0f * scaleX, 4.0f * scaleY, L"TOTAL TIME");
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;

	font = g_fontManager->GetFont("Ingame24");
	font->m_scaleX = fontScaleX;
	font->m_scaleY = fontScaleY;
	font->m_color.m_value = 0xFFFFFFFF;
	int time = g_race->m_unk1E24C / 10;
	if (time < 0)
		time = 0;
	font->SetAlignment(0);
	font->DrawFormatted(4.0f * scaleX, 18.0f * scaleY, L"%02d'%02d''%02d", time / 6000, time / 100 % 60, time % 100);
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	device->Unk44();
}

// FUNCTION: FLATOUT 0x004943e0
// name: inferred - position of a driver in the event RACE_DOUBLESMASH
void NetworkDoubleSmashScoring::Draw(Player *player)
{
	RaceViewport area;
	RenderDevice *device = g_renderDevice;
	float screenWidth = (float)device->m_width;
	float scaleX = screenWidth * (1.0f / 640.0f);
	float screenHeight = (float)device->m_height;
	float scaleY = screenHeight * (1.0f / 480.0f);
	int driverIndex = player->m_index - 1;
	int i;
	for (i = 0; i < m_numResults; i++)
	{
		if (m_results[i]->m_index == driverIndex)
			break;
	}
	int position = i + 1;
	if (!GetScreenArea(player, &area))
		return;
	device->Unk40();
	Font *font = g_fontManager->GetFont("Ingame10");
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = 0xFFFFC800;
	font->SetAlignment(0);
	float width = font->GetTextWidth(L"POSITION");
	float y = (float)area.m_y;
	float right = (float)(area.m_x + area.m_width);
	font->DrawFormatted(right - 4.0f * scaleX - width, 4.0f * scaleY + y, L"POSITION");

	font = g_fontManager->GetFont("Ingame36");
	float fontScaleX = screenWidth * (1.0f / 1024.0f);
	font->m_scaleX = fontScaleX;
	float fontScaleY = screenHeight * (1.0f / 768.0f);
	font->m_scaleY = fontScaleY;
	font->m_color.m_value = 0xFFFFFFFF;
	float x = right - 53.0f * scaleX;
	font->DrawFormatted(x, 14.0f * scaleY + y, L"%d", position);
	width = font->GetTextWidth(L"%d", position);

	font = g_fontManager->GetFont("Ingame24");
	font->m_scaleX = fontScaleX;
	font->m_scaleY = fontScaleY;
	font->m_color.m_value = 0xFFFFFFFF;
	const wchar_t *endings[4] = { L"th", L"st", L"nd", L"rd" };
	font->DrawFormatted(x + width, 24.0f * scaleY + y, L"%s", position <= 3 ? endings[position] : L"th");
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	device->Unk44();
}

// FUNCTION: FLATOUT 0x00494620
// name: inferred - finds the result of a driver, counted from 1
DriverResult *NetworkScoring::GetResult(int number)
{
	for (int i = 0; i < m_numResults; i++)
	{
		DriverResult *result = m_results[i];
		if (result->m_index == number - 1)
			return result;
	}
	return NULL;
}
