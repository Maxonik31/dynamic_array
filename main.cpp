#include "DynamicArray.h"
#include <windows.h>
#include <stdexcept>
#include <string>
#include <utility>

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

void pechatPoZnacheniyu(DynamicArray<int> arr) {
    std::cout << "адрес первого элемента внутри функции: " << arr.begin() << "\n";
    std::cout << "элементы массива: " << "\n";
    std::cout << arr << "\n";
    std::cout << "размер массива внутри функции: " << arr.getSize() << "\n";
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

    // ~~~Операторы
    std::cout << "\n";
    std::cout << "ОПЕРАТОР ОБРАЩЕНИЯ ПО ИНДЕКСУ []" << "\n";
    std::cout << "введите значение для arr1[0] (от -100 до 100): " << "\n";
    std::cin >> value;
    arr1[0] = value;
    std::cout << "arr1[0] = " << arr1[0] << "\n";
    std::cout << "весь массив: " << "\n";
    std::cout << arr1 << "\n";

    std::cout << "\n";
    std::cout << "7. Тест std::out_of_range при обращении по индексу []:\n";
    try {
        arr1[1000] = 5;
        std::cout << "Исключение не сработало!\n";
    }
    catch (const std::out_of_range& e) {
        std::cout << "Сработало исключение: " << e.what() << "\n";
    }

    std::cout << "\n";
    std::cout << "8. Тест при записи через [] (значение вне -100..100):\n";
    try {
        arr1[0] = 150;
        std::cout << "Исключение не сработало!\n";
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Сработало исключение: " << e.what() << "\n";
    }

    std::cout << "\n";
    std::cout << "ОПЕРАТОРЫ СРАВНЕНИЯ == И !=" << "\n";
    DynamicArray<int> arr4 = arr1;
    std::cout << "arr1 == arr4: " << (arr1 == arr4) << "\n";
    std::cout << "arr1 != arr4: " << (arr1 != arr4) << "\n";
    std::cout << "arr1 == arr2: " << (arr1 == arr2) << "\n";
    std::cout << "arr1 != arr2: " << (arr1 != arr2) << "\n";

    std::cout << "\n";
    std::cout << "ОПЕРАТОРЫ += И -=" << "\n";
    DynamicArray<int> arr5 = arr1;
    arr5 += arr2;
    std::cout << "arr1 после arr1 += arr2: " << "\n";
    std::cout << arr5 << "\n";
    arr5 -= arr2;
    std::cout << "arr1 после arr1 -= arr2 (должен стать как и был): " << "\n";
    std::cout << arr5 << "\n";

    std::cout << "\n";
    std::cout << "СОСТАВНЫЕ ОПЕРАТОРЫ += И -= ДЛЯ ЧИСЛА" << "\n";
    DynamicArray<int> arr6(3);
    arr6[0] = 10;
    arr6[1] = 20;
    arr6[2] = 30;
    std::cout << "массив до операций: " << "\n";
    std::cout << arr6 << "\n";
    arr6 += 5;
    std::cout << "массив после arr6 += 5: " << "\n";
    std::cout << arr6 << "\n";
    arr6 -= 5;
    std::cout << "массив после arr6 -= 5 (должен стать как и был): " << "\n";
    std::cout << arr6 << "\n";

    std::cout << "\n";
    std::cout << "9. Тест std::invalid_argument при += числа, если элемент выйдет за -100..100:\n";
    try {
        DynamicArray<int> arr7(1);
        arr7[0] = 100;
        arr7 += 5;
        std::cout << "Исключение не сработало!\n";
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Сработало исключение: " << e.what() << "\n";
    }


    // ~~~Правило пяти
    std::cout << "\n";
    std::cout << "ПРАВИЛО ПЯТИ" << "\n";

    std::cout << "\n";
    std::cout << "ОПЕРАТОР ПРИСВАИВАНИЯ КОПИРОВАНИЕМ" << "\n";
    DynamicArray<int> arr8(1);
    arr8 = arr2;
    std::cout << "arr8 после arr8 = arr2: " << "\n";
    std::cout << arr8 << "\n";

    std::cout << "\n";
    std::cout << "САМОПРИСВАИВАНИЕ" << "\n";
    arr8 = arr8;
    std::cout << "arr8 после arr8 = arr8: " << "\n";
    std::cout << arr8 << "\n";

    std::cout << "\n";
    std::cout << "ЦЕПОЧЕЧНОЕ ПРИСВАИВАНИЕ" << "\n";
    DynamicArray<int> arr9(1);
    DynamicArray<int> arr10(1);
    arr9 = arr10 = arr1;
    std::cout << "arr9 после arr9 = arr10 = arr1: " << "\n";
    std::cout << arr9 << "\n";
    std::cout << "arr10 после arr9 = arr10 = arr1: " << "\n";
    std::cout << arr10 << "\n";

    std::cout << "\n";
    std::cout << "КОНСТРУКТОР ПЕРЕМЕЩЕНИЯ (move)" << "\n";
    DynamicArray<int> arr11 = arr1;
    std::cout << "адрес первого элемента arr11 до move: " << arr11.begin() << "\n";
    DynamicArray<int> arr12 = std::move(arr11);
    std::cout << "адрес первого элемента arr12 после move: " << arr12.begin() << "\n";
    std::cout << "arr12 после move: " << "\n";
    std::cout << arr12 << "\n";
    std::cout << "размер arr11 после move (источник обнулён): " << arr11.getSize() << "\n";
    std::cout << "размер arr12 после move: " << arr12.getSize() << "\n";

    std::cout << "\n";
    std::cout << "ОПЕРАТОР ПРИСВАИВАНИЯ С ПЕРЕМЕЩЕНИЕМ" << "\n";
    DynamicArray<int> arr13 = arr1;
    DynamicArray<int> arr14(1);
    arr14 = std::move(arr13);
    std::cout << "адрес первого элемента arr14 после move: " << arr14.begin() << "\n";
    std::cout << "arr14 после move: " << "\n";
    std::cout << arr14 << "\n";
    std::cout << "размер arr13 после move (источник обнулён): " << arr13.getSize() << "\n";
    DynamicArray<int>& sameArr = arr14;
    arr14 = std::move(sameArr);
    std::cout << "размер arr14 после самоперемещения (arr14 = std::move(sameArr)): " << arr14.getSize() << "\n";
    std::cout << arr14 << "\n";

    std::cout << "\n";
    std::cout << "ПЕРЕДАЧА МАССИВА В ФУНКЦИЮ ПО ЗНАЧЕНИЮ" << "\n";
    DynamicArray<int> arr15 = arr1;
    std::cout << "адрес первого элемента arr15: " << arr15.begin() << "\n";
    std::cout << "ДО move (передача по значению — копирование): " << "\n";
    pechatPoZnacheniyu(arr15);
    std::cout << "размер arr15 после вызова (массив остался прежним): " << arr15.getSize() << "\n";
    std::cout << "\n";
    std::cout << "ПОСЛЕ move (передача по значению — перенос указателя): " << "\n";
    pechatPoZnacheniyu(std::move(arr15));
    std::cout << "размер arr15 после вызова (источник обнулён): " << arr15.getSize() << "\n";
    std::cout << "arr15 после move: " << "\n";
    std::cout << arr15 << "\n";

    std::cin.ignore();
    std::cin.get();

    return 0;
}
