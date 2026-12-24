// Command line of the game, handed on to the scripts.
// File name: inferred - 0x4d98c0 puts the options in the global table "CommandLine".
#ifndef COMMANDLINE_H
#define COMMANDLINE_H

#include <algorithm>
#include <iterator>
#include <string.h>
#include "GameString.h"

enum
{
	MAX_COMMAND_LINE_OPTIONS = 1024	// name: inferred - distance between the two arrays
};

char LowerCaseLetter(unsigned char c);	// 0x004d90f0

// name: inferred - copy in lower case, expanded in 0x4d9af0
// evidence: 0x004d9af0 expands it, far above the limit of the compiler, and destroys its text before the loop; only likely: a plain form that matches replaces it
__forceinline String ToLowerCase(const String &text)
{
	String lower;
	unsigned int length = text.size();
	lower.reserve(length);
	std::transform(text.begin(), text.begin() + length, std::back_inserter(lower), LowerCaseLetter);
	return lower;
}

// name: string - "CommandLine" 0x664fa4 is the table with the same contents
class CommandLine
{
public:
	// name: inferred - constructor and destructor, expanded in 0x4a6f30
	CommandLine(const char *text)
	{
		m_numOptions = 0;
		m_text = NULL;
		memset(m_values, 0, sizeof(m_values));
		Parse(text);
	}
	~CommandLine() { delete[] m_text; }

	void Parse(const char *text);	// 0x004d98c0
	int Find(const String &name) const;	// 0x004d9af0, index of an option or -1

	int m_numOptions;								// +0x0000
	char *m_names[MAX_COMMAND_LINE_OPTIONS];		// +0x0004
	char *m_values[MAX_COMMAND_LINE_OPTIONS];		// +0x1004, NULL for an option without "="
	char *m_text;									// +0x2004, names and values point into it
};

// 0x4d9af0 changes names to lower case with it:
// INSTANCE: FLATOUT 0x004d9db0 ??$transform@Vconst_iterator@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@V?$back_insert_iterator@V?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@@3@P6ADE@Z@std@@YA?AV?$back_insert_iterator@V?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@@0@Vconst_iterator@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@0@0V10@P6ADE@Z@Z

extern CommandLine *g_commandLine;	// 0x006bffbc

#endif
