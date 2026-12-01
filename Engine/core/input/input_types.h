#pragma once

#include "common.h"
// #include "SDL3/SDL.h"
#include "SDL3/SDL_scancode.h"
#include "SDL3/SDL_mouse.h"

namespace ds::input {
enum class mouse_button : u8 {
    left   = SDL_BUTTON_LEFT - 1,
    middle = SDL_BUTTON_MIDDLE - 1,
    right  = SDL_BUTTON_RIGHT - 1,
    x1     = SDL_BUTTON_X1 - 1,
    x2     = SDL_BUTTON_X2 - 1,

    count  = 8
};

enum class keys : u32 {
    /*SDL_SCANCODE_UNKNOWN*/ unknown               = 0,

    /*SDL_SCANCODE_A*/ a                           = 4,
    /*SDL_SCANCODE_B*/ b                           = 5,
    /*SDL_SCANCODE_C*/ c                           = 6,
    /*SDL_SCANCODE_D*/ d                           = 7,
    /*SDL_SCANCODE_E*/ e                           = 8,
    /*SDL_SCANCODE_F*/ f                           = 9,
    /*SDL_SCANCODE_G*/ g                           = 10,
    /*SDL_SCANCODE_H*/ h                           = 11,
    /*SDL_SCANCODE_I*/ i                           = 12,
    /*SDL_SCANCODE_J*/ j                           = 13,
    /*SDL_SCANCODE_K*/ k                           = 14,
    /*SDL_SCANCODE_L*/ l                           = 15,
    /*SDL_SCANCODE_M*/ m                           = 16,
    /*SDL_SCANCODE_N*/ n                           = 17,
    /*SDL_SCANCODE_O*/ o                           = 18,
    /*SDL_SCANCODE_P*/ p                           = 19,
    /*SDL_SCANCODE_Q*/ q                           = 20,
    /*SDL_SCANCODE_R*/ r                           = 21,
    /*SDL_SCANCODE_S*/ s                           = 22,
    /*SDL_SCANCODE_T*/ t                           = 23,
    /*SDL_SCANCODE_U*/ u                           = 24,
    /*SDL_SCANCODE_V*/ v                           = 25,
    /*SDL_SCANCODE_W*/ w                           = 26,
    /*SDL_SCANCODE_X*/ x                           = 27,
    /*SDL_SCANCODE_Y*/ y                           = 28,
    /*SDL_SCANCODE_Z*/ z                           = 29,

    /*SDL_SCANCODE_1*/ key_1                       = 30,
    /*SDL_SCANCODE_2*/ key_2                       = 31,
    /*SDL_SCANCODE_3*/ key_3                       = 32,
    /*SDL_SCANCODE_4*/ key_4                       = 33,
    /*SDL_SCANCODE_5*/ key_5                       = 34,
    /*SDL_SCANCODE_6*/ key_6                       = 35,
    /*SDL_SCANCODE_7*/ key_7                       = 36,
    /*SDL_SCANCODE_8*/ key_8                       = 37,
    /*SDL_SCANCODE_9*/ key_9                       = 38,
    /*SDL_SCANCODE_0*/ key_0                       = 39,

    /*SDL_SCANCODE_RETURN*/ return_key             = 40,
    /*SDL_SCANCODE_ESCAPE*/ escape                 = 41,
    /*SDL_SCANCODE_BACKSPACE*/ backspace           = 42,
    /*SDL_SCANCODE_TAB*/ tab                       = 43,
    /*SDL_SCANCODE_SPACE*/ space                   = 44,

