#pragma once
#include <cstdint>
struct WavHeader {
    //RIFF цепочка------------------------------------
    char     RIFF[4];       // строка RIFF
    uint32_t ChunkSize;     // размер цепочки
    char     WAV[4];        // WAV формат
    //fmt цепочка-------------------------------------
    char     fmt[4];        // строка fmt 
    uint32_t FmtChunkSize;  // размер цепочки
    uint16_t AudioFormat;   // аудио формат
    uint16_t Channels;      // количество аудиоканалов
    uint32_t SampleRate;    // Частота дискретизации
    uint32_t ByteRate;      // количество байт в секунду
    uint16_t BlockAlign;    // количество байт для одного семпла на все каналы
    uint16_t BitsPerSample; // количество бит в семпле
    //data цепочка------------------------------------
    char     Data[4];       // строка DATA 
    uint32_t DataSize;      // размер области данных
};