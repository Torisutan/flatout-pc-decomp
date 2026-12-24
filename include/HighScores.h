// Best results of each level.
// File name: inferred (0x4468e0 enters a result).
#ifndef HIGHSCORES_H
#define HIGHSCORES_H

#include <stddef.h>

// name: inferred - 0x34 bytes, 0x4468e0 copies 13 double words
struct HighScore
{
	wchar_t m_name[16];		// +0x00, length not proven
	char m_car;				// +0x20, script number of the car, counted from 1 (0x454920)
	int m_time;				// +0x24, 0 is an empty entry
	int m_score;			// +0x28, for stunt events
	int m_unk2C;			// +0x2C
	int m_set;				// +0x30, 1 once a result was entered
};

// name: inferred - the first table is saved with the player, the second one with the options
class HighScores
{
public:
	// name: inferred - expanded in 0x43d250
	HighScores()
	{
		m_changed = false;
		Reset();
	}
	void Reset();								// 0x004462b0
	void ReadArcade(const unsigned char *data);	// 0x00446840
	void WriteArcade(unsigned char *data);		// 0x00446890
	int Add(HighScore *score, int level, unsigned char car);

	HighScore m_career[80];	// +0x0000
	HighScore m_arcade[80];	// +0x1040
	bool m_changed;			// +0x2080
};

#endif
