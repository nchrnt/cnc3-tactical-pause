#pragma once
#include "game_layout.h"

/* Match both the engine's pause command and its independent logic-time check.
   Unknown versions keep FPS support without enabling the pause write. */
static void resolve_pause_layout(GameLayout *game) {
    const u8 *base = game->module;
    if (game->pe_size_of_image == 0xfe1000 && game->pe_timestamp == 0x67b6063a &&
        !memcmp(base+0x14808f,"\x80\x38\x2b\x8b\x0d\x30\x04\xbf\x00\x0f\x94\xc0\x88\x81\x85\xcb\x01\x00",18) &&
        !memcmp(base+0xf53df,"\x80\xb9\x8a\xcb\x01\x00\x00\x74\x21\x80\xb9\x85\xcb\x01\x00\x00",16)) {
        game->pause_root_rva = 0x7f0430;
        game->pause_flag_offset = 0x1cb85;
    }
    if (game->pe_size_of_image == 0x1772000 && game->pe_timestamp == 0x67b64c7c &&
        !memcmp(base+0x1adc42,"\x80\x38\x2b\x8b\x0d\xf8\x9f\xbf\x00\x0f\x94\xc0\x88\x81\x99\xde\x01\x00",18) &&
        !memcmp(base+0x15e4b5,"\x80\xb9\x9e\xde\x01\x00\x00\x74\x21\x80\xb9\x99\xde\x01\x00\x00",16)) {
        game->pause_root_rva = 0x7f9ff8;
        game->pause_flag_offset = 0x1de99;
    }
}
