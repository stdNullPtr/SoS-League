#pragma once
#include "Utils.h"
#include <thread>
#include <cstdint>
#include <Windows.h>

#define VK_0    48
#define VK_1    49
#define VK_2    50
#define VK_3    51
#define VK_4    52
#define VK_5    53
#define VK_6    54
#define VK_7    55
#define VK_8    56
#define VK_9    57
#define VK_A    65
#define VK_B    66
#define VK_C    67
#define VK_D    68
#define VK_E    69
#define VK_F    70
#define VK_G    71
#define VK_H    72
#define VK_I    73
#define VK_J    74
#define VK_K    75
#define VK_L    76
#define VK_M    77
#define VK_N    78
#define VK_O    79
#define VK_P    80
#define VK_Q    81
#define VK_R    82
#define VK_S    83
#define VK_T    84
#define VK_U    85
#define VK_V    86
#define VK_W    87
#define VK_X    88
#define VK_Y    89
#define VK_Z    90

namespace scan_codes
{
    constexpr uint32_t KEYBOARD_ESCAPE{ 0x01 }; //
    constexpr uint32_t KEYBOARD_1{ 0x02 }; //
    constexpr uint32_t KEYBOARD_2{ 0x03 }; //
    constexpr uint32_t KEYBOARD_3{ 0x04 }; //
    constexpr uint32_t KEYBOARD_4{ 0x05 }; //
    constexpr uint32_t KEYBOARD_5{ 0x06 }; //
    constexpr uint32_t KEYBOARD_6{ 0x07 }; //
    constexpr uint32_t KEYBOARD_7{ 0x08 }; //
    constexpr uint32_t KEYBOARD_8{ 0x09 }; //
    constexpr uint32_t KEYBOARD_9{ 0x0A }; //
    constexpr uint32_t KEYBOARD_0{ 0x0B }; //
    constexpr uint32_t KEYBOARD_MINUS{ 0x0C }; // (* - on main keyboard *)
    constexpr uint32_t KEYBOARD_EQUALS{ 0x0D }; //
    constexpr uint32_t KEYBOARD_BACK{ 0x0E }; // (* backspace *)
    constexpr uint32_t KEYBOARD_TAB{ 0x0F }; //
    constexpr uint32_t KEYBOARD_Q{ 0x10 }; //
    constexpr uint32_t KEYBOARD_W{ 0x11 }; //
    constexpr uint32_t KEYBOARD_E{ 0x12 }; //
    constexpr uint32_t KEYBOARD_R{ 0x13 }; //
    constexpr uint32_t KEYBOARD_T{ 0x14 }; //
    constexpr uint32_t KEYBOARD_Y{ 0x15 }; //
    constexpr uint32_t KEYBOARD_U{ 0x16 }; //
    constexpr uint32_t KEYBOARD_I{ 0x17 }; //
    constexpr uint32_t KEYBOARD_O{ 0x18 }; //
    constexpr uint32_t KEYBOARD_P{ 0x19 }; //
    constexpr uint32_t KEYBOARD_LBRACKET{ 0x1A }; //
    constexpr uint32_t KEYBOARD_RBRACKET{ 0x1B }; //
    constexpr uint32_t KEYBOARD_RETURN{ 0x1C }; // (* Enter on main keyboard *)
    constexpr uint32_t KEYBOARD_LCONTROL{ 0x1D }; //
    constexpr uint32_t KEYBOARD_A{ 0x1E }; //
    constexpr uint32_t KEYBOARD_S{ 0x1F }; //
    constexpr uint32_t KEYBOARD_D{ 0x20 }; //
    constexpr uint32_t KEYBOARD_F{ 0x21 }; //
    constexpr uint32_t KEYBOARD_G{ 0x22 }; //
    constexpr uint32_t KEYBOARD_H{ 0x23 }; //
    constexpr uint32_t KEYBOARD_J{ 0x24 }; //
    constexpr uint32_t KEYBOARD_K{ 0x25 }; //
    constexpr uint32_t KEYBOARD_L{ 0x26 }; //
    constexpr uint32_t KEYBOARD_SEMICOLON{ 0x27 }; //
    constexpr uint32_t KEYBOARD_APOSTROPHE{ 0x28 }; //
    constexpr uint32_t KEYBOARD_GRAVE{ 0x29 }; // (* accent grave *)
    constexpr uint32_t KEYBOARD_LSHIFT{ 0x2A }; //
    constexpr uint32_t KEYBOARD_BACKSLASH{ 0x2B }; //
    constexpr uint32_t KEYBOARD_Z{ 0x2C }; //
    constexpr uint32_t KEYBOARD_X{ 0x2D }; //
    constexpr uint32_t KEYBOARD_C{ 0x2E }; //
    constexpr uint32_t KEYBOARD_V{ 0x2F }; //
    constexpr uint32_t KEYBOARD_B{ 0x30 }; //
    constexpr uint32_t KEYBOARD_N{ 0x31 }; //
    constexpr uint32_t KEYBOARD_M{ 0x32 }; //
    constexpr uint32_t KEYBOARD_COMMA{ 0x33 }; //
    constexpr uint32_t KEYBOARD_PERIOD{ 0x34 }; // (* . on main keyboard *)
    constexpr uint32_t KEYBOARD_SLASH{ 0x35 }; // (* / on main keyboard *)
    constexpr uint32_t KEYBOARD_RSHIFT{ 0x36 }; //
    constexpr uint32_t KEYBOARD_MULTIPLY{ 0x37 }; // (* * on numeric keypad *)
    constexpr uint32_t KEYBOARD_LMENU{ 0x38 }; // (* left Alt *)
    constexpr uint32_t KEYBOARD_SPACE{ 0x39 }; //
    constexpr uint32_t KEYBOARD_CAPITAL{ 0x3A }; //
    constexpr uint32_t KEYBOARD_F1{ 0x3B }; //
    constexpr uint32_t KEYBOARD_F2{ 0x3C }; //
    constexpr uint32_t KEYBOARD_F3{ 0x3D }; //
    constexpr uint32_t KEYBOARD_F4{ 0x3E }; //
    constexpr uint32_t KEYBOARD_F5{ 0x3F }; //
    constexpr uint32_t KEYBOARD_F6{ 0x40 }; //
    constexpr uint32_t KEYBOARD_F7{ 0x41 }; //
    constexpr uint32_t KEYBOARD_F8{ 0x42 }; //
    constexpr uint32_t KEYBOARD_F9{ 0x43 }; //
    constexpr uint32_t KEYBOARD_F10{ 0x44 }; //
    constexpr uint32_t KEYBOARD_NUMLOCK{ 0x45 }; //
    constexpr uint32_t KEYBOARD_SCROLL{ 0x46 }; // (* Scroll Lock *)
    constexpr uint32_t KEYBOARD_NUMPAD7{ 0x47 }; //
    constexpr uint32_t KEYBOARD_NUMPAD8{ 0x48 }; //
    constexpr uint32_t KEYBOARD_NUMPAD9{ 0x49 }; //
    constexpr uint32_t KEYBOARD_SUBTRACT{ 0x4A }; // (* - on numeric keypad *)
    constexpr uint32_t KEYBOARD_NUMPAD4{ 0x4B }; //
    constexpr uint32_t KEYBOARD_NUMPAD5{ 0x4C }; //
    constexpr uint32_t KEYBOARD_NUMPAD6{ 0x4D }; //
    constexpr uint32_t KEYBOARD_ADD{ 0x4E }; // (* + on numeric keypad *)
    constexpr uint32_t KEYBOARD_NUMPAD1{ 0x4F }; //
    constexpr uint32_t KEYBOARD_NUMPAD2{ 0x50 }; //
    constexpr uint32_t KEYBOARD_NUMPAD3{ 0x51 }; //
    constexpr uint32_t KEYBOARD_NUMPAD0{ 0x52 }; //
    constexpr uint32_t KEYBOARD_DECIMAL{ 0x53 }; // (* . on numeric keypad *)
    constexpr uint32_t KEYBOARD_OEM_102{ 0x56 }; // (* < > | on UK/Germany keyboards *)
    constexpr uint32_t KEYBOARD_F11{ 0x57 }; //
    constexpr uint32_t KEYBOARD_F12{ 0x58 }; //
    constexpr uint32_t KEYBOARD_F13{ 0x64 }; // (* (NEC PC98) *)
    constexpr uint32_t KEYBOARD_F14{ 0x65 }; // (* (NEC PC98) *)
    constexpr uint32_t KEYBOARD_F15{ 0x66 }; // (* (NEC PC98) *)
    constexpr uint32_t KEYBOARD_KANA{ 0x70 }; // (* (Japanese keyboard) *)
    constexpr uint32_t KEYBOARD_ABNT_C1{ 0x73 }; // (* / ? on Portugese (Brazilian) keyboards *)
    constexpr uint32_t KEYBOARD_CONVERT{ 0x79 }; // (* (Japanese keyboard) *)
    constexpr uint32_t KEYBOARD_NOCONVERT{ 0x7B }; // (* (Japanese keyboard) *)
    constexpr uint32_t KEYBOARD_YEN{ 0x7D }; // (* (Japanese keyboard) *)
    constexpr uint32_t KEYBOARD_ABNT_C2{ 0x7E }; // (* Numpad . on Portugese (Brazilian) keyboards *)
    constexpr uint32_t KEYBOARD_NUMPADEQUALS{ 0x8D }; // (* = on numeric keypad (NEC PC98) *)
    constexpr uint32_t KEYBOARD_PREVTRACK{ 0x90 }; // (* Previous Track (DIK_CIRCUMFLEX on Japanese keyboard) *)
    constexpr uint32_t KEYBOARD_AT{ 0x91 }; // (* (NEC PC98) *)
    constexpr uint32_t KEYBOARD_COLON{ 0x92 }; // (* (NEC PC98) *)
    constexpr uint32_t KEYBOARD_UNDERLINE{ 0x93 }; // (* (NEC PC98) *)
    constexpr uint32_t KEYBOARD_KANJI{ 0x94 }; // (* (Japanese keyboard) *)
    constexpr uint32_t KEYBOARD_STOP{ 0x95 }; // (* (NEC PC98) *)
    constexpr uint32_t KEYBOARD_AX{ 0x96 }; // (* (Japan AX) *)
    constexpr uint32_t KEYBOARD_UNLABELED{ 0x97 }; // (* (J3100) *)
    constexpr uint32_t KEYBOARD_NEXTTRACK{ 0x99 }; // (* Next Track *)
    constexpr uint32_t KEYBOARD_NUMPADENTER{ 0x9C }; // (* Enter on numeric keypad *)
    constexpr uint32_t KEYBOARD_RCONTROL{ 0x9D }; //
    constexpr uint32_t KEYBOARD_MUTE{ 0xA0 }; // (* Mute *)
    constexpr uint32_t KEYBOARD_CALCULATOR{ 0xA1 }; // (* Calculator *)
    constexpr uint32_t KEYBOARD_PLAYPAUSE{ 0xA2 }; // (* Play / Pause *)
    constexpr uint32_t KEYBOARD_MEDIASTOP{ 0xA4 }; // (* Media Stop *)
    constexpr uint32_t KEYBOARD_VOLUMEDOWN{ 0xAE }; // (* Volume - *)
    constexpr uint32_t KEYBOARD_VOLUMEUP{ 0xB0 }; // (* Volume + *)
    constexpr uint32_t KEYBOARD_WEBHOME{ 0xB2 }; // (* Web home *)
    constexpr uint32_t KEYBOARD_NUMPADCOMMA{ 0xB3 }; // (* , on numeric keypad (NEC PC98) *)
    constexpr uint32_t KEYBOARD_DIVIDE{ 0xB5 }; // (* / on numeric keypad *)
    constexpr uint32_t KEYBOARD_SYSRQ{ 0xB7 }; //
    constexpr uint32_t KEYBOARD_RMENU{ 0xB8 }; // (* right Alt *)
    constexpr uint32_t KEYBOARD_PAUSE{ 0xC5 }; // (* Pause *)
    constexpr uint32_t KEYBOARD_HOME{ 0xC7 }; // (* Home on arrow keypad *)
    constexpr uint32_t KEYBOARD_UP{ 0xC8 }; // (* UpArrow on arrow keypad *)
    constexpr uint32_t KEYBOARD_PRIOR{ 0xC9 }; // (* PgUp on arrow keypad *)
    constexpr uint32_t KEYBOARD_LEFT{ 0xCB }; // (* LeftArrow on arrow keypad *)
    constexpr uint32_t KEYBOARD_RIGHT{ 0xCD }; // (* RightArrow on arrow keypad *)
    constexpr uint32_t KEYBOARD_END{ 0xCF }; // (* End on arrow keypad *)
    constexpr uint32_t KEYBOARD_DOWN{ 0xD0 }; // (* DownArrow on arrow keypad *)
    constexpr uint32_t KEYBOARD_NEXT{ 0xD1 }; // (* PgDn on arrow keypad *)
    constexpr uint32_t KEYBOARD_INSERT{ 0xD2 }; // (* Insert on arrow keypad *)
    constexpr uint32_t KEYBOARD_DELETE{ 0xD3 }; // (* Delete on arrow keypad *)
    constexpr uint32_t KEYBOARD_LWIN{ 0xDB }; // (* Left Windows key *)
    constexpr uint32_t KEYBOARD_RWIN{ 0xDC }; // (* Right Windows key *)
    constexpr uint32_t KEYBOARD_APPS{ 0xDD }; // (* AppMenu key *)
    constexpr uint32_t KEYBOARD_POWER{ 0xDE }; // (* System Power *)
    constexpr uint32_t KEYBOARD_SLEEP{ 0xDF }; // (* System Sleep *)
    constexpr uint32_t KEYBOARD_WAKE{ 0xE3 }; // (* System Wake *)
    constexpr uint32_t KEYBOARD_WEBSEARCH{ 0xE5 }; // (* Web Search *)
    constexpr uint32_t KEYBOARD_WEBFAVORITES{ 0xE6 }; // (* Web Favorites *)
    constexpr uint32_t KEYBOARD_WEBREFRESH{ 0xE7 }; // (* Web Refresh *)
    constexpr uint32_t KEYBOARD_WEBSTOP{ 0xE8 }; // (* Web Stop *)
    constexpr uint32_t KEYBOARD_WEBFORWARD{ 0xE9 }; // (* Web Forward *)
    constexpr uint32_t KEYBOARD_WEBBACK{ 0xEA }; // (* Web Back *)
    constexpr uint32_t KEYBOARD_MYCOMPUTER{ 0xEB }; // (* My Computer *)
    constexpr uint32_t KEYBOARD_MAIL{ 0xEC }; // (* Mail *)
    constexpr uint32_t KEYBOARD_MEDIASELECT{ 0xED }; // (* Media Select *)
}

// TODO: note: windows sets a boolean flag when the input is not coming from mouse/keyboard
class InputHandler
{
public:
    static void PressKey(BYTE scanCode);
    static void PressLeftMouseButton();
    static void PressRightMouseButton();
    static void MoveMouseSmooth(const int& endX, const int& endY);
};
