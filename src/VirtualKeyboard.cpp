// Window with a keyboard of letters for players without a real one.
// File name: string - "VirtualKeyboard" 0x665208 is the class name of the scripts.
#include "VirtualKeyboard.h"
#include "InputHandler.h"
#include "PlayerProfile.h"
#include "Sound.h"
#include <math.h>
#include <string.h>

const luaL_reg g_virtualKeyboardFunctions[] = { { NULL, NULL } };
const char *VirtualKeyboard::s_className;
int VirtualKeyboard::s_ownedByScripts = 1;
CheatCode g_cheatCodes[3] =
{
	{ L"GIVEALL", 0 },
	{ L"GIVECASH", 0 },
	{ L"RAGDOLL", 0 }
};
const wchar_t *g_doneKeyText = L"DONE";
const wchar_t *g_deleteKeyText = L"DELETE";
const wchar_t *g_accentsKeyText = L"ACCENTS";
const wchar_t *g_lettersKeyText = L"ALPHABET";

// FUNCTION: FLATOUT 0x004d9eb0
// name: inferred - registers the class "VirtualKeyboard" 0x665208
void VirtualKeyboard::Register(lua_State *L)
{
	s_className = "VirtualKeyboard";
	RegisterLuaClass(L, s_className, CreateObject<VirtualKeyboard>, DestroyObject<VirtualKeyboard>);
	AddClassFunctions(L, s_className, g_windowFunctions);
	AddClassFunctions(L, s_className, g_virtualKeyboardFunctions);
}

// FUNCTION: FLATOUT 0x004d9f60
// name: inferred - constructor, stores the virtual table 0x664fb0
VirtualKeyboard::VirtualKeyboard(lua_State *L) : Window(WINDOW_VIRTUALKEYBOARD)
{
	s_ownedByScripts = 0;
	m_font = NULL;
	m_unkEC |= 4;
	Init(L);
}

// FUNCTION: FLATOUT 0x004da020
// name: inferred - slot 0x40 of the window table
void VirtualKeyboard::AttachResource(Resource *resource)
{
	if (resource->m_type == RESOURCE_FONT)
		m_font = resource;
}

// FUNCTION: FLATOUT 0x004da040
// name: inferred - slot 0x44 of the window table
void VirtualKeyboard::FreeResource(Resource *resource)
{
	if (m_font == resource)
		m_font = NULL;
}

// FUNCTION: FLATOUT 0x004da060
// name: inferred - slot 0x94 of the window table
void VirtualKeyboard::OnInit()
{
	m_text = g_windowManager->m_textInput;
	m_length = m_text.size();
	m_unk414 = 20;
	m_row = 0;
	m_column = 0;
	m_numRows = KEYBOARD_ROWS;
	m_numColumns = KEYBOARD_COLUMNS;
	m_unk400 = 0;
	m_unk40C = 0;
	m_unk404 = 0;
	SetLetters();
	m_row = 0;
	m_column = 10;
	m_time = 1.0f;
	Window::OnInit();

	WindowManager *manager = g_windowManager;
	m_keyImage = manager->FindResourceByName("nappi");
	m_keyImageSelected = manager->FindResourceByName("nappi_HL");
	m_wideKeyImage = manager->FindResourceByName("isonappi");
	m_wideKeyImageSelected = manager->FindResourceByName("isonappi_HL");
	m_spaceImage = manager->FindResourceByName("spacebar");
	m_spaceImageSelected = manager->FindResourceByName("spacebar_HL");
	m_arrowImage = manager->FindResourceByName("nuolinappi");
	m_arrowImageSelected = manager->FindResourceByName("nuolinappi_HL");
	m_nameImage = manager->FindResourceByName("nimi");
}

// FUNCTION: FLATOUT 0x004da1a0
// name: inferred - slot 0x5C of the window table, only takes the buttons of the controllers
bool VirtualKeyboard::OnKeyPressed(int character, int key, int flags)
{
	if (character == 0)
		HandleKey(key);
	return true;
}

