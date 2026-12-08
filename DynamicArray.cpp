#include "DynamicArray.h"
#include <cmath>
#include <string>

template <typename T>
DynamicArray<T>::DynamicArray(size_t n) {
    size = n;
    arr = new T[size]();
}

template <typename T>
DynamicArray<T>::~DynamicArray() {
    delete[] arr;
}

template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray& arr1) { //arr1 берет обычный arr
    size = arr1.size;
    arr = new T[size];
    for (size_t i = 0; i < size; ++i) {
        arr[i] = arr1.arr[i];
    }
}

template <typename T>
void DynamicArray<T>::print() const {
    for (size_t i = 0; i < size; ++i) {
        std::cout << arr[i] << "; ";
    }
    std::cout << "\n";
}

template <typename T>
size_t DynamicArray<T>::getSize() const {
    return size;
}

template <typename T>
void DynamicArray<T>::setter(size_t i, T value) {
    if (i >= size) {
        throw std::out_of_range("Индекс за границами массива");
    }
    if constexpr (std::is_integral_v<T>) {
        if (value > 100 or value < -100) {
            throw std::invalid_argument("Значение должно быть от -100 до 100");
        }
    }
    arr[i] = value;
}

template <typename T>
T DynamicArray<T>::getter(size_t index) const {
    if (index >= size) {
        throw std::out_of_range("Индекс за границами массива");
    }
    return arr[index];
}

template <typename T>
void DynamicArray<T>::append(T value) {
    if constexpr (std::is_integral_v<T>) {
        if (value > 100 or value < -100) {
            throw std::invalid_argument("Значение должно быть от -100 до 100");
        }
    }
    T* newArr = new T[size + 1];

    for (size_t i = 0; i < size; ++i) {
        newArr[i] = arr[i];
    }

    newArr[size] = value;
    delete[] arr;
    arr = newArr;
    size++;
}

template <typename T>
void DynamicArray<T>::summ(const DynamicArray& arr1){
     for (size_t i = 0; i < size; ++i) {
        T valueToAdd = T();
        if (i < arr1.size) { //проверка индекса
            valueToAdd = arr1.arr[i]; 
        }
        arr[i] += valueToAdd;
    }
}

template <typename T>
void DynamicArray<T>::subtract(const DynamicArray& arr1){
    if constexpr (!std::is_arithmetic_v<T>) {
        throw std::bad_typeid();
    } else {
        for (size_t i = 0; i < size; ++i) {
            T valueToAdd = T();
            if (i < arr1.size) { //проверка индекса
                valueToAdd = arr1.arr[i];
            }
            arr[i] -= valueToAdd;
        }
    }
}

template <typename T>
double DynamicArray<T>::dist(const DynamicArray& arr1) const {
    if (size != arr1.size) {
        throw std::invalid_argument("Размеры массивов должны совпадать");
    }
    if constexpr (std::is_arithmetic_v<T>) {
        double sum = 0;
        for (size_t i = 0; i < size; ++i) {
            double diff = arr[i] - arr1.arr[i];
            sum += diff * diff;
        }
        return std::sqrt(sum);
    }

    throw std::bad_typeid();
}

template <typename T>
std::ostream& operator<<(std::ostream& stream, const DynamicArray<T>& arr) {
    for (size_t i = 0; i < arr.getSize(); ++i) {
        stream << arr.getter(i) << "; ";
    }
    return stream;
}

template class DynamicArray<int>;
template class DynamicArray<std::string>;

template std::ostream& operator<<(std::ostream& stream, const DynamicArray<int>& arr);
template std::ostream& operator<<(std::ostream& stream, const DynamicArray<std::string>& arr);
