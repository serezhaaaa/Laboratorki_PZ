#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#ifdef _WIN32
#include <Windows.h>
#endif
#include "WavHeader.hpp"
#include "WavFile.hpp"

int16_t clamp(int v){
    return static_cast<int16_t>(std::clamp(v, -32768, 32767));
}

bool read_wav(const std::string& path, std::vector<int16_t>& data, uint32_t& rate){
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла для чтения: " << path << std::endl;
        return false;
    }

    WavHeader header;
    file.read(reinterpret_cast<char*>(&header), sizeof(WavHeader));

    if (header.numChannels != 1 || header.bitsPerSample != 16) {
        std::cerr << "Поддерживается только 16-битный моно WAV-файл!" << std::endl;
        return false;
    }

    rate = header.sampleRate;
    size_t numSamples = header.subchunk2Size / sizeof(int16_t);
    data.resize(numSamples);
    file.read(reinterpret_cast<char*>(data.data()), header.subchunk2Size);

    return true;
}

bool write_wav(const std::string& path, const std::vector<int16_t>& data, uint32_t rate) {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif
    std::ofstream file(path, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла для записи: " << path << std::endl;
        return false;
    }

    WavHeader header;
    header.chunkId[0] = 'R'; header.chunkId[1] = 'I'; header.chunkId[2] = 'F'; header.chunkId[3] = 'F';
    header.format[0] = 'W'; header.format[1] = 'A'; header.format[2] = 'V'; header.format[3] = 'E';
    header.subchunk1Id[0] = 'f'; header.subchunk1Id[1] = 'm'; header.subchunk1Id[2] = 't'; header.subchunk1Id[3] = ' ';
    header.subchunk1Size = 16;
    header.audioFormat = 1;
    header.numChannels = 1;
    header.sampleRate = rate;
    header.bitsPerSample = 16;
    header.byteRate = rate * header.numChannels * (header.bitsPerSample / 8);
    header.blockAlign = header.numChannels * (header.bitsPerSample / 8);
    header.subchunk2Id[0] = 'd'; header.subchunk2Id[1] = 'a'; header.subchunk2Id[2] = 't'; header.subchunk2Id[3] = 'a';
    header.subchunk2Size = static_cast<uint32_t>(data.size() * sizeof(int16_t));
    header.chunkSize = 36 + header.subchunk2Size;

    file.write(reinterpret_cast<const char*>(&header), sizeof(WavHeader));
    file.write(reinterpret_cast<const char*>(data.data()), header.subchunk2Size);

    return true;
}
