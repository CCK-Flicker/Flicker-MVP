#pragma once
#include "Room.h"
#include <mmsystem.h>
namespace dot::stage1 {
struct Audio {
    std::vector<short> samples;
    ~Audio() { PlaySoundW(nullptr, nullptr, 0); }
    void play(int id) {
        PlaySoundW(nullptr, nullptr, 0);
        if (id < 0)
            return;
        constexpr int hz = 22050;
        int count = id == 0 ? hz * 2 : hz / 2;
        unsigned bytes = count * 2, total = bytes + 36;
        samples.resize(count + 22);
        WAVEFORMATEX fmt{1, 1, hz, 2 * hz, 2, 16, 0};
        auto data = samples.data();
        memcpy(data, "RIFF", 4);
        memcpy(data + 2, &total, 4);
        memcpy(data + 4, "WAVEfmt \x10\0\0\0", 12);
        memcpy(data + 10, &fmt, 16);
        memcpy(data + 18, "data", 4);
        memcpy(data + 20, &bytes, 4);
        for (int i = 0; i < count; i++) {
            float t = float(i) / hz, w = 2 * pi * t;
            float tone = sin(w * (330 + id * 42)) * expf(-9 * t);
            if (!id)
                tone = .06f * sinf(w * 56) + .025f * sinf(w * 57);
            if (id == Pair2Completed || id == CardTagged)
                tone += sinf(w * 123) * expf(-45 * fmodf(t, .135f)) * expf(-5 * t);
            if (id == Pair3Completed)
                tone += sinf(w * (1100 - 750 * t)) * expf(-7 * t);
            data[i + 22] = short(5200 * tone);
        }
        PlaySoundW((LPCWSTR)data, nullptr, SND_MEMORY | SND_ASYNC | SND_NODEFAULT | (id ? 0 : SND_LOOP));
    }
};
} // namespace dot::stage1
