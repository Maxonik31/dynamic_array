#pragma once
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>

template <typename T>
class DynamicArray {
private:
    T* arr;
    size_t size;
public:
    DynamicArray(size_t n);
    ~DynamicArray();

    DynamicArray(const DynamicArray& arr);

    void print() const;
    size_t getSize() const;
    void setter(size_t index, T value);
    T getter(size_t index) const;

    void append(T value);
    void summ(const DynamicArray& arr);
    void subtract(const DynamicArray& arr);

    double dist(const DynamicArray& arr) const;
};

template <typename T>
std::ostream& operator<<(std::ostream& stream, const DynamicArray<T>& arr);
