#include "WatermarkHandler.h"

std::vector<bool> WatermarkHandler::convertToBits(char start_point)
{
    std::vector<bool> bits;

    // Получение двоичного представления
    std::bitset<CHAR_SIZE> binary(start_point);
    for (int i = 0; i < binary.size(); ++i)
    {
        bits.push_back(binary[i]);
    }

    return bits;
}

int WatermarkHandler::Calc_step()
{
    int rand_num = rand() % 8 + 1;

    //семплы на 1, 2, 4 байта
    if ((BitsPerSample / 8) != 3)
    {
        switch (rand_num)
        {
        case 1: return 4;
        case 2: return 8;
        case 3: return 12;
        case 4: return 16;
        case 5: return 20;
        case 6: return 24;
        case 7: return 32;
        case 8: return 64;
        }
    }
    //семплы на 3 байта
    else
    {
        switch (rand_num)
        {
        case 1: return 3;
        case 2: return 6;
        case 3: return 9;
        case 4: return 12;
        case 5: return 15;
        case 6: return 18;
        case 7: return 24;
        case 8: return 48;
        }
    }
}

void WatermarkHandler::ClearAudio(char start_point)
{
    long int offset = 0;
    int kol = 0;
    int nums = 0;
    do {
        nums++;
        kol = 0;
        offset = 0;
        std::vector<bool> tempVector;
        for (offset; offset < data.size();)
        {
            if (data[offset] & (1 << 0)) //в младшем бите 1
            {
                tempVector.push_back(1);
            }
            else
            {
                tempVector.push_back(0);
            }
            // Если вектор переполнен, удаляем первый элемент
            if (tempVector.size() > 8) {
                tempVector.erase(tempVector.begin());
            }

            // Проверяем равенство нужному символу
            if (tempVector.size() == 8)
            {
                std::bitset<CHAR_SIZE> binary;
                for (int i = 0; i < binary.size(); ++i)
                {
                    binary[i] = tempVector[i];

                }
                char tempChar = (char)(binary.to_ulong());

                if (tempChar == start_point)
                {
                    //инвертирует последний бит
                    data[offset] ^= (1 << 0);
                    kol++;
                }
            }
            offset += (BitsPerSample / 8);
        }
    } while (kol != 0);

}

void WatermarkHandler::SetVar(std::vector<uint8_t> data, uint32_t ByteRate, uint16_t BitsPerSample)
{
    this->data = data;
    this->ByteRate = ByteRate;
    this->BitsPerSample = BitsPerSample;
}

bool WatermarkHandler::Make_Watermark(std::vector<bool> msg, unsigned seed, char start_point)
{
    //зачистка аудио от стартовых символов
    ClearAudio(start_point);

    //переводим символ стартовой точки в булевый вектор
    std::vector<bool> start_point_bits = convertToBits(start_point);

    //Подсчет количества целых секунд аудио
    int seconds = data.size() / ByteRate;

    //частота сообщений
    int sec_per_msg = 1 + (data.size() / ByteRate) / 10;
    //В каждую секунду аудио необходимо встроить стартовый символ и сообщение

    long int offset = 0;//итератор блока данных

    for (long int i = 0; i < seconds; i++)
    {
        if (offset >= data.size()) break;
        //встраиваем стартовый символ
        //8 бит встраиваются в 8 последовательных семплов          
        for (bool bit : start_point_bits)
        {
            if (offset >= data.size()) break;
            if (bit != 1)
            {
                data[offset] &= ~(1 << 0); //ноль в младший бит семпла
            }
            else
            {
                data[offset] |= (1 << 0); //единицу в младший бит семпла
            }
            offset += (BitsPerSample / 8);
        }


        if (offset >= data.size()) break;
        //встраиваем сообщение
        //задаем сид генератора псевдослучайных чисел
        //обновляем для каждого сообщения
        srand(seed);

        for (bool bit : msg)
        {
            if (offset >= data.size()) break;
            if (bit != 1)
            {
                data[offset] &= ~(1 << 0); //ноль в младший бит семпла
            }
            else
            {
                data[offset] |= (1 << 0); //единицу в младший бит семпла
            }
            offset += Calc_step();
        }

        offset = ByteRate * (i + 1) * sec_per_msg; //переводим итератор на начало следующей секунды
    }
    return true;
}

bool WatermarkHandler::Read_Watermark(unsigned seed, char start_point, int msg_size)
{
    //переводим символ стартовой точки в булевый вектор
    std::vector<bool> start_point_bits = convertToBits(start_point);

    //Количество предполагаемых сообщений 
    int sec_per_msg = 1 + (data.size() / ByteRate) / 10;

    int msg_num = data.size() / ByteRate * sec_per_msg;
    int msg_kol = 0;

    long int offset = 0;//итератор блока данных

    std::vector<std::vector<bool>> msg_list;


    for (offset; offset < data.size();)
    {
        std::vector<bool> tempVector;
        // bool StartNotFound = true;
        bool firstFound = false;

        while (!firstFound && offset < data.size())
        {
            if (offset >= data.size()) break;

            //стартовый символ
            if (data[offset] & (1 << 0)) //в младшем бите 1
            {
                tempVector.push_back(1);
            }
            else
            {
                tempVector.push_back(0);
            }
            // Если вектор переполнен, удаляем первый элемент
            if (tempVector.size() > 8) {
                tempVector.erase(tempVector.begin());
            }

            // Проверяем равенство нужному символу
            if (tempVector.size() == 8)
            {
                std::bitset<CHAR_SIZE> binary;
                for (int i = 0; i < binary.size(); ++i)
                {
                    binary[i] = tempVector[i];

                }
                char tempChar = (char)(binary.to_ulong());

                if (tempChar == start_point)
                {
                    firstFound = true;
                }
            }
            offset += (BitsPerSample / 8);
        }


        if (firstFound) {

            if (offset >= data.size()) break;
            //считывание сообщения

            //задаем сид генератора псевдослучайных чисел
            srand(seed);

            std::vector<bool> msgVector;

            for (int k = 0; k < msg_size; k++)
            {
                if (data[offset] & (1 << 0)) //в младшем бите 1
                {
                    msgVector.push_back(1);
                }
                else
                {
                    msgVector.push_back(0);
                }
                offset += Calc_step();
                if (offset >= data.size()) break;
            }

            msg_list.push_back(msgVector);

        }
    }

    this->msg_list = msg_list;

    if (msg_list.size() != 0) return true;
    else return false;
}
