//
// Created by tereh on 15.10.2026.
//

#ifndef LABA1_ARRAYSEQUENCE_H
#define LABA1_ARRAYSEQUENCE_H
#include "Sequence.h"
#include "DynamicArray.h"
#include <algorithm>
#include <functional>

template<typename T>
class ArraySequence : public Sequence<T> {
private:
    DynamicArray<T> data_;

public:
    ArraySequence();
    ArraySequence(int size, T defaultValue);
    ArraySequence(T *items, int count);
    ArraySequence(const ArraySequence<T> &other);
    ArraySequence(const DynamicArray<T> &arr);
    ~ArraySequence() = default;

    ArraySequence<T> &operator=(const ArraySequence<T> &other);

    int GetLength() const override;
    T Get(int index) const override;
    void Set(int index, const T &item) override;
    void Append(const T &item) override;
    void Prepend(const T &item) override;
    void InsertAt(const T &item, int index) override;
    void RemoveAt(int index) override;
    T GetFirst() const override;
    T GetLast() const override;
    Sequence<T> *GetSubsequence(int startIndex, int endIndex) const override;

    T &operator[](int index) override;
    const T &operator[](int index) const override;

    Sequence<T> *Map(std::function<T(const T &)> function) const override;
    T Reduce(std::function<T(const T &, const T &)> function, const T &initial) const override;
    Sequence<T> *Where(std::function<bool(const T &)> predicate) const override;
    Sequence<T> *Concat(Sequence<T> *other) const override;
    void Slice(int start, int count, Sequence<T> *insertSequence = nullptr) override;

    void printSeq() const;

    class ArraySequenceIterator;
    class ConstArraySequenceIterator;

    using iterator = ArraySequenceIterator;
    using const_iterator = ConstArraySequenceIterator;

    iterator begin();
    const_iterator begin() const;

    iterator end();
    const_iterator end() const;
};


template<typename T>
ArraySequence<T>::ArraySequence() : data_(DynamicArray<T>()) {}

template<typename T>
ArraySequence<T>::ArraySequence(int size, T defaultValue) : data_(size, defaultValue) {}

template<typename T>
ArraySequence<T>::ArraySequence(T *items, int count) : data_(DynamicArray<T>(items, count)) {}

template<typename T>
ArraySequence<T>::ArraySequence(const ArraySequence<T> &other) : data_(DynamicArray<T>(other.data_)) {}

template<typename T>
ArraySequence<T>::ArraySequence(const DynamicArray<T> &arr) : data_(DynamicArray<T>(arr)) {}

template<typename T>
ArraySequence<T> &ArraySequence<T>::operator=(const ArraySequence<T> &other) {
    if (this != &other) {
        data_ = other.data_;
    }
    return *this;
}

template<typename T>
int ArraySequence<T>::GetLength() const {
    return data_.GetSize();
}

template<typename T>
T ArraySequence<T>::Get(int index) const {
    return data_.Get(index);
}

template<typename T>
void ArraySequence<T>::Set(int index, const T &item) {
    data_.Set(index, item);
}

template<typename T>
void ArraySequence<T>::Append(const T &item) {
    data_.push_back(item);
}

template<typename T>
void ArraySequence<T>::Prepend(const T &item) {
    data_.insert(0, item);
}

template<typename T>
void ArraySequence<T>::InsertAt(const T &item, int index) {
    if (index < 0 || index > data_.GetSize()) {
        throw IndexOutOFBoundsException("Index out of range");
    }
    data_.insert(index, item);
}

template<typename T>
void ArraySequence<T>::RemoveAt(int index) {
    if (index < 0 || index >= data_.GetSize()) {
        throw IndexOutOFBoundsException("Index out of range");
    }
    data_.erase(index);
}

template<typename T>
T ArraySequence<T>::GetFirst() const {
    if (GetLength() == 0) {
        throw SizeException("Empty array");
    }
    return data_.Get(0);
}

template<typename T>
T ArraySequence<T>::GetLast() const {
    if (data_.GetSize() == 0) {
        throw SizeException("Empty array");
    }
    return data_.Get(data_.GetSize() - 1);
}

