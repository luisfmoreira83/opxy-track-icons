#include <opxy/extension.hpp>
#include "choices.h"

// The drawing is the SDK's (extension_mixer.cpp in patches/): this extension turns it on, gives the
// selected track its colour and puts the choices on a page of the settings menu.
namespace opxy { namespace extensions { namespace track_icons {
namespace {
u8 chosen[options];
Choice rows[options];
Page settings;
const Page* page() {
    for (u32 i = 0; i < options; ++i) {
        chosen[i] = defaults[i];
        rows[i] = Choice{labels[i], names[i], counts[i], &chosen[i]};
    }
    settings = Page{"icons", "track_icons.svg", 0, 0, nullptr, nullptr, rows, options,
                    &chosen[icon_set], &chosen[icon_text], &chosen[arranger]};
    return &settings;
}
u32 mixer_titles() { return red; }
}
extern constexpr Hooks hooks = Hooks().with_page(page).with_mixer_titles(mixer_titles);
}}}
