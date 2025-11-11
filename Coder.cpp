#include "Coder.h"

std::vector<std::vector<int>> Coder::msg_to_matrix(std::vector<int>& msg_vec)
{
    //получаем размер матрицы
    int size = static_cast<int>(std::ceil(std::sqrt(msg_vec.size())));
    //создаем матрицу для сообщения
    std::vector<std::vector<int>> matr(size, std::vector<int>(size, 0));
    //заполняем матрицу
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            int k = j + size * i;
            if (k < msg_vec.size()) {
                matr[i][j] = msg_vec[k];
            }
            else {
                break;
            }
        }
    }
    return matr;
}

std::vector<std::vector<int>> Coder::mult_matrix(std::vector<std::vector<int>> msg, std::vector<std::vector<int>> Q)
{
    int size = msg.size();
    std::vector<std::vector<int>> result(size, std::vector<int>(size, 0));
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            for (int k = 0; k < size; ++k) {
                result[i][j] += msg[i][k] * Q[k][j];
            }
        }
    }
    return result;
}

std::vector<bool> Coder::convertToBits(std::vector<std::vector<int>> matrix)
{
    std::vector<bool> bits;

    for (std::vector<int> rows : matrix) {
        for (int number : rows) {
            // Получение двоичного представления
            std::bitset<INT_SIZE> binary(number);
            for (int i = 0; i < binary.size(); ++i) {
                bits.push_back(binary[i]);
            }
        }
    }
    return bits;
}

std::vector<std::vector<int>> Coder::convertFromBits(std::vector<bool> bits)
{
    int size = std::sqrt(bits.size() / INT_SIZE); //размер матрицы сообщения

    if (size == 1) size = 2;


    std::vector<std::vector<int>>  matrix(size, std::vector<int>(size, 0)); //создаем матрицу для сообщения

    for (int i = 0; i < size; ++i)
    {
        for (int j = 0; j < size; ++j)
        {
            //нужно получить битсет 32 бит
            std::bitset<INT_SIZE> binary;
            for (int i = 0; i < binary.size(); ++i) {
                binary[i] = bits.front();
                bits.erase(bits.begin());
            }
            //записываем в ячейку матрицы
            matrix[i][j] = (int)(binary.to_ulong());
            if (bits.size() == 0) break;
        }
        if (bits.size() == 0) break;
    }
    return matrix;
}

std::vector<int> Coder::string_to_int(std::string msg)
{
    std::vector<int> msg_vector;

    for (char c : msg)
        msg_vector.push_back(c);

    return msg_vector;
}

std::string Coder::msg_from_matrix(std::vector<std::vector<int>> matrix)
{
    std::string msg;

    for (std::vector<int> rows : matrix)
    {
        for (int number : rows)
        {
            if (number != 0) msg.push_back(number);
        }
    }
    return msg;
}

std::vector<bool> Coder::Incode(std::string msg, int key)
{
    //переводим каждый символ сообщения в инты
    std::vector<int> msg_vector = string_to_int(msg);

    //перевод вектора интов в матрицу
    std::vector<std::vector<int>> msg_matrix = msg_to_matrix(msg_vector);

    //создаем Q-матрицу
    QMatrix qmatrix = QMatrix(static_cast<int>(std::ceil(std::sqrt(msg_vector.size()))) - 1, key);

    //умножить матрицу сообщения на Q-матрицу
    std::vector<std::vector<int>> coded_matrix = mult_matrix(msg_matrix, qmatrix.getMatrix());

    //перевод закодированной матрицы в булевый вектор
    std::vector<bool> coded_msg_bits = convertToBits(coded_matrix);

    return coded_msg_bits;
}

std::string Coder::Decode(std::vector<bool> coded_msg_bits, int key)
{
    //переводим булевый вектор в закодированную матрицу
    std::vector<std::vector<int>> coded_matrix = convertFromBits(coded_msg_bits);

    std::string msg;

    if (coded_matrix.size() > 1)
    {
        //создаем Q-матрицу
        QMatrix qmatrix = QMatrix(coded_matrix.size() - 1, -key);

        //декодирование матрицы
        std::vector<std::vector<int>> decoded_matrix = mult_matrix(coded_matrix, qmatrix.getMatrix());

        //восстанавление сообщения
        msg = msg_from_matrix(decoded_matrix);
    }
    else  msg = "Message corrupted";

    return msg;
}
