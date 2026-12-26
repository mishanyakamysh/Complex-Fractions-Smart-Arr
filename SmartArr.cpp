#include "martArr.h"

template <typename T>
SmartArr<T>::SmartArr(int New_capacity) {
    if (New_capacity <= 0) {
        throw "попрощайся с жызнью";
    }
    this->capacity = New_capacity;
    arr = new T[capacity]{ 0 };
    ++counter;
}

template <typename T>
SmartArr<T>::SmartArr(const SmartArr& new_arr) :
    size(new_arr.size), capacity(new_arr.capacity), arr(nullptr) {
    arr = new T[capacity];
    for (int i = 0; i < size; ++i) {
        arr[i] = new_arr.arr[i];
    }
    ++counter;
}

template <typename T>
SmartArr<T>::SmartArr(SmartArr&& other) noexcept : size(other.size), capacity(other.capacity), arr(other.arr) {
    other.size = 0;
    other.capacity = 0;
    other.arr = nullptr;
    ++counter;
}

template <typename T>
SmartArr<T>::~SmartArr() {
    if (arr != nullptr) {
        delete[] arr;
        arr = nullptr;
    }
    --counter;
}
template <typename T>
SmartArr<T>& SmartArr<T>::operator=(const SmartArr& rhs) {
    if (this != &rhs) {
        T* temp = new T[rhs.capacity];

        for (int i = 0; i < rhs.size; ++i) {
            temp[i] = rhs.arr[i];
        }

        delete[] arr;

        arr = temp;
        size = rhs.size;
        capacity = rhs.capacity;
    }
    return *this;
}

template <typename T>
T SmartArr<T>::operator[](int pos) {
    if (pos < 0 || pos >= capacity) {
        throw "попрощайся с жызнью";
    }
    return this->arr[pos];
}

template <typename T>
void SmartArr<T>::resize() {
    capacity *= pow(2, (int)std::log2(size));
    T* new_arr = new T[capacity]{ 0 };
    for (int i = 0; i < size; ++i) new_arr[i] = arr[i];
    delete[] arr;
    arr = new_arr;
}

template <typename T>
void SmartArr<T>::resize(int n) {
    capacity = n;
    T* new_arr = new T[capacity]{ 0 };
    for (int i = 0; i < size; ++i) new_arr[i] = arr[i];
    delete[] arr;
    arr = new_arr;
}

template <typename T>
void SmartArr<T>::push_back(T n) {
    if (size >= capacity) resize();
    arr[size] = n;
    ++size;
}

template <typename T>
void SmartArr<T>::insert(T n, int pos) {
    if (pos >= capacity) resize(pos);
    arr[pos] = n;
}

template <typename T>
T* SmartArr<T>::begin() {
    return &arr[0];
}

template <typename T>
T* SmartArr<T>::end() {
    return &arr[size];
}
template class SmartArr<int>;
template class SmartArr<double>;
template class SmartArr<std::string>;
template class SmartArr<char>;
template<> int SmartArr<int>::counter = 0;
   