#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H
#include "AVLTree.h"
template<typename T, typename K>
class PriorityQueue{
private:
    AVLTree<std::pair<K, size_t>,T>tree;
    size_t insertCount=0;
public:
    PriorityQueue();

    void enqueue(const T& item, const K& priority);
    std::optional<T> dequeue();
    std::optional<T> peek() const;
    bool isEmpty() const;
    size_t size() const;
    void clear();

};

template<typename T, typename K>
PriorityQueue<T,K>::PriorityQueue(): insertCount(0){}

template<typename T,typename K>
void PriorityQueue<T,K>::enqueue(const T& item, const K& priority){
    std::pair<K,std::size_t> key = {priority, insertCount++};
    tree.insert(key,item);
}
template<typename T,typename K>
std::optional<T> PriorityQueue<T,K>::dequeue(){
    if (tree.isEmpty()){
        return std::nullopt;
    }
    IEnumerator<std::pair<std::pair<K,size_t>,T>>* it = tree.getEnumerator(TraversalOrder::LKR);

    auto minPair = it->next();
    delete it;

    tree.remove(minPair.first);
    return minPair.second;
}

template<typename T,typename K>
std::optional<T> PriorityQueue<T,K>::peek() const{
    if (tree.isEmpty()) {
        return std::nullopt;
    }

    IEnumerator<std::pair<std::pair<K, size_t>, T>>* it = tree.getEnumerator(TraversalOrder::LKR);
    auto minPair = it->next();
    delete it;

    return minPair.second;
}

template<typename T, typename K>
bool PriorityQueue<T,K>::isEmpty() const{
    return insertCount==0;
}

template<typename T, typename K>
size_t PriorityQueue<T,K>::size() const {
    return insertCount;
}

template<typename T, typename K>
void PriorityQueue<T,K>::clear() {
    tree.clear();
    insertCount=0;
}


#endif // PRIORITYQUEUE_H
