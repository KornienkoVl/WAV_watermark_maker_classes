#pragma once
#include <vector>
#include <bitset>
#define CHAR_SIZE 8

class WatermarkHandler
{
private:

    std::vector<uint8_t>	data;
    uint32_t ByteRate;
    uint16_t BitsPerSample;
    std::vector<std::vector<bool>> msg_list; //список всех булевых векторов сообщения, которые были прочитаны из аудио

    std::vector<bool> convertToBits(char start_point);

    //выбор шага встраивания сообщения
    int Calc_step();

    //зачистка аудио от стартовых знаков
    void ClearAudio(char start_point);
   
public:

    void SetVar(std::vector<uint8_t> data, uint32_t ByteRate, uint16_t BitsPerSample);


    //Нанесение сообщения на блок данных
    bool Make_Watermark(std::vector<bool> msg, unsigned seed, char start_point);
	
    //Чтение сообщения из блока данных
    bool Read_Watermark(unsigned seed, char start_point, int msg_size);

    std::vector<std::vector<bool>> getMsgList()
    {
        return msg_list;
    }
    std::vector<uint8_t> getData()
    {
        return data;
    }

};