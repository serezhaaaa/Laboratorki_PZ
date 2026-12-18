#include <vector>
#include <cmath>
#include "AudioFinctions.hpp"
#include "WavFile.hpp"

void make_sine(double freq, int seconds, int rate, double amp){
    constexpr double PI = 3.14159265358979323846;
    size_t N_sam = rate * seconds;
    std::vector<int16_t> sample(N_sam);
    for (size_t i=0; i < N_sam; i++){
        double sample_ = 32767.0 * amp * sin(2.0 * PI * freq * i / rate);
        sample[i] = clamp(static_cast<int>(sample_));
    }
    write_wav("input.wav", sample, rate);
}

void change_volume(std::vector<int16_t>& sample, double volume){
    for (size_t i=0; i < sample.size(); i++){
        sample[i] = clamp(static_cast<int>(sample[i] * volume));
    }
}

void apply_fade(std::vector<int16_t>& sample, size_t fade_samples) {
    if (fade_samples <= sample.size() / 2){
        for (size_t i = 0; i < fade_samples; i++){
            double k_fi = static_cast<double>(i) / fade_samples;
            sample[i] = clamp(static_cast<int>(sample[i] * k_fi));
        }

        for (size_t i = sample.size() - fade_samples; i < sample.size(); i++){
            double k_fo = static_cast<double>(sample.size() - 1 - i) / fade_samples;
            sample[i] = clamp(static_cast<int>(sample[i] * k_fo));
        }
    }
}
