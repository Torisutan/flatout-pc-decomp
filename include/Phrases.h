// The texts shown to the player, by number.
// File name: inferred (0x4420a0 is registered as the script function "GetPhrase").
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

#endif
