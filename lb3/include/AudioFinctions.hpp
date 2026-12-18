#pragma once
#include <vector>
#include <cstdint>
#include <cstddef>

void make_sine(double freq, int seconds, int rate, double amp);
void change_volume(std::vector<int16_t>& sample, double volume);
void apply_fade(std::vector<int16_t>& sample, size_t fade_samples);