    /*SDL_SCANCODE_MINUS*/ minus                   = 45,
    /*SDL_SCANCODE_EQUALS*/ equals                 = 46,
    /*SDL_SCANCODE_LEFTBRACKET*/ leftbracket       = 47,
    /*SDL_SCANCODE_RIGHTBRACKET*/ rightbracket     = 48,
    /*SDL_SCANCODE_BACKSLASH*/ backslash           = 49,
    /*SDL_SCANCODE_NONUSHASH*/ nonushash           = 50,
    /*SDL_SCANCODE_SEMICOLON*/ semicolon           = 51,
    /*SDL_SCANCODE_APOSTROPHE*/ apostrophe         = 52,
    /*SDL_SCANCODE_GRAVE*/ grave                   = 53,
    /*SDL_SCANCODE_COMMA*/ comma                   = 54,
    /*SDL_SCANCODE_PERIOD*/ period                 = 55,
    /*SDL_SCANCODE_SLASH*/ slash                   = 56,

    /*SDL_SCANCODE_CAPSLOCK*/ capslock             = 57,

    /*SDL_SCANCODE_F1*/ f1                         = 58,
    /*SDL_SCANCODE_F2*/ f2                         = 59,
    /*SDL_SCANCODE_F3*/ f3                         = 60,
    /*SDL_SCANCODE_F4*/ f4                         = 61,
    /*SDL_SCANCODE_F5*/ f5                         = 62,
    /*SDL_SCANCODE_F6*/ f6                         = 63,
    /*SDL_SCANCODE_F7*/ f7                         = 64,
    /*SDL_SCANCODE_F8*/ f8                         = 65,
    /*SDL_SCANCODE_F9*/ f9                         = 66,
    /*SDL_SCANCODE_F10*/ f10                       = 67,
    /*SDL_SCANCODE_F11*/ f11                       = 68,
    /*SDL_SCANCODE_F12*/ f12                       = 69,

    /*SDL_SCANCODE_PRINTSCREEN*/ printscreen       = 70,
    /*SDL_SCANCODE_SCROLLLOCK*/ scrolllock         = 71,
    /*SDL_SCANCODE_PAUSE*/ pause                   = 72,
    /*SDL_SCANCODE_INSERT*/ insert                 = 73,
    /*SDL_SCANCODE_HOME*/ home                     = 74,
    /*SDL_SCANCODE_PAGEUP*/ pageup                 = 75,
    /*SDL_SCANCODE_DELETE*/ delete_key             = 76,
    /*SDL_SCANCODE_END*/ end                       = 77,
    /*SDL_SCANCODE_PAGEDOWN*/ pagedown             = 78,
    /*SDL_SCANCODE_RIGHT*/ right                   = 79,
    /*SDL_SCANCODE_LEFT*/ left                     = 80,
    /*SDL_SCANCODE_DOWN*/ down                     = 81,
    /*SDL_SCANCODE_UP*/ up                         = 82,

    /*SDL_SCANCODE_NUMLOCKCLEAR*/ numlockclear     = 83,
    /*SDL_SCANCODE_KP_DIVIDE*/ kp_divide           = 84,
    /*SDL_SCANCODE_KP_MULTIPLY*/ kp_multiply       = 85,
    /*SDL_SCANCODE_KP_MINUS*/ kp_minus             = 86,
    /*SDL_SCANCODE_KP_PLUS*/ kp_plus               = 87,
    /*SDL_SCANCODE_KP_ENTER*/ kp_enter             = 88,
    /*SDL_SCANCODE_KP_1*/ kp_1                     = 89,
    /*SDL_SCANCODE_KP_2*/ kp_2                     = 90,
    /*SDL_SCANCODE_KP_3*/ kp_3                     = 91,
    /*SDL_SCANCODE_KP_4*/ kp_4                     = 92,
    /*SDL_SCANCODE_KP_5*/ kp_5                     = 93,
    /*SDL_SCANCODE_KP_6*/ kp_6                     = 94,
    /*SDL_SCANCODE_KP_7*/ kp_7                     = 95,
    /*SDL_SCANCODE_KP_8*/ kp_8                     = 96,
    /*SDL_SCANCODE_KP_9*/ kp_9                     = 97,
    /*SDL_SCANCODE_KP_0*/ kp_0                     = 98,
    /*SDL_SCANCODE_KP_PERIOD*/ kp_period           = 99,