template<typename T>
Sequence<T> *ArraySequence<T>::GetSubsequence(int startIndex, int endIndex) const {
    if (startIndex < 0 || endIndex >= GetLength() || startIndex > endIndex) {
        throw IndexOutOFBoundsException("Indexes out of range");
    }
    auto *result = new ArraySequence<T>();
    for (int i = startIndex; i <= endIndex; i++) {
        result->Append(data_[i]);
    }
    return result;
}

template<typename T>
T &ArraySequence<T>::operator[](int index) {
    return data_[index];
}

template<typename T>
const T &ArraySequence<T>::operator[](int index) const {
    return const_cast<ArraySequence<T> *>(this)->operator[](index);
}

template<typename T>
Sequence<T> *ArraySequence<T>::Map(std::function<T(const T &)> function) const {
    auto *result = new ArraySequence<T>();
    std::cout << GetLength() << std::endl;
    for (int i = 0; i < GetLength(); i++) {
        result->Append(function(data_.Get(i)));
    }
    return result;
}

template<typename T>
T ArraySequence<T>::Reduce(std::function<T(const T &, const T &)> function, const T &initial) const {
    T result = initial;
    for (int i = 0; i < GetLength(); i++) {
        result = function(result, data_.Get(i));
    }
    return result;
}

template<typename T>
Sequence<T> *ArraySequence<T>::Where(std::function<bool(const T &)> predicate) const {
    auto *result = new ArraySequence<T>();
    for (int i = 0; i < GetLength(); i++) {
        if (predicate(data_.Get(i))) {
            result->Append(data_.Get(i));
        }
    }
    return result;
}

template<typename T>
Sequence<T> *ArraySequence<T>::Concat(Sequence<T> *other) const {
    auto *result = new ArraySequence<T>();
    for (int i = 0; i < GetLength(); i++) {
        result->Append(data_.Get(i));
    }
    for (int i = 0; i < other->GetLength(); i++) {
        result->Append(other->Get(i));
    }
    return result;
}

template<typename T>
void ArraySequence<T>::Slice(int start, int count, Sequence<T> *insertSequence) {
    int length = GetLength();
    if (start < 0) {
        start = length + start;
    }
    if (start < 0 || start >= length) {
        throw IndexOutOFBoundsException("Start index out of range");
    }
    if (count < 0 || start + count > length) {
        throw IndexOutOFBoundsException("Invalid count");
    }

    DynamicArray<T> newData;
    for (int i = 0; i < start; i++) {
        newData.push_back(data_.Get(i));
    }
    if (insertSequence != nullptr) {
        for (int i = 0; i < insertSequence->GetLength(); i++) {
            newData.push_back(insertSequence->Get(i));
        }
    }
    for (int i = start + count; i < length; i++) {
        newData.push_back(data_.Get(i));
    }
    data_ = std::move(newData);
}

template<typename T>
void ArraySequence<T>::printSeq() const {
    std::cout << "[";
    for (int i = 0; i < GetLength(); i++) {
        std::cout << data_.Get(i);
        if (i < GetLength() - 1) std::cout << ", ";
    }
    std::cout << "]";
}


template<typename T>
class ArraySequence<T>::ArraySequenceIterator {
private:
    ArraySequence<T>* seq_;
    int index_;

public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;

    ArraySequenceIterator(ArraySequence<T>* seq = nullptr, int index = 0)
        : seq_(seq), index_(index) {}

    reference operator*() const {
        return (*seq_)[index_];
    }

    pointer operator->() const {
        return &(*seq_)[index_];
    }

    reference operator[](difference_type n) const {
        return (*seq_)[index_ + static_cast<int>(n)];
    }

    ArraySequenceIterator& operator++() {
        ++index_;
        return *this;
    }

    ArraySequenceIterator operator++(int) {
        ArraySequenceIterator tmp = *this;
        ++(*this);
        return tmp;
    }

    ArraySequenceIterator& operator--() {
        --index_;
        return *this;
    }

    ArraySequenceIterator operator--(int) {
        ArraySequenceIterator tmp = *this;
        --(*this);
        return tmp;
    }

    ArraySequenceIterator& operator+=(difference_type n) {
        index_ += static_cast<int>(n);
        return *this;
    }

