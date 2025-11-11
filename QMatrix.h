#pragma once
#include <vector>

class QMatrix {
private:
    //p - размер матрицы, n - степень матрицы Фибоначчи
    int p, n;    
    //Матрица
    std::vector<std::vector<int>> Q; 

    // Метод для вычисления чисел Фибоначчи
    int fib(int n);

    // Метод для создания Q-матрицы
    void create();

public:
    // Конструктор класса QMatrix
    QMatrix(int p, int n) : p(p), n(n), Q(p + 1, std::vector<int>(p + 1)) {
        create();
    }  

    // Метод для получения значений в матрице
    std::vector<std::vector<int>>& getMatrix()  {
        return Q;
    }
};