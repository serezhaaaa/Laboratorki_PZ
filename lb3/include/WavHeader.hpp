#pragma once
#include <cstdint>

#pragma pack(push, 1)
struct WavHeader {
    char     chunkId[4];       // "RIFF"
    uint32_t chunkSize;        // Размер файла minus 8 байт (36 + subchunk2Size)
    char     format[4];        // "WAVE"
    char     subchunk1Id[4];   // "fmt "
    uint32_t subchunk1Size;    // Размер подзаголовка формата (16 для PCM)
    uint16_t audioFormat;      // Формат аудио (1 = PCM uncompressed)
    uint16_t numChannels;      // Количество каналов (1 = Моно, 2 = Стерео)
    uint32_t sampleRate;       // Частота дискретизации (например, 44100 Hz)
    uint32_t byteRate;         // sampleRate * numChannels * bitsPerSample / 8
    uint16_t blockAlign;       // numChannels * bitsPerSample / 8
    uint16_t bitsPerSample;    // Глубина звука в битах (16 bit)
    char     subchunk2Id[4];   // "data"
    uint32_t subchunk2Size;    // Размер аудиоданных в байтах (numSamples * 2)
};
#pragma pack(pop)