    ArraySequenceIterator& operator-=(difference_type n) {
        index_ -= static_cast<int>(n);
        return *this;
    }

    ArraySequenceIterator operator+(difference_type n) const {
        return ArraySequenceIterator(seq_, index_ + static_cast<int>(n));
    }

    ArraySequenceIterator operator-(difference_type n) const {
        return ArraySequenceIterator(seq_, index_ - static_cast<int>(n));
    }

    difference_type operator-(const ArraySequenceIterator& other) const {
        return static_cast<difference_type>(index_) -
               static_cast<difference_type>(other.index_);
    }

    bool operator==(const ArraySequenceIterator& other) const {
        return seq_ == other.seq_ && index_ == other.index_;
    }

    bool operator!=(const ArraySequenceIterator& other) const {
        return !(*this == other);
    }

    bool operator<(const ArraySequenceIterator& other) const {
        return index_ < other.index_;
    }

    bool operator>(const ArraySequenceIterator& other) const {
        return index_ > other.index_;
    }

    bool operator<=(const ArraySequenceIterator& other) const {
        return index_ <= other.index_;
    }

    bool operator>=(const ArraySequenceIterator& other) const {
        return index_ >= other.index_;
    }
};

template<typename T>
class ArraySequence<T>::ConstArraySequenceIterator {
private:
    const ArraySequence<T>* seq_;
    int index_;

public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;

    ConstArraySequenceIterator(const ArraySequence<T>* seq = nullptr, int index = 0)
        : seq_(seq), index_(index) {}

    reference operator*() const {
        return (*seq_)[index_];
    }

    pointer operator->() const {
        return &(*seq_)[index_];
    }

    reference operator[](difference_type n) const {
        return (*seq_)[index_ + static_cast<int>(n)];
    }

    ConstArraySequenceIterator& operator++() {
        ++index_;
        return *this;
    }

    ConstArraySequenceIterator operator++(int) {
        ConstArraySequenceIterator tmp = *this;
        ++(*this);
        return tmp;
    }

    ConstArraySequenceIterator& operator--() {
        --index_;
        return *this;
    }

    ConstArraySequenceIterator operator--(int) {
        ConstArraySequenceIterator tmp = *this;
        --(*this);
        return tmp;
    }

    ConstArraySequenceIterator& operator+=(difference_type n) {
        index_ += static_cast<int>(n);
        return *this;
    }

    ConstArraySequenceIterator& operator-=(difference_type n) {
        index_ -= static_cast<int>(n);
        return *this;
    }

    ConstArraySequenceIterator operator+(difference_type n) const {
        return ConstArraySequenceIterator(seq_, index_ + static_cast<int>(n));
    }

    ConstArraySequenceIterator operator-(difference_type n) const {
        return ConstArraySequenceIterator(seq_, index_ - static_cast<int>(n));
    }

    difference_type operator-(const ConstArraySequenceIterator& other) const {
        return static_cast<difference_type>(index_) -
               static_cast<difference_type>(other.index_);
    }

    bool operator==(const ConstArraySequenceIterator& other) const {
        return seq_ == other.seq_ && index_ == other.index_;
    }

    bool operator!=(const ConstArraySequenceIterator& other) const {
        return !(*this == other);
    }

    bool operator<(const ConstArraySequenceIterator& other) const {
        return index_ < other.index_;
    }

    bool operator>(const ConstArraySequenceIterator& other) const {
        return index_ > other.index_;
    }

    bool operator<=(const ConstArraySequenceIterator& other) const {
        return index_ <= other.index_;
    }

    bool operator>=(const ConstArraySequenceIterator& other) const {
        return index_ >= other.index_;
    }
};


template<typename T>
typename ArraySequence<T>::iterator ArraySequence<T>::begin() {
    return iterator(this, 0);
}

template<typename T>
typename ArraySequence<T>::const_iterator ArraySequence<T>::begin() const {
    return const_iterator(this, 0);
}

template<typename T>
typename ArraySequence<T>::iterator ArraySequence<T>::end() {
    return iterator(this, GetLength());
}

template<typename T>
typename ArraySequence<T>::const_iterator ArraySequence<T>::end() const {
    return const_iterator(this, GetLength());
}
#endif //LABA1_ARRAYSEQUENCE_H
