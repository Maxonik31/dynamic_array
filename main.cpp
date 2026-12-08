#include "DynamicArray.h"
#include <windows.h>
#include <stdexcept>
#include <string>

template <typename T>
DynamicArray<T> vvodDynamicArray() {
    size_t size;
    std::cout << "введите размер массива: " << "\n";
    std::cin >> size;
    DynamicArray<T> arr(size);
    for (size_t i = 0; i < size; ++i) {
        T value;
        std::cout << "введите значение для индекса " << i << ": " << "\n";
        std::cin >> value;
        arr.setter(i, value);
    }
    return arr;
}

int main() {
    SetConsoleOutputCP(65001);

    std::cout << "ЧИСЛОВОЙ ТИП (int)" << "\n";
    std::cout << "введите ПЕРВЫЙ массив:" << "\n";
    DynamicArray<int> arr1 = vvodDynamicArray<int>();
    std::cout << "первый массив: " << "\n";
    std::cout << arr1 << "\n";

    std::cout << "введите ВТОРОЙ массив:" << "\n";
    DynamicArray<int> arr2 = vvodDynamicArray<int>();
    std::cout << "второй массив: " << "\n";
    std::cout << arr2 << "\n";

    std::cout << "\n";
    std::cout << "КОНСТРУКТОР КОПИРОВАНИЯ" << "\n";
    DynamicArray<int> arr3 = arr1;
    std::cout << "скопированный массив: " << "\n";
    std::cout << arr3 << "\n";

    std::cout << "\n";
    std::cout << "РАССТОЯНИЕ МЕЖДУ МАССИВАМИ" << "\n";
    std::cout << "расстояние: " << arr1.dist(arr2) << "\n";

    std::cout << "\n";
    std::cout << "ДОБАВЛЕНИЕ ЭЛЕМЕНТА" << "\n";
    int value;
    std::cout << "введите значение для добавления в конец первого массива (от -100 до 100): " << "\n";
    std::cin >> value;
    arr1.append(value);
    std::cout << "первый массив после добавления: " << "\n";
    std::cout << arr1 << "\n";

    std::cout << "\n";
    std::cout << "СЛОЖЕНИЕ МАССИВОВ" << "\n";
    arr1.summ(arr2);
    std::cout << "первый массив после сложения со вторым: " << "\n";
    std::cout << arr1 << "\n";

    std::cout << "\n";
    std::cout << "НЕЧИСЛОВОЙ ТИП (std::string)" << "\n";
    std::cout << "введите ПЕРВЫЙ массив строк:" << "\n";
    DynamicArray<std::string> str1 = vvodDynamicArray<std::string>();
    std::cout << "первый массив строк: " << "\n";
    std::cout << str1 << "\n";

    std::cout << "введите ВТОРОЙ массив строк:" << "\n";
    DynamicArray<std::string> str2 = vvodDynamicArray<std::string>();
    std::cout << "второй массив строк: " << "\n";
    std::cout << str2 << "\n";

    std::cout << "\n";
    std::cout << "ДОБАВЛЕНИЕ ЭЛЕМЕНТА В МАССИВ СТРОК" << "\n";
    std::string strValue;
    std::cout << "введите строку для добавления в конец первого массива: " << "\n";
    std::cin >> strValue;
    str1.append(strValue);
    std::cout << "первый массив строк после добавления: " << "\n";
    std::cout << str1 << "\n";

    // ~~~Тестирование
    std::cout << "\n";
    std::cout << "ТЕСТИРОВАНИЕ ИСКЛЮЧЕНИЙ\n";

    std::cout << "1. Тест std::invalid_argument на значение вне диапазона -100..100:\n";
    try {
        arr1.setter(0, 150);
        std::cout << "Исключение не сработало!\n";
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Сработало исключение: " << e.what() << "\n";
    }

    std::cout << "\n";
    std::cout << "2. Тест std::out_of_range на индекс за границами массива:\n";
    try {
        int val = arr1.getter(1000);
        std::cout << "Исключение не сработало!\n";
    }
    catch (const std::out_of_range& e) {
        std::cout << "Сработало исключение: " << e.what() << "\n";
    }

    std::cout << "\n";
    std::cout << "3. Тест std::bad_alloc на ошибку выделения памяти:\n";
    try {
        std::cout << "Попытка создать массив размером 10 триллионов элементов...\n";
        DynamicArray<int> huge_arr(10000000000000ULL);
        std::cout << "Исключение не сработало!\n";
    }
    catch (const std::bad_alloc& e) {
        std::cout << "Сработало исключение: " << e.what() << "\n";
    }

    std::cout << "\n";
    std::cout << "4. Тест std::invalid_argument на разные размеры массивов в dist():\n";
    try {
        DynamicArray<int> a(2);
        DynamicArray<int> b(10);
        double d = a.dist(b);
        std::cout << "Исключение не сработало!\n";
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Сработало исключение: " << e.what() << "\n";
    }

    std::cout << "\n";
    std::cout << "5. Тест std::bad_typeid на расстояние для массивов строк:\n";
    try {
        DynamicArray<std::string> str3 = str2; //копия, чтобы размеры совпадали
        double d = str3.dist(str2);
        std::cout << "расстояние: " << d << "\n";
        std::cout << "Исключение не сработало!\n";
    }
    catch (const std::bad_typeid& e) {
        std::cout << "Сработало исключение: " << e.what() << "\n";
    }

    std::cout << "\n";
    std::cout << "6. Тест std::bad_typeid на вычитание массивов строк:\n";
    try {
        str1.subtract(str2);
        std::cout << "Исключение не сработало!\n";
    }
    catch (const std::bad_typeid& e) {
        std::cout << "Сработало исключение: " << e.what() << "\n";
    }

    std::cin.ignore();
    std::cin.get();

    return 0;
}
