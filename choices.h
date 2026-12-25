#pragma once
// The page's choices: each is a row of the "icons" page in the OP-XY's settings.
#include <opxy/types.hpp>

namespace opxy { namespace extensions { namespace track_icons {
enum Option : u8 { icon_set, icon_text, arranger, options };
const char* const labels[options] = {"icons", "text", "arranger"};
const char* const set_names[] = {"off", "1 objects", "2 geometry", "3 sound"};
const char* const text_names[] = {"off", "type", "preset"};
// One bit each: the icons, and the song's bar as small text.
const char* const arranger_names[] = {"off", "icons", "bar", "icons, bar"};
const char* const* const names[options] = {set_names, text_names, arranger_names};
const u32 counts[options] = {4, 3, 4};
const u8 defaults[options] = {1, 1, 3};
// The selected track's number, icon and text: red | green << 8 | blue << 16 | alpha << 24.
const u32 red = 0xff2d3cf5u;
}}}