// FUNCTION: FLATOUT 0x004da1c0
// name: inferred - slot 0x60 of the window table
bool VirtualKeyboard::OnKeyReleased(int character, int key, int flags)
{
	return true;
}

// FUNCTION: FLATOUT 0x004da1d0
// name: inferred - slot 0x54 of the window table
void VirtualKeyboard::Draw(unsigned int layer)
{
	if (!Window::DrawBackground(layer))
	{
		Window::Draw(layer);
		return;
	}
	DrawKeys();
	Window::Draw(layer);
}

// FUNCTION: FLATOUT 0x004da200
// name: inferred - moves the selection or presses the selected key
void VirtualKeyboard::HandleKey(int key)
{
	switch (key)
	{
	case BUTTON_SELECT:
		StartMenuSound(2);
		WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onEscape", 0));
		break;
	case BUTTON_START:
		StartMenuSound(1);
		PressKey(m_column, m_row);
		break;
	case BUTTON_LEFT:
		StartMenuSound(0);
		m_column = GetPreviousColumn(m_column);
		break;
	case BUTTON_RIGHT:
		StartMenuSound(0);
		m_column = GetNextColumn(m_column);
		break;
	case BUTTON_UP:
		StartMenuSound(0);
		m_row--;
		if (m_row < 0)
		{
			if (m_layout == LAYOUT_ACCENTS)
				m_row = m_numRows - 2;
			else
				m_row = m_numRows - 1;
		}
		if (GetKey(m_row, m_column).m_code == KEY_NONE)
			m_column = GetPreviousColumn(m_column);
		break;
	case BUTTON_DOWN:
		StartMenuSound(0);
		m_row++;
		if (m_layout == LAYOUT_ACCENTS && m_row >= m_numRows - 1)
			m_row = 0;
		if (m_row >= m_numRows)
			m_row = 0;
		if (GetKey(m_row, m_column).m_code == KEY_NONE)
			m_column = GetPreviousColumn(m_column);
		break;
	}
}

// FUNCTION: FLATOUT 0x004da3b0
// name: inferred - adds the character of the key to the text or does what the code of the key stands for
void VirtualKeyboard::PressKey(int column, int row)
{
	KeyboardKey key = GetKey(row, column);
	switch (key.m_code)
	{
	case KEY_NONE:
		break;
	case KEY_LETTERS:
		SetLetters();
		break;
	case KEY_ACCENTS:
		SetAccents();
		break;
	case KEY_DELETE:
		if (m_length > 0)
		{
			m_text.erase(m_length - 1, 1);
			m_length--;
		}
		break;
	case KEY_SPACE:
		if (m_length < MAX_KEYBOARD_TEXT)
		{
			m_text.insert(m_length, L" ");
			m_length++;
		}
		break;
	case KEY_DONE:
		WindowManager::Get()->m_textInput = m_text;
		WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onAction", 0));
		break;
	default:
		if (m_length < MAX_KEYBOARD_TEXT)
		{
			if (key.m_text)
				m_text.insert(m_length, key.m_text);
			m_length++;
			CheckCheatCodes();
		}
		break;
	}
}

// FUNCTION: FLATOUT 0x004da520
// name: inferred - compares the text with "GIVEALL", "GIVECASH" and "RAGDOLL", each works once
void VirtualKeyboard::CheckCheatCodes()
{
	for (int i = 0; i < 3; i++)
	{
		if (!g_cheatCodes[i].m_used && m_text == g_cheatCodes[i].m_text && g_unk6C0064)
		{
			g_unk6C0064(i);
			StartMenuSound(3);
			g_cheatCodes[i].m_used = 1;
			m_text = L"";
			m_length = 0;
		}
	}
}

