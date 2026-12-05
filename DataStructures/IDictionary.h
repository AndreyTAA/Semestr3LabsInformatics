
#ifndef IDICTIONARY_H
#define IDICTIONARY_H

#include <functional>
#include <stdexcept>

template<typename K, typename V>
class IDictionary {
public:
    virtual ~IDictionary() = default;

    virtual void add(const K& key, const V& value) = 0;
    virtual void remove(const K& key) = 0;
    virtual V get(const K& key) const = 0;
    virtual bool containsKey(const K& key) const = 0;
    virtual unsigned int getCount() const = 0;
    virtual unsigned int getCapacity() const = 0;
    virtual void forEach(std::function<void(const K&, const V&)>) const = 0;
};

#endif