    /*SDL_SCANCODE_NONUSBACKSLASH*/ nonusbackslash = 100,
    /*SDL_SCANCODE_APPLICATION*/ application       = 101,
    /*SDL_SCANCODE_POWER*/ power                   = 102,

    /*SDL_SCANCODE_KP_EQUALS*/ kp_equals           = 103,
    /*SDL_SCANCODE_F13*/ f13                       = 104,
    /*SDL_SCANCODE_F14*/ f14                       = 105,
    /*SDL_SCANCODE_F15*/ f15                       = 106,
    /*SDL_SCANCODE_F16*/ f16                       = 107,
    /*SDL_SCANCODE_F17*/ f17                       = 108,
    /*SDL_SCANCODE_F18*/ f18                       = 109,
    /*SDL_SCANCODE_F19*/ f19                       = 110,
    /*SDL_SCANCODE_F20*/ f20                       = 111,
    /*SDL_SCANCODE_F21*/ f21                       = 112,
    /*SDL_SCANCODE_F22*/ f22                       = 113,
    /*SDL_SCANCODE_F23*/ f23                       = 114,
    /*SDL_SCANCODE_F24*/ f24                       = 115,
    /*SDL_SCANCODE_EXECUTE*/ execute               = 116,
    /*SDL_SCANCODE_HELP*/ help                     = 117,
    /*SDL_SCANCODE_MENU*/ menu                     = 118,
    /*SDL_SCANCODE_SELECT*/ select                 = 119,
    /*SDL_SCANCODE_STOP*/ stop                     = 120,
    /*SDL_SCANCODE_AGAIN*/ again                   = 121,
    /*SDL_SCANCODE_UNDO*/ undo                     = 122,
    /*SDL_SCANCODE_CUT*/ cut                       = 123,
    /*SDL_SCANCODE_COPY*/ copy                     = 124,
    /*SDL_SCANCODE_PASTE*/ paste                   = 125,
    /*SDL_SCANCODE_FIND*/ find                     = 126,
    /*SDL_SCANCODE_MUTE*/ mute                     = 127,
    /*SDL_SCANCODE_VOLUMEUP*/ volumeup             = 128,
    /*SDL_SCANCODE_VOLUMEDOWN*/ volumedown         = 129,

    /* not sure whether there's a reason to enable these */
    /*     SDL_SCANCODE_LOCKINGCAPSLOCK = 130,  */
    /*     SDL_SCANCODE_LOCKINGNUMLOCK = 131, */
    /*     SDL_SCANCODE_LOCKINGSCROLLLOCK = 132, */
    /*SDL_SCANCODE_KP_COMMA*/ kp_comma                     = 133,
    /*SDL_SCANCODE_KP_EQUALSAS400*/ kp_equalsas400         = 134,

    /*SDL_SCANCODE_INTERNATIONAL1*/ international1         = 135,
    /*SDL_SCANCODE_INTERNATIONAL2*/ international2         = 136,
    /*SDL_SCANCODE_INTERNATIONAL3*/ international3         = 137, /**< Yen */
    /*SDL_SCANCODE_INTERNATIONAL4*/ international4         = 138,
    /*SDL_SCANCODE_INTERNATIONAL5*/ international5         = 139,
    /*SDL_SCANCODE_INTERNATIONAL6*/ international6         = 140,
    /*SDL_SCANCODE_INTERNATIONAL7*/ international7         = 141,
    /*SDL_SCANCODE_INTERNATIONAL8*/ international8         = 142,
    /*SDL_SCANCODE_INTERNATIONAL9*/ international9         = 143,
    /*SDL_SCANCODE_LANG1*/ lang1                           = 144, /**< Hangul/English toggle */
    /*SDL_SCANCODE_LANG2*/ lang2                           = 145, /**< Hanja conversion */
    /*SDL_SCANCODE_LANG3*/ lang3                           = 146, /**< Katakana */
    /*SDL_SCANCODE_LANG4*/ lang4                           = 147, /**< Hiragana */
    /*SDL_SCANCODE_LANG5*/ lang5                           = 148, /**< Zenkaku/Hankaku */
    /*SDL_SCANCODE_LANG6*/ lang6                           = 149, /**< reserved */
    /*SDL_SCANCODE_LANG7*/ lang7                           = 150, /**< reserved */
    /*SDL_SCANCODE_LANG8*/ lang8                           = 151, /**< reserved */
    /*SDL_SCANCODE_LANG9*/ lang9                           = 152, /**< reserved */