// FUNCTION: FLATOUT 0x004da5b0
// name: inferred - draws the text, the keys and a blinking cursor
void VirtualKeyboard::DrawKeys()
{
	if (!m_font)
		return;

	m_time = g_windowManager->m_timer.m_time * 0.001f;
	WindowArea area;
	Font *font = m_font->m_renderer;
	float scaleX = font->m_scaleX;
	float scaleY = font->m_scaleY;
	font->m_scaleX = g_textScaleX;
	font->m_scaleY = g_textScaleY;
	font->m_flags &= ~3;

	float originX = m_area.m_position.x;
	float originY = m_area.m_position.y;
	Vector2 position = GetScreenPosition();
	position.x = 215.0f - position.x + originX;
	position.y = 170.0f - position.y + originY;
	area.m_position.x = position.x;
	area.m_position.y = position.y;
	area.m_size.x = m_nameImage->GetWidth();
	area.m_size.y = m_nameImage->GetHeight();
	m_nameImage->Draw(area, NULL, 1.0f, 1.0f);
	font->Draw((position.x + 9.0f) * g_textScaleX, (position.y + 2.0f) * g_textScaleY, 0, 0, m_text.c_str());

	area.m_position.y = m_nameImage->GetHeight() + g_textScaleY * 4.0f + originY;
	int previous = 0;
	for (int row = 0; row < KEYBOARD_ROWS; row++)
	{
		area.m_position.x = originX;
		for (int column = 0; column < KEYBOARD_COLUMNS; column++)
		{
			KeyboardKey key = m_keys[row][column];
			if (key.m_code == KEY_NONE)
			{
				area.m_position.x += 34.0f;
			}
			else if (key.m_code != previous)
			{
				int selected = 0;
				float width = key.m_width * 26.0f + (key.m_width - 1) * 8.0f;
				area.m_size.x = width;
				area.m_size.y = 26.0f;
				if (row == m_row && column == m_column)
					selected = 1;

				Resource *image;
				switch (key.m_code)
				{
				case KEY_LETTERS:
				case KEY_ACCENTS:
				case KEY_DELETE:
				case KEY_DONE:
					image = selected ? m_wideKeyImageSelected : m_wideKeyImage;
					break;
				case KEY_SPACE:
					image = selected ? m_spaceImageSelected : m_spaceImage;
					break;
				default:
					image = selected ? m_keyImageSelected : m_keyImage;
					break;
				}
				image->Draw(area, NULL, 1.0f, 1.0f);

				if (key.m_text)
				{
					WindowArea textArea = area;
					textArea.m_position = Vector2(0.0f, 0.0f);
					font->GetTextSize(key.m_text, &textArea.m_position.x, &textArea.m_position.y, 0);
					float scaledWidth = width * g_textScaleX;
					textArea.m_position.x = g_textScaleX * area.m_position.x + (scaledWidth * 0.5f - textArea.m_position.x * 0.5f);
					float scaledHeight = 26.0f * g_textScaleY;
					textArea.m_position.y = g_textScaleY * area.m_position.y + (scaledHeight * 0.5f - textArea.m_position.y * 0.5f);
					font->Draw(textArea.m_position.x, textArea.m_position.y, 0, 0, key.m_text);
				}
				area.m_position.x += key.m_width * 34.0f;
				previous = key.m_code;
			}
		}
		area.m_position.y += area.m_size.y + 4.0f;
	}

	if (fmodf(m_time, 2.0f) < 1.0f)
	{
		wchar_t text[MAX_KEYBOARD_TEXT + 1];
		m_text.copy(text, m_length);
		text[m_length] = 0;
		float width = 0.0f;
		float height = 0.0f;
		font->GetTextSize(text, &width, &height, 0);
		Color white(255, 255, 255, 255);
		area.m_size.x = 2.0f;
		area.m_position.x = width / g_textScaleX + position.x + 9.0f;
		area.m_position.y = position.y + 4.0f;
		area.m_size.y = font->m_lineHeight / g_textScaleY * font->m_scaleY - 5.0f;
		DrawRectangle(area, &white);
	}
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
}

