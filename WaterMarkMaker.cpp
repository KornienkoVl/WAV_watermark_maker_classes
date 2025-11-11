#include "WaterMarkMaker.h"

int WaterMarkMaker::Watermark_Make(std::string inputFile, std::string outputFile, std::string msg, int seed, int n, char start_point)
{
	//Читаем файл
	if (!WavHandler.ReadFile(inputFile)) return -1; //Код ошибки при чтении файла
	//Кодируем сообщение
	std::vector<bool> coded_msg_bits = Coder.Incode(msg, n);
	//Получаем длину сообщения
	int msg_size = coded_msg_bits.size();
	//Инициализация обработчика водяного знака
	WMHandler.SetVar(WavHandler.getData(), WavHandler.getByteRate(), WavHandler.getBitsPerSample());
	//Создание водяного знака
	WMHandler.Make_Watermark(coded_msg_bits, seed, start_point);
	//Заменяем блок данных на модифицированный
	WavHandler.setData(WMHandler.getData());
	//Пишем файл с оригинальным заголовком и блоком данных с водяным знаком
	if (!WavHandler.WriteFile(outputFile)) return -1;
	return msg_size;
}
