#include <iostream>
#include <vector>
#include <cstdint>
#include <string>
#ifdef _WIN32
#include <Windows.h>
#endif
#include "WavFile.hpp"
#include "AudioFinctions.hpp"


int main(){
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif
    int rate = 44100;
    int seconds = 3;
    double freq = 440.0;
    double amp = 0.5;
    std::vector<int16_t> sample;
    uint32_t sample_rate;

    make_sine(freq, seconds, rate, amp);
    if (!read_wav("input.wav", sample, sample_rate)){
        std::cout << "Ошибка чтения WAV-файла!" << std::endl;
        return 1;
    }

    change_volume(sample, amp);
    if (!write_wav("output/volume.wav", sample, sample_rate)){
        std::cout << "Ошибка записи WAV-файла!" << std::endl;
        return 1;
    }

    apply_fade(sample, sample_rate / 2);
    if (!write_wav("output/fade.wav", sample, sample_rate)){
        std::cout << "Ошибка записи WAV-файла!" << std::endl;
        return 1;
    }

    return 0;
}