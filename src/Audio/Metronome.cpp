#include "Metronome.h"

#include <algorithm>
#include <cmath>

namespace mpc::audio {

std::string Metronome::setEnabled(bool enabled) {
    enabled_.store(enabled, std::memory_order_release);
    return std::string("METRONOME • ") + (enabled ? "ON" : "OFF");
}

bool Metronome::enabled() const noexcept {
    return enabled_.load(std::memory_order_relaxed);
}

std::string Metronome::setVolume(float volume) {
    if (!std::isfinite(volume)) return "Metronome volume failed: non-finite value";
    const float clamped = std::clamp(volume, 0.0f, 1.0f);
    volumeMilli_.store(
            static_cast<std::int32_t>(std::lround(clamped * 1000.0f)),
            std::memory_order_relaxed);
    return "METRONOME VOLUME • "
            + std::to_string(static_cast<int>(clamped * 100.0f)) + "%";
}

float Metronome::volume() const noexcept {
    return static_cast<float>(volumeMilli_.load(std::memory_order_relaxed))
            / 1000.0f;
}

std::string Metronome::setSound(int soundIndex) {
    if (soundIndex < 0 || soundIndex > 3) {
        return "Metronome sound failed: invalid mode";
    }
    sound_.store(soundIndex, std::memory_order_relaxed);
    static constexpr const char* names[] = {"click", "beep", "wood", "none"};
    return std::string("METRONOME SOUND • ") + names[soundIndex];
}

int Metronome::sound() const noexcept {
    return sound_.load(std::memory_order_relaxed);
}

void Metronome::syncTransport(
        bool playing,
        std::int64_t positionTicks,
        std::int64_t tempoMilliBpm,
        int timeSignatureNumerator,
        int timeSignatureDenominator,
        int sampleRate,
        std::int64_t transportAnchor) noexcept {
    if (!playing || sampleRate <= 0 || tempoMilliBpm <= 0) {
        playing_ = false;
        framesUntilBeat_ = 0.0;
        clickFramesRemaining_ = 0;
        beatInBar_ = 0;
        return;
    }
    const int numerator = std::max(1, timeSignatureNumerator);
    const int denominator = std::clamp(timeSignatureDenominator, 1, 3840);
    const bool realign = !playing_ || numerator != numerator_
            || denominator != denominator_ || tempoMilliBpm != tempoMilliBpm_
            || sampleRate != sampleRate_
            || (transportAnchor != 0 && transportAnchor != transportAnchor_);
    playing_ = true;
    if (!realign) return;

    numerator_ = numerator;
    denominator_ = denominator;
    tempoMilliBpm_ = tempoMilliBpm;
    sampleRate_ = sampleRate;
    transportAnchor_ = transportAnchor;
    beatFrames_ = std::max(1.0, static_cast<double>(sampleRate) * 60000.0
            / static_cast<double>(tempoMilliBpm) * 4.0 / denominator);
    const auto ticksPerBeat = std::max<std::int64_t>(1, 3840LL / denominator);
    const auto position = std::max<std::int64_t>(0, positionTicks);
    const auto remainder = position % ticksPerBeat;
    const auto nextBeat = position / ticksPerBeat + (remainder != 0 ? 1 : 0);
    beatInBar_ = static_cast<int>(nextBeat % numerator_);
    framesUntilBeat_ = remainder == 0 ? 0.0
            : static_cast<double>(ticksPerBeat - remainder) * beatFrames_ / ticksPerBeat;
    clickFramesRemaining_ = 0;
    clickPhase_ = 0.0;
}

float Metronome::nextSample(int sampleRate) noexcept {
    if (!playing_ || sampleRate <= 0) return 0.0f;
    const bool audible = enabled() && sound() != 3;

    // The musical clock advances independently of click duration and mute.
    // Fractional frames are carried forward rather than truncated each beat.
    if (framesUntilBeat_ <= 1e-8) {
        framesUntilBeat_ += beatFrames_;
        const bool accent = beatInBar_ == 0;
        beatInBar_ = beatInBar_ + 1 >= numerator_ ? 0 : beatInBar_ + 1;
        clickSound_ = sound();
        clickGain_ = volume() * (accent ? 1.0f : 0.65f);
        clickDurationFrames_ = clickSound_ == 0 ? 1u
                : static_cast<std::uint32_t>(std::max(1, sampleRate / (clickSound_ == 2 ? 250 : 100)));
        clickFramesRemaining_ = audible ? clickDurationFrames_ : 0;
        clickPhase_ = 0.0;
    }
    framesUntilBeat_ -= 1.0;
    if (!audible) {
        clickFramesRemaining_ = 0;
        return 0.0f;
    }
    if (clickFramesRemaining_ == 0) return 0.0f;

    const float envelope = static_cast<float>(clickFramesRemaining_) / clickDurationFrames_;
    const float waveform = clickSound_ == 0 ? 1.0f
            : static_cast<float>(std::cos(clickPhase_));
    clickPhase_ += 2.0 * 3.141592653589793
            * (clickSound_ == 2 ? 1700.0 : 1000.0) / sampleRate;
    --clickFramesRemaining_;
    return waveform * clickGain_ * envelope;
}

} // namespace mpc::audio
