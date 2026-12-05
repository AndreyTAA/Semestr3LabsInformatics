//
// Created by tereh on 15.10.2026.
//

#ifndef LABA1_TREEITERATORS_H
#define LABA1_TREEITERATORS_H

template<typename T>
class IEnumerator
{
public:
    virtual ~IEnumerator()=default;
    virtual bool hasNext() const=0;
    virtual T next()=0;
    virtual void reset()=0;
};

template<typename T>
class IEnumerable
{
public:
    virtual ~IEnumerable()=default;
    virtual IEnumerator<T>* getEnumerator() const =0;
};
#endif //LABA1_TREEITERATORS_H