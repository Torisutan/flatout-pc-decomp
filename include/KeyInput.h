// A pressed key, passed from the keyboard hook to the windows.
// File name: inferred (the key queue of the input devices and the window events carry the same structure).
#ifndef KEYINPUT_H
#define KEYINPUT_H

// name: inferred - pressed key as the keyboard hook 0x4fb170 reports it
struct KeyInput
{
	int m_character;		// +0x00
	int m_key;				// +0x04, virtual key code
	int m_flags;			// +0x08, lParam of the hook
};

#endif
