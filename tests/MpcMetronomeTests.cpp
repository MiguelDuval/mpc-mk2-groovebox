#include "Audio/Metronome.h"

#include <cassert>
#include <cmath>
#include <limits>
#include <vector>

using mpc::audio::Metronome;
constexpr int rate = 48000;

static std::vector<int> hits(Metronome& metro, int frames) {
    std::vector<int> result;
    for (int i = 0; i < frames; ++i) {
        if (std::abs(metro.nextSample(rate)) > 0.1f) result.push_back(i);
    }
    return result;
}

int main() {
    Metronome metro;
    assert(!metro.enabled());
    assert(std::abs(metro.volume() - 0.8f) < 0.001f);
    metro.setVolume(2.0f);
    assert(std::abs(metro.volume() - 1.0f) < 0.001f);
    metro.setVolume(-1.0f);
    assert(std::abs(metro.volume()) < 0.001f);
    assert(metro.setVolume(std::numeric_limits<float>::quiet_NaN()).find("failed") != std::string::npos);
    assert(metro.setSound(4).find("failed") != std::string::npos);
    metro.setVolume(1.0f);
    metro.setEnabled(true);
    metro.syncTransport(false, 0, 120000, 4, 4, rate);
    assert(metro.nextSample(rate) == 0.0f);
    metro.syncTransport(true, 0, 120000, 4, 4, rate);
    assert((hits(metro, 100000) == std::vector<int>{0,24000,48000,72000,96000}));

    metro.syncTransport(false, 0, 120000, 4, 4, rate);
    metro.syncTransport(true, 0, 120000, 4, 4, rate);
    std::vector<int> toggled;
    for (int i = 0; i < 50000; ++i) {
        if (i == 1000) metro.setEnabled(false);
        if (i == 12000) metro.setEnabled(true);
        if (std::abs(metro.nextSample(rate)) > 0.1f) toggled.push_back(i);
    }
    assert((toggled == std::vector<int>{0,24000,48000}));

    metro.syncTransport(false, 0, 120000, 4, 4, rate);
    metro.syncTransport(true, 0, 123456, 4, 4, rate);
    const auto fractional = hits(metro, 480000);
    assert(fractional.size() > 19);
    const double period = rate * 60000.0 / 123456.0;
    for (std::size_t i = 0; i < fractional.size(); ++i)
        assert(std::abs(fractional[i] - period * i) <= 1.0);

    metro.syncTransport(false, 0, 120000, 3, 8, rate);
    metro.syncTransport(true, 0, 120000, 3, 8, rate);
    assert(std::abs(metro.nextSample(rate) - 1.0f) < 0.001f);
    for (int i=1;i<12000;++i) assert(metro.nextSample(rate)==0.0f);
    assert(std::abs(metro.nextSample(rate) - 0.65f) < 0.001f);

    metro.syncTransport(true, 960, 120000, 4, 4, rate, 100);
    assert(std::abs(metro.nextSample(rate) - 0.65f) < 0.001f);
    metro.syncTransport(true, 0, 120000, 4, 4, rate, 200);
    assert(std::abs(metro.nextSample(rate) - 1.0f) < 0.001f);

    metro.setSound(3);
    assert(hits(metro, 11999).empty());
    metro.setSound(0);
    assert((hits(metro, 12001) == std::vector<int>{12000}));
    metro.syncTransport(false, 0, 120000, 4, 4, rate);
    assert(metro.nextSample(rate) == 0.0f);
    return 0;
}
