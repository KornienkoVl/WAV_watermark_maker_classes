#include "WaterMarkReader.h"

std::vector<std::string> WaterMarkReader::Watermark_Read(std::string inputFile, int seed, int n, char start_point, int msg_size)
{
	std::vector<std::string> messages;
	//Читаем файл
	if (!WavHandler.ReadFile(inputFile)) { std::vector<std::string> nullVector; return nullVector; }

	WMHandler.SetVar(WavHandler.getData(), WavHandler.getByteRate(), WavHandler.getBitsPerSample());
	//Читаем водяной знак
	WMHandler.Read_Watermark(seed, start_point, msg_size);
	//Получаем набор булевых векторов
	std::vector<std::vector<bool>> msglist = WMHandler.getMsgList();
	//Декодируем полученные сообщения
	for (std::vector <bool> msg : msglist)
	{
		if (msg.size() != 0)
		{
			std::string one_msg = Coder.Decode(msg, n);
			messages.push_back(one_msg);
		}
	}
	return messages;
}
