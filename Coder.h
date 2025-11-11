#pragma once
#include <vector>
#include <cmath>
#include <bitset>

#include "QMatrix.h"
#define INT_SIZE 32
class Coder
{
private:

    //Превращаем вектор сообщения в матрицу
    std::vector<std::vector<int>> msg_to_matrix(std::vector<int>& msg_vec);

    //Умножение матрицы сообщения на Q-матрицу
    std::vector<std::vector<int>> mult_matrix(std::vector<std::vector<int>> msg, std::vector<std::vector<int>> Q);

    //Превращаем матрицу интов в булевый вектор
    std::vector<bool> convertToBits(std::vector<std::vector<int>>  matrix);

    //Получаем матрицу интов из булевого вектора
    std::vector<std::vector<int>> convertFromBits(std::vector<bool> bits);

    //Превращаем строку в вектор интов
    std::vector<int> string_to_int(std::string msg);

    //Получаем строку сообщения из матрицы интов
    std::string msg_from_matrix(std::vector<std::vector<int>> matrix);

public:
    //Кодирование сообщения. На вход: сообщение в виде строки string, разряд матрицы кодирования
    //Возвращает последовательность бит закодированного сообщения
    std::vector<bool> Incode(std::string msg, int key);

    //Декодирование сообщения. На вход: булевый вектор, разряд матрицы кодирования
    //Возвращает сообщение в виде строки string
    std::string Decode(std::vector<bool> coded_msg_bits, int key);

};