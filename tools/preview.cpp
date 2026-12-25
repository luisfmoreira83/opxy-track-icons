// Draws the three icon sets, a mixer-like row and the bar text, with the firmware's own code:
// c++ -std=c++11 -I<patched open-xy>/sdk/platform/opxy-1.2.1 tools/preview.cpp -o preview && ./preview images
#include "mixer_icons.hpp"
#include <cstdio>
#include <string>
#include <vector>
using namespace mixer_icons;
struct Canvas {
    unsigned width, height;
    std::vector<unsigned short> pixels;
    Canvas(unsigned w, unsigned h) : width(w), height(h), pixels(w * h) {}
    void dot(unsigned x, unsigned y, unsigned ink, unsigned coverage) {
        if (x < width && y < height) pixels[y * width + x] = blend565(pixels[y * width + x], ink, coverage);
    }
    void fill(unsigned x0, unsigned x1, unsigned grey) {
        for (unsigned y = 0; y < height; ++y) for (unsigned x = x0; x < x1; ++x)
            pixels[y * width + x] = static_cast<unsigned short>((grey >> 3) << 11 | (grey >> 2) << 5 | grey >> 3);
    }
    void save(const std::string& path) const {  // PPM, four times as large
        std::FILE* f = std::fopen(path.c_str(), "wb");
        std::fprintf(f, "P6 %u %u 255\n", width * 4, height * 4);
        for (unsigned y = 0; y < height * 4; ++y) for (unsigned x = 0; x < width * 4; ++x) {
            const unsigned p = pixels[y / 4 * width + x / 4];
            const unsigned char c[3] = {static_cast<unsigned char>((p >> 11) * 255 / 31),
                static_cast<unsigned char>((p >> 5 & 63) * 255 / 63), static_cast<unsigned char>((p & 31) * 255 / 31)};
            std::fwrite(c, 1, 3, f);
        }
        std::fclose(f);
    }
};
int main(int, char** argv) {
    const std::string folder = argv[1];
    const unsigned light = 0xffcdcdcdu, dark = 0xff000000u, red = 0xff2d3cf5u;
    for (unsigned set = 1; set <= set_count; ++set) {
        Canvas sheet(icon_count * 40, 36);
        for (unsigned i = 0; i < icon_count; ++i)
            draw(sheet, 20 + i * 40, 3, "", set, text_type, i == lead ? red : light, i + 1, true);
        sheet.save(folder + "/set-" + std::to_string(set) + ".ppm");
    }
    const char* const presets[8] = {"drum/kick 1", "drum/snare", "drum/hihat", "bass/default", "lead/default", "pad/default", "keys/piano", "user/my sound"};
    const unsigned greys[8] = {0x32, 0x4b, 0x64, 0x7d, 0x96, 0xaf, 0xc8, 0xe1};
    Canvas mixer(480, 36);
    for (unsigned t = 0; t < 8; ++t) {
        mixer.fill(t * 60, t * 60 + 60, greys[t]);
        draw(mixer, 30 + t * 60, 4, presets[t], 1, text_type, t == 1 ? red : t < 2 ? light : dark);
    }
    mixer.save(folder + "/mixer.ppm");
    Canvas bar(120, 24);
    ringed(bar, 48 * 16 + 8, 7, "3", 1, red);
    write_digits(bar, 60, 7, "23", 2, light);
    write(bar, 75, 7, "/", 1, light);
    write_digits(bar, 82, 7, "64", 2, light);
    bar.save(folder + "/bar.ppm");
}
