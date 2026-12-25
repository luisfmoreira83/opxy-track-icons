#include "../choices.h"
#include <cstdio>
using namespace opxy;
using namespace opxy::extensions::track_icons;
int main() {
    int failed = 0;
    for (u32 i = 0; i < options; ++i) {
        if (defaults[i] >= counts[i]) ++failed;
        for (u32 v = 0; v < counts[i]; ++v) if (!names[i][v] || !names[i][v][0]) ++failed;
    }
    std::puts(failed ? "FAILED" : "PASS");
    return failed;
}
