#pragma once
#include "WavHeader.h"
#include <vector>
#include <string>
#include <iostream>
#include <fstream>

class WavHandler
{
private:
	WavHeader				header;		//заголовок файла
	std::vector<uint8_t>	data;		//данные
public:
	//Открывает wav-файл и читает заголовок и блок данных. 
    //Возвращает true, если файл прочитан успешно.
	bool ReadFile(std::string& inputFile);

	//Создает wav-файл из заголовка и блока данных в объекте класса
    //Возвращает true, если файл записан успешно.
	bool WriteFile(std::string& outputFile);

	//Вспомогательные методы для получения и изменения полей объекта класса
	WavHeader getHeader();
	void setHeader(WavHeader newHeader);

	std::vector<uint8_t> getData();
	void setData(std::vector<uint8_t> newData);

	uint32_t getByteRate();

	uint16_t getBitsPerSample();

};