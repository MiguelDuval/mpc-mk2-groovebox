#pragma once

#include <atomic>
#include <cstdint>
#include <string>

namespace mpc::audio {

class Metronome final {
public:
    std::string setEnabled(bool enabled);
    [[nodiscard]] bool enabled() const noexcept;
    std::string setVolume(float volume);
    [[nodiscard]] float volume() const noexcept;
    std::string setSound(int soundIndex);
    [[nodiscard]] int sound() const noexcept;

    // Called once per output callback with the lock-free transport snapshot.
    // The callback then uses nextSample() for each frame.
    void syncTransport(
            bool playing,
            std::int64_t positionTicks,
            std::int64_t tempoMilliBpm,
            int timeSignatureNumerator,
            int timeSignatureDenominator,
            int sampleRate, std::int64_t transportAnchor = 0) noexcept;
    float nextSample(int sampleRate) noexcept;

private:
    std::atomic<bool> enabled_{false};
    std::atomic<std::int32_t> volumeMilli_{800};
    std::atomic<std::int32_t> sound_{0};

    bool playing_ = false;
    double framesUntilBeat_ = 0.0;
    std::uint32_t clickFramesRemaining_ = 0;
    double clickPhase_ = 0.0;
    double beatFrames_ = 24000.0;
    int beatInBar_ = 0;
    int numerator_ = 4;
    int denominator_ = 4;
    int sampleRate_ = 0;
    std::int64_t tempoMilliBpm_ = 0;
    std::int64_t transportAnchor_ = 0;
    std::uint32_t clickDurationFrames_ = 1;
    float clickGain_ = 0.0f;
    int clickSound_ = 0;
};

} // namespace mpc::audio