    /*SDL_SCANCODE_ALTERASE*/ alterase                     = 153, /**< Erase-Eaze */
    /*SDL_SCANCODE_SYSREQ*/ sysreq                         = 154,
    /*SDL_SCANCODE_CANCEL*/ cancel                         = 155, /**< AC Cancel */
    /*SDL_SCANCODE_CLEAR*/ clear                           = 156,
    /*SDL_SCANCODE_PRIOR*/ prior                           = 157,
    /*SDL_SCANCODE_RETURN2*/ return2                       = 158,
    /*SDL_SCANCODE_SEPARATOR*/ separator                   = 159,
    /*SDL_SCANCODE_OUT*/ out                               = 160,
    /*SDL_SCANCODE_OPER*/ oper                             = 161,
    /*SDL_SCANCODE_CLEARAGAIN*/ clearagain                 = 162,
    /*SDL_SCANCODE_CRSEL*/ crsel                           = 163,
    /*SDL_SCANCODE_EXSEL*/ exsel                           = 164,

    /*SDL_SCANCODE_KP_00*/ kp_00                           = 176,
    /*SDL_SCANCODE_KP_000*/ kp_000                         = 177,
    /*SDL_SCANCODE_THOUSANDSSEPARATOR*/ thousandsseparator = 178,
    /*SDL_SCANCODE_DECIMALSEPARATOR*/ decimalseparator     = 179,
    /*SDL_SCANCODE_CURRENCYUNIT*/ currencyunit             = 180,
    /*SDL_SCANCODE_CURRENCYSUBUNIT*/ currencysubunit       = 181,
    /*SDL_SCANCODE_KP_LEFTPAREN*/ kp_leftparen             = 182,
    /*SDL_SCANCODE_KP_RIGHTPAREN*/ kp_rightparen           = 183,
    /*SDL_SCANCODE_KP_LEFTBRACE*/ kp_leftbrace             = 184,
    /*SDL_SCANCODE_KP_RIGHTBRACE*/ kp_rightbrace           = 185,
    /*SDL_SCANCODE_KP_TAB*/ kp_tab                         = 186,
    /*SDL_SCANCODE_KP_BACKSPACE*/ kp_backspace             = 187,
    /*SDL_SCANCODE_KP_A*/ kp_a                             = 188,
    /*SDL_SCANCODE_KP_B*/ kp_b                             = 189,
    /*SDL_SCANCODE_KP_C*/ kp_c                             = 190,
    /*SDL_SCANCODE_KP_D*/ kp_d                             = 191,
    /*SDL_SCANCODE_KP_E*/ kp_e                             = 192,
    /*SDL_SCANCODE_KP_F*/ kp_f                             = 193,
    /*SDL_SCANCODE_KP_XOR*/ kp_xor                         = 194,
    /*SDL_SCANCODE_KP_POWER*/ kp_power                     = 195,
    /*SDL_SCANCODE_KP_PERCENT*/ kp_percent                 = 196,
    /*SDL_SCANCODE_KP_LESS*/ kp_less                       = 197,
    /*SDL_SCANCODE_KP_GREATER*/ kp_greater                 = 198,
    /*SDL_SCANCODE_KP_AMPERSAND*/ kp_ampersand             = 199,
    /*SDL_SCANCODE_KP_DBLAMPERSAND*/ kp_dblampersand       = 200,
    /*SDL_SCANCODE_KP_VERTICALBAR*/ kp_verticalbar         = 201,
    /*SDL_SCANCODE_KP_DBLVERTICALBAR*/ kp_dblverticalbar   = 202,
    /*SDL_SCANCODE_KP_COLON*/ kp_colon                     = 203,
    /*SDL_SCANCODE_KP_HASH*/ kp_hash                       = 204,
    /*SDL_SCANCODE_KP_SPACE*/ kp_space                     = 205,
    /*SDL_SCANCODE_KP_AT*/ kp_at                           = 206,
    /*SDL_SCANCODE_KP_EXCLAM*/ kp_exclam                   = 207,
    /*SDL_SCANCODE_KP_MEMSTORE*/ kp_memstore               = 208,
    /*SDL_SCANCODE_KP_MEMRECALL*/ kp_memrecall             = 209,
    /*SDL_SCANCODE_KP_MEMCLEAR*/ kp_memclear               = 210,
    /*SDL_SCANCODE_KP_MEMADD*/ kp_memadd                   = 211,
    /*SDL_SCANCODE_KP_MEMSUBTRACT*/ kp_memsubtract         = 212,
    /*SDL_SCANCODE_KP_MEMMULTIPLY*/ kp_memmultiply         = 213,
    /*SDL_SCANCODE_KP_MEMDIVIDE*/ kp_memdivide             = 214,
    /*SDL_SCANCODE_KP_PLUSMINUS*/ kp_plusminus             = 215,
    /*SDL_SCANCODE_KP_CLEAR*/ kp_clear                     = 216,
    /*SDL_SCANCODE_KP_CLEARENTRY*/ kp_clearentry           = 217,
    /*SDL_SCANCODE_KP_BINARY*/ kp_binary                   = 218,
    /*SDL_SCANCODE_KP_OCTAL*/ kp_octal                     = 219,
    /*SDL_SCANCODE_KP_DECIMAL*/ kp_decimal                 = 220,
    /*SDL_SCANCODE_KP_HEXADECIMAL*/ kp_hexadecimal         = 221,