// FUNCTION: FLATOUT 0x004daaa0
// name: inferred - digits and the letters from A to Z
void VirtualKeyboard::SetLetters()
{
	int column = m_column;
	int row = m_row;
	m_column = 0;
	m_row = 0;
	m_layout = LAYOUT_LETTERS;
	m_unk128 = 0;
	memset(m_keys, 0, sizeof(m_keys));

	SetKey('A', L"1", 1);
	m_column++;
	SetKey('B', L"2", 1);
	m_column++;
	SetKey('C', L"3", 1);
	m_column++;
	SetKey('D', L"4", 1);
	m_column++;
	SetKey('E', L"5", 1);
	m_column++;
	SetKey('F', L"6", 1);
	m_column++;
	SetKey('G', L"7", 1);
	m_column++;
	SetKey('H', L"8", 1);
	m_column++;
	SetKey('I', L"9", 1);
	m_column++;
	SetKey('J', L"0", 1);
	m_column++;
	SetKey(KEY_DELETE, g_deleteKeyText, 5);
	m_row++;
	m_column = 0;
	SetKey('A', L"A", 1);
	m_column++;
	SetKey('B', L"B", 1);
	m_column++;
	SetKey('C', L"C", 1);
	m_column++;
	SetKey('D', L"D", 1);
	m_column++;
	SetKey('E', L"E", 1);
	m_column++;
	SetKey('F', L"F", 1);
	m_column++;
	SetKey('G', L"G", 1);
	m_column++;
	SetKey('H', L"H", 1);
	m_column++;
	SetKey('I', L"I", 1);
	m_column++;
	SetKey('J', L"J", 1);
	m_column++;
	SetKey(KEY_DONE, g_doneKeyText, 5);
	m_row++;
	m_column = 0;
	SetKey('K', L"K", 1);
	m_column++;
	SetKey('L', L"L", 1);
	m_column++;
	SetKey('M', L"M", 1);
	m_column++;
	SetKey('N', L"N", 1);
	m_column++;
	SetKey('O', L"O", 1);
	m_column++;
	SetKey('P', L"P", 1);
	m_column++;
	SetKey('Q', L"Q", 1);
	m_column++;
	SetKey('R', L"R", 1);
	m_column++;
	SetKey('S', L"S", 1);
	m_column++;
	SetKey('T', L"T", 1);
	m_column++;
	SetKey(KEY_ACCENTS, g_accentsKeyText, 5);
	m_row++;
	m_column = 0;
	SetKey('U', L"U", 1);
	m_column++;
	SetKey('V', L"V", 1);
	m_column++;
	SetKey('W', L"W", 1);
	m_column++;
	SetKey('X', L"X", 1);
	m_column++;
	SetKey('Y', L"Y", 1);
	m_column++;
	SetKey('Z', L"Z", 1);
	m_column++;
	SetKey(KEY_NONE, NULL, 1);
	m_column++;
	SetKey(KEY_NONE, NULL, 1);
	m_column++;
	SetKey(KEY_NONE, NULL, 1);
	m_column++;
	SetKey(KEY_NONE, NULL, 1);

	m_row = row;
	m_column = column;
}

