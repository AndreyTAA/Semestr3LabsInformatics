//
// Created by tereh on 15.10.2026.
//

#ifndef LABA1_DYNAMICARRAY_H
#define LABA1_DYNAMICARRAY_H
#include <algorithm>
#include <iostream>
#include <string>
#include "ExceptionsDA.h"

template<class T>
class DynamicArray {
public:
    DynamicArray();
    DynamicArray(T *items, int count);
    explicit DynamicArray(int size);
    DynamicArray(int size, T defaultValue);
    DynamicArray(const DynamicArray<T> &other);
    DynamicArray(DynamicArray<T> &&other) noexcept;
    ~DynamicArray();

    DynamicArray<T> &operator=(const DynamicArray<T> &other);
    DynamicArray &operator=(DynamicArray<T> &&other) noexcept;

    T Get(int index) const;
    T Get(int index);
    void Set(int idx, const T& value);
    T &At(int pos);
    T &At(int pos) const;
    T &operator[](int index);
    T &operator[](int index) const;

    int GetSize() const;
    bool is_empty() const;
    T &Back() const;


    void Resize(int new_size);
    void push_back(T value);
    T pop_back();
    void erase(int idx);
    bool insert(int idx, T value);
    void clear();


    void printDynamicArray() const;

private:
    T *data_;
    int size_;
};



template <typename T>
DynamicArray<T>::DynamicArray() : data_(nullptr), size_(0) {}

template <typename T>
DynamicArray<T>::DynamicArray(T *items, int count) : data_(nullptr), size_(0) {
    if (count < 0) throw IndexOutOFBoundsException("Count cannot be negative");
    if (count == 0) {
        data_ = nullptr;
        size_ = 0;
        return;
    }
    data_ = new T[count];
    size_ = count;
    for (int i = 0; i < count; ++i) data_[i] = items[i];
}

template <typename T>
DynamicArray<T>::DynamicArray(int size) : data_(nullptr), size_(0) {
    if (size < 0) throw SizeException("Cannot create DynamicArray with size < 0");
    if (size == 0) {
        data_ = nullptr;
        size_ = 0;
        return;
    }
    data_ = new T[size]();
    size_ = size;
}

template <typename T>
DynamicArray<T>::DynamicArray(int size, T defaultValue) : data_(nullptr), size_(0) {
    if (size < 0) throw SizeException("Cannot create DynamicArray with size < 0");
    if (size == 0) {
        data_ = nullptr;
        size_ = 0;
        return;
    }
    data_ = new T[size];
    size_ = size;
    for (int i = 0; i < size_; ++i) data_[i] = defaultValue;
}

template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray<T> &other) : data_(nullptr), size_(other.size_) {
    if (size_ > 0) {
        data_ = new T[size_];
        std::copy_n(other.data_, size_, data_);
    }
}

template <typename T>
DynamicArray<T>::DynamicArray(DynamicArray<T> &&other) noexcept : data_(other.data_), size_(other.size_) {
    other.data_ = nullptr;
    other.size_ = 0;
}

template <typename T>
DynamicArray<T>::~DynamicArray() {
    delete[] data_;
}

template <typename T>
DynamicArray<T> &DynamicArray<T>::operator=(const DynamicArray<T> &other) {
    if (this != &other) {
        delete[] data_;
        size_ = other.size_;
        if (size_ > 0) {
            data_ = new T[size_];
            std::copy_n(other.data_, size_, data_);
        } else {
            data_ = nullptr;
        }
    }
    return *this;
}

template <typename T>
DynamicArray<T> &DynamicArray<T>::operator=(DynamicArray<T> &&other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        other.data_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}

template <typename T>
T DynamicArray<T>::Get(int index) const {
    return const_cast<DynamicArray*>(this)->At(index);
}

template <typename T>
T DynamicArray<T>::Get(int index) {
    return At(index);
}

template <typename T>
void DynamicArray<T>::Set(int idx, const T& value) {
    if (idx < 0 || idx >= size_) throw IndexOutOFBoundsException("Index out of bounds");
    data_[idx] = value;
}

template <typename T>
T &DynamicArray<T>::At(int pos) {
    if (pos < 0 || pos >= size_) throw IndexOutOFBoundsException("Index out of bounds");
    return data_[pos];
}

template <typename T>
T &DynamicArray<T>::At(int pos) const {
    return const_cast<DynamicArray*>(this)->At(pos);
}

template <typename T>
T &DynamicArray<T>::operator[](int index) {
    if (size_ == 0) throw IndexOutOFBoundsException("Array is empty");
    return data_[index];
}

template <typename T>
T &DynamicArray<T>::operator[](int index) const {
    return const_cast<DynamicArray*>(this)->operator[](index);
}

template <typename T>
int DynamicArray<T>::GetSize() const {
    return size_;
}

template <typename T>
bool DynamicArray<T>::is_empty() const {
    return size_ == 0;
}

template <typename T>
T &DynamicArray<T>::Back() const {
    if (size_ == 0) throw IndexOutOFBoundsException("Array is empty");
    return data_[size_ - 1];
}

template <typename T>
void DynamicArray<T>::Resize(int new_size) {
    if (new_size < 0) throw SizeException("New size cannot be negative");
    if (new_size == size_) return;

    T *new_data = (new_size > 0) ? new T[new_size]() : nullptr;
    int copy_count = (new_size < size_) ? new_size : size_;
    for (int i = 0; i < copy_count; ++i) new_data[i] = data_[i];

    delete[] data_;
    data_ = new_data;
    size_ = new_size;
}

template <typename T>
void DynamicArray<T>::push_back(T value) {
    insert(size_, value);
}

template <typename T>
T DynamicArray<T>::pop_back() {
    if (size_ == 0) throw IndexOutOFBoundsException("Cannot pop from empty array");
    T result = Back();
    erase(size_ - 1);
    return result;
}

template <typename T>
void DynamicArray<T>::erase(int idx) {
    if (idx < 0 || idx >= size_) return;
    if (size_ == 1) {
        clear();
        return;
    }
    T *new_data = new T[size_ - 1];
    for (int i = 0; i < idx; ++i) new_data[i] = data_[i];
    for (int i = idx + 1; i < size_; ++i) new_data[i - 1] = data_[i];
    delete[] data_;
    data_ = new_data;
    --size_;
}

template <typename T>
bool DynamicArray<T>::insert(int idx, T value) {
    if (idx < 0 || idx > size_) return false;

    T *new_data = new T[size_ + 1];
    for (int i = 0; i < idx; ++i) new_data[i] = data_[i];
    new_data[idx] = value;
    for (int i = idx; i < size_; ++i) new_data[i + 1] = data_[i];

    delete[] data_;
    data_ = new_data;
    ++size_;
    return true;
}

template <typename T>
void DynamicArray<T>::clear() {
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
}

template <typename T>
void DynamicArray<T>::printDynamicArray() const {
    for (int i = 0; i < size_; ++i) std::cout << data_[i] << " ";
}
#endif //LABA1_DYNAMICARRAY_H