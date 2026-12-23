// The texts shown to the player, by number.
// File name: inferred (0x43aae0 and 0x4420a0 are registered as the script function "GetPhrase").
#ifndef PHRASES_H
#define PHRASES_H

// name: inferred - one text of the table
struct Phrase
{
	const wchar_t *m_text;	// +0x00
	int m_unk4;				// +0x04
};

// name: inferred - number of texts, then the texts themselves (0x43aac0 checks the number and steps by 8 bytes)
struct PhraseTable
{
	unsigned int m_count;	// +0x00
	Phrase m_phrases[1];	// +0x04
};

// name: inferred - texts that code asks for by number, named after their use there
enum
{
	PHRASE_EMPTY_SLOT = 0x101,	// name of a slot without a saved game (0x4458c0)
	PHRASE_METERS = 0x30F,
	PHRASE_POINTS = 0x310
};

// name: inferred - names of the languages, numbered like the files with their texts
struct LanguageNames
{
	int m_count;				// +0x00, 0x43a740 changes that many offsets to pointers
	const wchar_t *m_names[1];	// +0x04
};

extern LanguageNames *g_languageNames;	// 0x006bffc8
extern PhraseTable *g_phrases;			// 0x006bffcc
extern const wchar_t *g_missingPhrase;	// 0x0068bbdc

// FUNCTION: FLATOUT 0x0043aac0
// name: string - "GetPhrase" 0x4420a0 is this function for scripts
inline const wchar_t *GetPhrase(unsigned int index)
{
	if (g_phrases && index < g_phrases->m_count)
		return g_phrases->m_phrases[index].m_text;
	return g_missingPhrase;
}

void LoadLanguageNames();		// 0x0043a740
void LoadPhrases(int language);	// 0x0043a8c0
void RegisterPhraseFunctions();	// 0x0043a850

#endif
