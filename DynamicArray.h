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
    class Reference {
    private:
        DynamicArray& array;
        size_t index;
    public:
        Reference(DynamicArray& array, size_t index);
        operator T() const;
        Reference& operator=(const T& value);
    };

    DynamicArray(size_t n);
    ~DynamicArray();

    DynamicArray(const DynamicArray& arr);
    DynamicArray(DynamicArray&& arr);

    DynamicArray& operator=(const DynamicArray& arr);
    DynamicArray& operator=(DynamicArray&& arr);

    void print() const;
    size_t getSize() const;
    void setter(size_t index, T value);
    T getter(size_t index) const;

    Reference operator[](size_t index);
    T operator[](size_t index) const;

    bool operator==(const DynamicArray& arr) const;
    bool operator!=(const DynamicArray& arr) const;

    DynamicArray& operator+=(const DynamicArray& arr);
    DynamicArray& operator-=(const DynamicArray& arr);
    DynamicArray& operator+=(const T& value);
    DynamicArray& operator-=(const T& value);

    T* begin();
    T* end();
    const T* begin() const;
    const T* end() const;

    void append(T value);
    void summ(const DynamicArray& arr);
    void subtract(const DynamicArray& arr);

    double dist(const DynamicArray& arr) const;
};

template <typename T>
std::ostream& operator<<(std::ostream& stream, const DynamicArray<T>& arr);
