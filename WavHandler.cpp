#include "WavHandler.h"

bool WavHandler::ReadFile(std::string& inputFile)
{
    std::ifstream inFile(inputFile, std::ios::binary);
    if (!inFile) {
        return false;
    }

    //Читает заголовок
    inFile.read(reinterpret_cast<char*>(&header), sizeof(header));
    if (std::string(header.RIFF, 4) != "RIFF" || std::string(header.WAV, 4) != "WAVE" || std::string(header.Data, 4) != "data") {
        return false;
    }

    // Читает блок данных
    std::vector<uint8_t> inputdata(header.DataSize);
    inFile.read(reinterpret_cast<char*>(inputdata.data()), header.DataSize);
    data = inputdata;

    inFile.close();

    return true;
}

bool WavHandler::WriteFile(std::string& outputFile)
{
    std::ofstream outFile(outputFile, std::ios::binary);
    if (!outFile) {
        return false;
    }

    // Пишет заголовок
    outFile.write(reinterpret_cast<char*>(&header), sizeof(header));
    // Пишет блок данных
    outFile.write(reinterpret_cast<char*>(data.data()), data.size());
    outFile.close();

    return true;
}

WavHeader WavHandler::getHeader()
{
    return header;
}

void WavHandler::setHeader(WavHeader newHeader)
{
    this->header = newHeader;
}

std::vector<uint8_t> WavHandler::getData()
{
    return data;
}

void WavHandler::setData(std::vector<uint8_t> newData)
{
    this->data = newData;
}

uint32_t WavHandler::getByteRate()
{
    return this->header.ByteRate;
}

uint16_t WavHandler::getBitsPerSample()
{
    return this->header.BitsPerSample;
}
