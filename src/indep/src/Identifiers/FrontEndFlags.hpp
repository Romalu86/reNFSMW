#pragma once

const unsigned int CAREER_FLAG_CHALLENGE_SERIES_COMPLETE = 0x10000u;
const unsigned int CAREER_FLAG_E3_DEMO_BMW_ACQUIRED = 0x100000u;
const unsigned int CAREER_FLAG_FINAL_PURSUIT_COMPLETE = 0x8000u;
const unsigned int CAREER_FLAG_HAS_CASTROL_CAR = 0x40000u;
const unsigned int CAREER_FLAG_HAS_ENGINE_MARKER = 0x20000u;
const unsigned int CAREER_FLAG_WORLD_MAP_TIP_SHOWN = 0x80000u;

const unsigned int CS_AWARDED_BK_REWARD = 0x2000u;
const int CS_AWARDED_BK_REWARD_INT = 0x2000;
const int CS_BEEN_BUSTED_ONCE = 0x1000;
const int CS_GAME_OVER = 0x800;
const unsigned int CS_GAME_OVER_UINT = 0x800u;
const int CS_HAS_RAP_SHEET = 0x10;
const unsigned int CS_HAS_RAP_SHEET_UINT = 0x10u;
const int CS_INTRO_DONE = 0x20;

const unsigned int FE_CARD_AUTO_SAVE_MASK = 0xFFFFFFBF;
const unsigned int FE_CARD_CLEAR_PROMPT_MASK = 0xF0FFFFFF;
const int FE_CARD_COMMAND_MASK = 0xF0;
const unsigned int FE_CARD_CREATE_NEW_MASK = 0xFFFFFF6F;
const unsigned int FE_CARD_ENABLE_AUTO_SAVE_MASK = 0xFFFFFFAFu;
const unsigned int FE_CARD_METHOD_MASK = 0xFu;
const int FE_CARD_METHOD_MASK_INT = 0xF;
const unsigned int FE_CARD_MODAL_MASK = 0xFFFFFFF1;
const unsigned int FE_CARD_MODAL_MASK_UINT = 0xFFFFFFF1u;
const unsigned int FE_CARD_NO_MESSAGE = 0x0u;
const int FE_CARD_PROMPT_MASK = 0x0F000000;
const int FE_CARD_PROMPT_OPTIONS_OR_STABLE = 0x240000;
const unsigned int FE_CARD_SAVE_MASK = 0xFFFFFF5F;
const unsigned int FE_DIRTY_AND_CODE = 0x02400000u;
const unsigned int FE_DIRTY_CODE_AND_HIDDEN = 0x02400001u;
const unsigned int FE_DIRTY_CUSTOM_STRING = 0x00400002u;
const int FE_DIRTY_CUSTOM_STRING_INT = 0x00400002;
const int FE_DIRTY_INPUT_FLAGS = 0x01C00000;
const unsigned int FE_LIST_BEFORE_FIRST = 0xFFFFFFFF;
const int FE_LIST_SCROLL_BOTH = 0x60;
const int FE_LIST_SCROLL_HORIZONTAL = 0x20;
const unsigned int FE_LIST_SCROLL_STATE = 0x62U;
const int FE_LIST_SCROLL_VERTICAL = 0x40;
const unsigned int FE_LIST_WRITABLE_FLAGS = 0xFFFFFFFE;

const int FF_DIRTY = 0x02000000;
const unsigned int FF_DIRTY_CODE = 0x00400000u;
const int FF_DIRTY_CODE_INT = 0x400000;
const int FF_DIRTY_COLOR = 0x00800000;
const int FF_DIRTY_TRANSFORM = 0x01000000;
const unsigned int FF_DIRTY_UINT = 0x02000000u;
const unsigned int FF_DONT_NAVIGATE = 0x00080000u;
const unsigned int FF_HIDE_IN_EDIT = 0x80000000u;
const unsigned int FF_IGNORE_BUTTON = 0x04000000u;
const int FF_IGNORE_BUTTON_INT = 0x04000000;
const unsigned int FF_IS_BUTTON = 0x10000000u;
const int FF_IS_BUTTON_INT = 0x10000000;
const int FF_MOUSE_OBJECT = 0x00020000;
const int FF_USES_LIBRARY_OBJECT = 0x100000;
