#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
#include <functional>
#include <stdexcept>
#include <utility>
#include "IDictionary.h"
#include "ArraySequence.h"
#include "LinkedList.h"
#include "TreeIterators.h"
#include "Core/Person.h"


template<typename K>
struct HashFunc{
    size_t operator()(const K& key) const{
        return std::hash<K>{}(key);
    }
};
template<>
struct HashFunc<std::string>{
    size_t operator()(const std::string& key) const{
        size_t hash=0;
        size_t p=31;
        for (char c: key){
            hash = hash*p+static_cast<unsigned char>(c);
        }
        return hash;
    }
};

template<>
struct HashFunc<Person> {
    size_t operator()(const Person& p) const {
        size_t h1 = std::hash<std::string>{}(p.getLastName());
        size_t h2 = std::hash<std::string>{}(p.getFirstName());
        size_t h3 = std::hash<std::string>{}(p.getMiddleName());
        size_t h4 = std::hash<int>{}(p.getAge());

        return h1 ^ (h2 << 1) ^ (h3 << 2) ^ (h4 << 3);
    }
};

template<typename K, typename V>
class HashTable: public IDictionary<K,V>{
private:
    ArraySequence<LinkedList<std::pair<K,V>>> buckets_;
    unsigned int count_;
    unsigned int capacity_;
    const double LOAD_FACTOR=0.75;

    void resize(){
        unsigned int newCap = capacity_*2;
        ArraySequence<LinkedList<std::pair<K,V>>> newBuckets(newCap, LinkedList<std::pair<K,V>>());

        for (unsigned int i=0; i<capacity_; ++i){
            LinkedList<std::pair<K,V>>& bucket = buckets_[i];
            typename LinkedList<std::pair<K,V>>::Node* cur = bucket.GetHead();
            while (cur != nullptr){
                size_t newIndex = HashFunc<K>{}(cur->data_.first) % newCap;
                newBuckets[newIndex].push_back(cur->data_);
                cur = cur->next_;
            }
        }
        buckets_ = newBuckets;
        capacity_ = newCap;
    }
public:
    HashTable(int capacity=16);
    void add(const K& key, const V& value) override;
    void remove(const K& key) override;
    V get(const K& key) const override;
    bool containsKey(const K& key) const override;
    unsigned int getCount() const override;
    unsigned int getCapacity() const override;
    void forEach(std::function<void(const K&, const V&)> func)const override;

    class HashTableIterator : public IEnumerator<std::pair<K, V>> {
    private:
        const HashTable* table_;
        unsigned int bucketIndex_;
        typename LinkedList<std::pair<K, V>>::Node* currentNode_;

        void findNext() {
            while (bucketIndex_ < table_->capacity_) {
                if (currentNode_ == nullptr) {
                    currentNode_ = table_->buckets_[bucketIndex_].GetHead();
                }
                if (currentNode_ != nullptr) {
                    return;
                }
                bucketIndex_++;
            }
        }

    public:
        HashTableIterator(const HashTable* table)
            : table_(table), bucketIndex_(0), currentNode_(nullptr) {
            findNext();
        }

        bool hasNext() const override {
            return currentNode_ != nullptr;
        }

        std::pair<K, V> next() override {
            if (!hasNext()) {
                throw std::runtime_error("HashTableIterator::next: элементы закончились");
            }
            std::pair<K, V> result = currentNode_->data_;


            currentNode_ = currentNode_->next_;


            if (currentNode_ == nullptr) {
                bucketIndex_++;
                findNext();
            }
            return result;
        }

        void reset() override {
            bucketIndex_ = 0;
            currentNode_ = nullptr;
            findNext();
        }
    };

    IEnumerator<std::pair<K, V>>* getEnumerator() const {
        return new HashTableIterator(this);
    }
};

template<typename K,typename V>
HashTable<K,V>::HashTable(int capacity): capacity_(capacity), count_(0){
    buckets_=ArraySequence<LinkedList<std::pair<K,V>>>(capacity_, LinkedList<std::pair<K,V>>());
}

template<typename K,typename V>
void HashTable<K,V>::add(const K& key, const V& value){
    size_t index = HashFunc<K>{}(key)%capacity_;
    LinkedList<std::pair<K,V>>& bucket = buckets_[index];
    typename LinkedList<std::pair<K,V>>::Node* cur = bucket.GetHead();
    while (cur!=nullptr){
        if (cur->data_.first == key){
            cur->data_.second = value;
            return;
        }
        cur = cur->next_;
    }
    bucket.push_back({key, value});
    count_++;
    if (count_ > capacity_*LOAD_FACTOR){
        resize();
    }
}

template<typename K,typename V>
void HashTable<K,V>::remove(const K& key){
    size_t index = HashFunc<K>{}(key) % capacity_;
    LinkedList<std::pair<K,V>>& bucket = buckets_[index];
    bool found = false;
    LinkedList<std::pair<K,V>> newBucket;
    typename LinkedList<std::pair<K,V>>::Node* cur = bucket.GetHead();
    while (cur!=nullptr){
        if (cur->data_.first != key){
            newBucket.push_back(cur->data_);
        }else{
            found = true;
        }
        cur = cur->next_;
    }
    if (!found) throw std::runtime_error("HashTable::remove: ключ не найден");
    bucket = newBucket;
    count_--;
}

template <typename K,typename V>
V HashTable<K,V>::get(const K& key) const{
    size_t index = HashFunc<K>{}(key) % capacity_;
    const LinkedList<std::pair<K,V>>& bucket = buckets_[index];
    typename LinkedList<std::pair<K,V>>::Node* cur = bucket.GetHead();
    while (cur!= nullptr){
        if (cur->data_.first == key) return cur->data_.second;
        cur = cur->next_;
    }
    throw std::runtime_error("HashTable::get: ключ не найден");
}

template <typename K, typename V>
bool HashTable<K,V>::containsKey(const K& key) const {
    size_t index = HashFunc<K>{}(key) % capacity_;
    const LinkedList<std::pair<K,V>>& bucket = buckets_[index];
    typename LinkedList<std::pair<K,V>>::Node* cur = bucket.GetHead();
    while (cur != nullptr){
        if (cur->data_.first == key) return true;
        cur = cur->next_;
    }
    return false;
}

template<typename K,typename V>
unsigned int HashTable<K,V>::getCount() const {
    return count_;
}

template<typename K,typename V>
unsigned int HashTable<K,V>::getCapacity() const{
    return capacity_;
}

template<typename K,typename V>
void HashTable<K,V>::forEach(std::function<void(const K&, const V&)> func) const{
    for (unsigned int i=0; i<capacity_; ++i){
        const LinkedList<std::pair<K,V>>& bucket = buckets_[i];
        typename LinkedList<std::pair<K,V>>::Node* cur = bucket.GetHead();
        while (cur!= nullptr){
            func(cur->data_.first, cur->data_.second);
            cur = cur->next_;
        }
    }
}

#endif // HASHTABLE_H