    /*SDL_SCANCODE_LCTRL*/ lctrl                           = 224,
    /*SDL_SCANCODE_LSHIFT*/ lshift                         = 225,
    /*SDL_SCANCODE_LALT*/ lalt                             = 226, /**< alt, option */
    /*SDL_SCANCODE_LGUI*/ lgui                             = 227, /**< windows, command (apple), meta */
    /*SDL_SCANCODE_RCTRL*/ rctrl                           = 228,
    /*SDL_SCANCODE_RSHIFT*/ rshift                         = 229,
    /*SDL_SCANCODE_RALT*/ ralt                             = 230, /**< alt gr, option */
    /*SDL_SCANCODE_RGUI*/ rgui                             = 231, /**< windows, command (apple), meta */

    /*SDL_SCANCODE_MODE*/ mode                             = 257, /**< I'm not sure if this is really not covered
                                                                   *   by any of the above, but since there's a
                                                                   *   special SDL_KMOD_MODE for it I'm adding it here
                                                                   */

    /*SDL_SCANCODE_SLEEP*/ sleep                               = 258, /**< Sleep */
    /*SDL_SCANCODE_WAKE*/ wake                                 = 259, /**< Wake */

    /*SDL_SCANCODE_CHANNEL_INCREMENT*/ increment               = 260, /**< Channel Increment */
    /*SDL_SCANCODE_CHANNEL_DECREMENT*/ decrement               = 261, /**< Channel Decrement */

