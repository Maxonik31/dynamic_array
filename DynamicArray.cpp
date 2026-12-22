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
DynamicArray<T>::DynamicArray(DynamicArray&& arr1) {
    arr = arr1.arr;
    size = arr1.size;
    arr1.arr = nullptr;
    arr1.size = 0;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray& arr1) {
    if (this == &arr1) {
        return *this;
    }
    T* newArr = new T[arr1.size];
    for (size_t i = 0; i < arr1.size; ++i) {
        newArr[i] = arr1.arr[i];
    }
    delete[] arr;
    arr = newArr;
    size = arr1.size;
    return *this;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(DynamicArray&& arr1) {
    if (this == &arr1) {
        return *this;
    }
    delete[] arr;
    arr = arr1.arr;
    size = arr1.size;
    arr1.arr = nullptr;
    arr1.size = 0;
    return *this;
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
DynamicArray<T>::Reference::Reference(DynamicArray& array1, size_t index1) : array(array1), index(index1) {
}

template <typename T>
DynamicArray<T>::Reference::operator T() const {
    return array.getter(index);
}

template <typename T>
typename DynamicArray<T>::Reference& DynamicArray<T>::Reference::operator=(const T& value) {
    array.setter(index, value);
    return *this;
}

template <typename T>
typename DynamicArray<T>::Reference DynamicArray<T>::operator[](size_t index) {
    if (index >= size) {
        throw std::out_of_range("Индекс за границами массива");
    }
    return Reference(*this, index);
}

template <typename T>
T DynamicArray<T>::operator[](size_t index) const {
    return getter(index);
}

template <typename T>
bool DynamicArray<T>::operator==(const DynamicArray& arr1) const {
    if (size != arr1.size) {
        return false;
    }
    for (size_t i = 0; i < size; ++i) {
        if (arr[i] != arr1.arr[i]) {
            return false;
        }
    }
    return true;
}

template <typename T>
bool DynamicArray<T>::operator!=(const DynamicArray& arr1) const {
    return !(*this == arr1);
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator+=(const DynamicArray& arr1) {
    summ(arr1);
    return *this;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator-=(const DynamicArray& arr1) {
    subtract(arr1);
    return *this;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator+=(const T& value) {
    for (size_t i = 0; i < size; ++i) {
        setter(i, getter(i) + value);
    }
    return *this;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator-=(const T& value) {
    if constexpr (!std::is_arithmetic_v<T>) {
        throw std::bad_typeid();
    } else {
        for (size_t i = 0; i < size; ++i) {
            setter(i, getter(i) - value);
        }
    }
    return *this;
}

template <typename T>
T* DynamicArray<T>::begin() {
    return arr;
}

template <typename T>
T* DynamicArray<T>::end() {
    return arr + size;
}

template <typename T>
const T* DynamicArray<T>::begin() const {
    return arr;
}

template <typename T>
const T* DynamicArray<T>::end() const {
    return arr + size;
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
            T valueToSub = T();
            if (i < arr1.size) { //проверка индекса
                valueToSub = arr1.arr[i];
            }
            arr[i] -= valueToSub;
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
