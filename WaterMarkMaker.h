#pragma once

#include "WavHandler.h"
#include "Coder.h"
#include "WatermarkHandler.h"

class WaterMarkMaker
{
private:
	WavHandler WavHandler;
	Coder Coder;
	WatermarkHandler WMHandler;
public:
	//Возвращает длину сообщения
	//-1 при ошибке чтения файла
	int Watermark_Make(std::string inputFile, std::string outputFile, std::string msg, int seed, int n, char start_point);
};