    /*SDL_SCANCODE_MEDIA_PLAY*/ media_play                     = 262, /**< Play */
    /*SDL_SCANCODE_MEDIA_PAUSE*/ media_pause                   = 263, /**< Pause */
    /*SDL_SCANCODE_MEDIA_RECORD*/ media_record                 = 264, /**< Record */
    /*SDL_SCANCODE_MEDIA_FAST_FORWARD*/ media_fast_forward     = 265, /**< Fast Forward */
    /*SDL_SCANCODE_MEDIA_REWIND*/ media_rewind                 = 266, /**< Rewind */
    /*SDL_SCANCODE_MEDIA_NEXT_TRACK*/ media_next_track         = 267, /**< Next Track */
    /*SDL_SCANCODE_MEDIA_PREVIOUS_TRACK*/ media_previous_track = 268, /**< Previous Track */
    /*SDL_SCANCODE_MEDIA_STOP*/ media_stop                     = 269, /**< Stop */
    /*SDL_SCANCODE_MEDIA_EJECT*/ media_eject                   = 270, /**< Eject */
    /*SDL_SCANCODE_MEDIA_PLAY_PAUSE*/ media_play_pause         = 271, /**< Play / Pause */
    /*SDL_SCANCODE_MEDIA_SELECT*/ media_select                 = 272, /* Media Select */

    /*SDL_SCANCODE_AC_NEW*/ ac_new                             = 273, /**< AC New */
    /*SDL_SCANCODE_AC_OPEN*/ ac_open                           = 274, /**< AC Open */
    /*SDL_SCANCODE_AC_CLOSE*/ ac_close                         = 275, /**< AC Close */
    /*SDL_SCANCODE_AC_EXIT*/ ac_exit                           = 276, /**< AC Exit */
    /*SDL_SCANCODE_AC_SAVE*/ ac_save                           = 277, /**< AC Save */
    /*SDL_SCANCODE_AC_PRINT*/ ac_print                         = 278, /**< AC Print */
    /*SDL_SCANCODE_AC_PROPERTIES*/ ac_properties               = 279, /**< AC Properties */

    /*SDL_SCANCODE_AC_SEARCH*/ ac_search                       = 280, /**< AC Search */
    /*SDL_SCANCODE_AC_HOME*/ ac_home                           = 281, /**< AC Home */
    /*SDL_SCANCODE_AC_BACK*/ ac_back                           = 282, /**< AC Back */
    /*SDL_SCANCODE_AC_FORWARD*/ ac_forward                     = 283, /**< AC Forward */
    /*SDL_SCANCODE_AC_STOP*/ ac_stop                           = 284, /**< AC Stop */
    /*SDL_SCANCODE_AC_REFRESH*/ ac_refresh                     = 285, /**< AC Refresh */
    /*SDL_SCANCODE_AC_BOOKMARKS*/ ac_bookmarks                 = 286, /**< AC Bookmarks */

    /*SDL_SCANCODE_SOFTLEFT*/ softleft = 287,   /**< Usually situated below the display on phones and
                                                    used as a multi-function feature key for selecting
                                                    a software defined function shown on the bottom left
                                                    of the display. */
    /*SDL_SCANCODE_SOFTRIGHT*/ softright = 288, /**< Usually situated below the display on phones and
                                                    used as a multi-function feature key for selecting
                                                    a software defined function shown on the bottom right
                                                    of the display. */
    /*SDL_SCANCODE_CALL*/ call       = 289,     /**< Used for accepting phone calls. */
    /*SDL_SCANCODE_ENDCALL*/ endcall = 290,     /**< Used for rejecting phone calls. */

    /* @} */ /* Mobile keys */

    /* Add any other keys here. */

    /*SDL_SCANCODE_RESERVED*/ reserved = 400, /**< 400-500 reserved for dynamic keycodes */

    /*SDL_SCANCODE_COUNT*/ count       = 512 /**< not a key, just marks the number of scancodes for array bounds */
};

} // namespace ds::input