// FUNCTION: FLATOUT 0x004dba90
// name: inferred - letters with accents, the original has the text of 0xC4 for the code 0xC3 too
void VirtualKeyboard::SetAccents()
{
	int column = m_column;
	int row = m_row;
	m_layout = LAYOUT_ACCENTS;
	m_unk128 = 2;
	m_column = 0;
	m_row = 0;
	memset(m_keys, 0, sizeof(m_keys));

	SetKey(0xC0, L"\xC0", 1);
	m_column++;
	SetKey(0xC1, L"\xC1", 1);
	m_column++;
	SetKey(0xC2, L"\xC2", 1);
	m_column++;
	SetKey(0xC3, L"\xC4", 1);
	m_column++;
	SetKey(0xC4, L"\xC4", 1);
	m_column++;
	SetKey(0xC5, L"\xC5", 1);
	m_column++;
	SetKey(0xC6, L"\xC6", 1);
	m_column++;
	SetKey(0xC7, L"\xC7", 1);
	m_column++;
	SetKey(0xC8, L"\xC8", 1);
	m_column++;
	SetKey(0xC9, L"\xC9", 1);
	m_column++;
	SetKey(KEY_DELETE, g_deleteKeyText, 5);
	m_row++;
	m_column = 0;
	SetKey(0xCA, L"\xCA", 1);
	m_column++;
	SetKey(0xCB, L"\xCB", 1);
	m_column++;
	SetKey(0xCC, L"\xCC", 1);
	m_column++;
	SetKey(0xCD, L"\xCD", 1);
	m_column++;
	SetKey(0xCE, L"\xCE", 1);
	m_column++;
	SetKey(0xCF, L"\xCF", 1);
	m_column++;
	SetKey(0xD1, L"\xD1", 1);
	m_column++;
	SetKey(0xD2, L"\xD2", 1);
	m_column++;
	SetKey(0xD3, L"\xD3", 1);
	m_column++;
	SetKey(0xD4, L"\xD4", 1);
	m_column++;
	SetKey(KEY_DONE, g_doneKeyText, 5);
	m_row++;
	m_column = 0;
	SetKey(0xD5, L"\xD5", 1);
	m_column++;
	SetKey(0xD6, L"\xD6", 1);
	m_column++;
	SetKey(0xD8, L"\xD8", 1);
	m_column++;
	SetKey(0xD9, L"\xD9", 1);
	m_column++;
	SetKey(0xDA, L"\xDA", 1);
	m_column++;
	SetKey(0xDB, L"\xDB", 1);
	m_column++;
	SetKey(0xDC, L"\xDC", 1);
	m_column++;
	SetKey(0xDD, L"\xDD", 1);
	m_column++;
	SetKey(0xDF, L"\xDF", 1);
	m_column++;
	SetKey(KEY_NONE, NULL, 1);
	m_column++;
	SetKey(KEY_LETTERS, g_lettersKeyText, 5);
	m_row++;
	m_column = 0;
	SetKey(KEY_NONE, NULL, 1);
	m_column++;
	SetKey(KEY_NONE, NULL, 1);
	m_column++;
	SetKey(KEY_NONE, NULL, 1);
	m_column++;
	SetKey(KEY_NONE, NULL, 1);
	m_column++;
	SetKey(KEY_NONE, NULL, 1);
	m_column++;
	SetKey(KEY_NONE, NULL, 1);
	m_column++;
	SetKey(KEY_NONE, NULL, 1);
	m_column++;
	SetKey(KEY_NONE, NULL, 1);
	m_column++;
	SetKey(KEY_NONE, NULL, 1);
	m_column++;
	SetKey(KEY_NONE, NULL, 1);

	m_row = row;
	m_column = column;
}

// FUNCTION: FLATOUT 0x004dca40
// name: inferred - next key on the left that is not the same key, starts again at the right end
int VirtualKeyboard::GetPreviousColumn(int column) const
{
	int previous = column - 1;
	int code = GetKey(m_row, column).m_code;
	if (previous < 0)
		previous = KEYBOARD_COLUMNS - 1;
	while ((m_keys[m_row][previous].m_code == KEY_NONE || m_keys[m_row][previous].m_code == code) && previous != column)
	{
		if (m_keys[m_row][previous].m_code == KEY_NONE)
			previous--;
		else
			previous -= m_keys[m_row][previous].m_width;
		if (previous < 0)
			previous = KEYBOARD_COLUMNS - 1;
	}
	return previous;
}

// FUNCTION: FLATOUT 0x004dca90
// name: inferred - next key on the right that is not the same key, starts again at the left end
int VirtualKeyboard::GetNextColumn(int column) const
{
	int next = column + 1;
	int code = GetKey(m_row, column).m_code;
	if (next >= KEYBOARD_COLUMNS)
		next = 0;
	while ((m_keys[m_row][next].m_code == KEY_NONE || m_keys[m_row][next].m_code == code) && next != column)
	{
		if (m_keys[m_row][next].m_code == KEY_NONE)
			next++;
		else
			next += m_keys[m_row][next].m_width;
		if (next >= KEYBOARD_COLUMNS)
			next = 0;
	}
	return next;
}
