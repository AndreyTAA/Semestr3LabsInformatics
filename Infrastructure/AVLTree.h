//
// Created by tereh on 13.10.2026.
//
#ifndef LABA1_TERNARYTREE_H
#define LABA1_TERNARYTREE_H

#include "ShrdPtr.h"
#include <functional>
#include <optional>
#include <cctype>
#include <string>
#include <sstream>
#include <ostream>
#include <algorithm>
#include "TreeExceptions.h"
#include "TreeIterators.h"
#include "ArraySequence.h"
#include "IDictionary.h"



enum class TraversalOrder {
    LKR, LRK, KLR, KRL, RLK, RKL
};

inline std::string traversalOrderToString(TraversalOrder o) {
    switch (o) {
        case TraversalOrder::LKR: return "LKR";
        case TraversalOrder::LRK: return "LRK";
        case TraversalOrder::KLR: return "KLR";
        case TraversalOrder::KRL: return "KRL";
        case TraversalOrder::RLK: return "RLK";
        case TraversalOrder::RKL: return "RKL";
    }
    return "LKR";
}

inline std::ostream& operator<<(std::ostream& os, TraversalOrder o) {
    return os << traversalOrderToString(o);
}

inline TraversalOrder parseTraversalOrder(const std::string& s) {
    std::string u;
    for (char c : s) {
        if (std::isspace(static_cast<unsigned char>(c))) continue;
        u.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(c))));
    }
    if (u == "LKR") return TraversalOrder::LKR;
    if (u == "LRK") return TraversalOrder::LRK;
    if (u == "KLR") return TraversalOrder::KLR;
    if (u == "KRL") return TraversalOrder::KRL;
    if (u == "RLK") return TraversalOrder::RLK;
    if (u == "RKL") return TraversalOrder::RKL;
    throw InvalidFormatException(
        "Неверный порядок обхода: \"" + s +
        "\". Допустимо: LKR, LRK, KLR, KRL, RLK, RKL."
    );
}

template<typename U>
std::string toStr(const U& v) {
    std::ostringstream oss;
    oss << v;
    return oss.str();
}



template<typename TKey, typename TValue>
class AVLTree : public IEnumerable<std::pair<TKey, TValue>>, public IDictionary<TKey, TValue> {
private:
    struct Node {
        TKey key_;
        TValue value_;
        int height_;
        ShrdPtr<Node> left_;
        ShrdPtr<Node> right_;

        Node(const TKey& k, const TValue& v)
            : key_(k), value_(v), height_(1), left_(nullptr), right_(nullptr) {}
    };

    ShrdPtr<Node> root_;
    unsigned int size_;
    int (*comparator_)(const TKey& a, const TKey& b) = nullptr;

    int height(ShrdPtr<Node> node) const { return node ? node->height_ : 0; }
    int balanceFactor(ShrdPtr<Node> node) const { return node ? height(node->left_) - height(node->right_) : 0; }
    void updateHeight(ShrdPtr<Node> node) { if (node) node->height_ = 1 + std::max(height(node->left_), height(node->right_)); }

    ShrdPtr<Node> rotateRight(ShrdPtr<Node> y) {
        ShrdPtr<Node> x = y->left_;
        ShrdPtr<Node> T2 = x->right_;
        x->right_ = y;
        y->left_ = T2;
        updateHeight(y); updateHeight(x);
        return x;
    }

    ShrdPtr<Node> rotateLeft(ShrdPtr<Node> x) {
        ShrdPtr<Node> y = x->right_;
        ShrdPtr<Node> T2 = y->left_;
        y->left_ = x;
        x->right_ = T2;
        updateHeight(x); updateHeight(y);
        return y;
    }

    ShrdPtr<Node> balance(ShrdPtr<Node> node) {
        updateHeight(node);
        int bf = balanceFactor(node);
        if (bf > 1) {
            if (balanceFactor(node->left_) < 0) node->left_ = rotateLeft(node->left_);
            return rotateRight(node);
        }
        if (bf < -1) {
            if (balanceFactor(node->right_) > 0) node->right_ = rotateRight(node->right_);
            return rotateLeft(node);
        }
        return node;
    }

    ShrdPtr<Node> insertRec(ShrdPtr<Node> node, const TKey& key, const TValue& value, bool& added) {
        if (!node) { added = true; return makeShrd<Node>(key, value); }
        int cmp = comparator_(key, node->key_);
        if (cmp < 0) node->left_ = insertRec(node->left_, key, value, added);
        else if (cmp > 0) node->right_ = insertRec(node->right_, key, value, added);
        else { node->value_ = value; added = false; return node; }
        return balance(node);
    }

    ShrdPtr<Node> removeRec(ShrdPtr<Node> node, const TKey& key, bool& removed) {
        if (!node) return nullptr;
        int cmp = comparator_(key, node->key_);
        if (cmp < 0) node->left_ = removeRec(node->left_, key, removed);
        else if (cmp > 0) node->right_ = removeRec(node->right_, key, removed);
        else {
            removed = true;
            if (!node->left_ || !node->right_) return node->left_ ? node->left_ : node->right_;
            ShrdPtr<Node> succ = node->right_;
            while (succ->left_) succ = succ->left_;
            node->key_ = succ->key_;
            node->value_ = succ->value_;
            bool dummy = false;
            node->right_ = removeRec(node->right_, succ->key_, dummy);
        }
        return balance(node);
    }

    ShrdPtr<Node> findNode(const TKey& key) const {
        ShrdPtr<Node> cur = root_;
        while (cur) {
            int cmp = comparator_(key, cur->key_);
            if (cmp == 0) return cur;
            else if (cmp < 0) cur = cur->left_;
            else cur = cur->right_;
        }
        return nullptr;
    }

    ShrdPtr<Node> cloneRec(const ShrdPtr<Node>& src) const {
        if (!src) return nullptr;
        ShrdPtr<Node> copy = makeShrd<Node>(src->key_, src->value_);
        copy->height_ = src->height_;
        copy->left_ = cloneRec(src->left_);
        copy->right_ = cloneRec(src->right_);
        return copy;
    }

    bool isSameSubtree(const ShrdPtr<Node>& a, const ShrdPtr<Node>& b) const {
        if (!a && !b) return true;
        if (!a || !b) return false;
        if (comparator_(a->key_, b->key_) != 0) return false;
        return isSameSubtree(a->left_, b->left_) && isSameSubtree(a->right_, b->right_);
    }

    bool containsSubtreeRec(const ShrdPtr<Node>& node, const AVLTree<TKey, TValue>& other) const {
        if (!node) return false;
        if (isSameSubtree(node, other.root_)) return true;
        return containsSubtreeRec(node->left_, other) || containsSubtreeRec(node->right_, other);
    }

    void traverseRec(const ShrdPtr<Node>& node, TraversalOrder order,
                     const std::function<void(const TKey&, const TValue&)>& visit) const {
        if (!node) return;
        switch (order) {
            case TraversalOrder::LKR: traverseRec(node->left_, order, visit); visit(node->key_, node->value_); traverseRec(node->right_, order, visit); break;
            case TraversalOrder::LRK: traverseRec(node->left_, order, visit); traverseRec(node->right_, order, visit); visit(node->key_, node->value_); break;
            case TraversalOrder::KLR: visit(node->key_, node->value_); traverseRec(node->left_, order, visit); traverseRec(node->right_, order, visit); break;
            case TraversalOrder::KRL: visit(node->key_, node->value_); traverseRec(node->right_, order, visit); traverseRec(node->left_, order, visit); break;
            case TraversalOrder::RLK: traverseRec(node->right_, order, visit); traverseRec(node->left_, order, visit); visit(node->key_, node->value_); break;
            case TraversalOrder::RKL: traverseRec(node->right_, order, visit); visit(node->key_, node->value_); traverseRec(node->left_, order, visit); break;
        }
    }

    std::string nodeToString(const TKey& k, const TValue& v) const {
        if constexpr (std::is_same_v<TKey, TValue>) return toStr(k);
        else return toStr(k) + ":" + toStr(v);
    }


    void toStringAsTreeRec(const ShrdPtr<Node>& node, const std::string& prefix, bool isLeft, std::string& out) const {
        std::string branch = isLeft ? "├── L: " : "└── R: ";
        if (!node) {
            out += prefix + branch + "null\n";
            return;
        }
        out += prefix + branch + nodeToString(node->key_, node->value_) + "\n";
        std::string nextPrefix = prefix + (isLeft ? "│   " : "    ");
        toStringAsTreeRec(node->left_, nextPrefix, true, out);
        toStringAsTreeRec(node->right_, nextPrefix, false, out);
    }

public:
    AVLTree();
    AVLTree(int (*comparator)(const TKey& a, const TKey& b));
    AVLTree(const ArraySequence<TKey>& values, int (*comparator)(const TKey& a, const TKey& b));

    AVLTree(const AVLTree& rhs) = delete;
    AVLTree& operator=(const AVLTree& rhs) = delete;
    AVLTree(AVLTree&& rhs) noexcept;
    AVLTree& operator=(AVLTree&& rhs) noexcept;
    ~AVLTree();

    void insert(const TKey& key, const TValue& value = TValue());
    void Remove(const TKey& key);
    void clear();

    bool contains(const TKey& key) const;
    std::optional<TValue> find(const TKey& key) const;
    unsigned int size() const;
    bool isEmpty() const;

    AVLTree<TKey, TValue> clone() const;
    void forEach(std::function<void(const TKey&, const TValue&)> f) const override {
        traverse(TraversalOrder::LKR, f);
    }

    void traverse(TraversalOrder order,
                  const std::function<void(const TKey&, const TValue&)>& visit) const;

    std::string toStringByFixedTraversal() const; // LKR
    std::string toStringByFormat(TraversalOrder order) const;
    std::string toStringAsPairs() const;
    std::string toStringAsTree() const;

    AVLTree<TKey, TValue> fromStringByFixedTraversal(const std::string& s);
    AVLTree<TKey, TValue> fromStringByFormat(const std::string& s, TraversalOrder format);
    AVLTree<TKey, TValue> fromStringAsPairs(const std::string& s);

    AVLTree<TKey, TValue> extractSubtree(const TKey& key) const;
    bool containsSubtree(const AVLTree<TKey, TValue>& other) const;

    TKey findByAbsolutePath(const ArraySequence<TKey>& path) const;
    TKey findByRelativePath(const TKey& fromKey, const ArraySequence<TKey>& path) const;

    template<typename R>
    AVLTree<TKey, R> mapValues(const std::function<R(const TValue&)>& f) const;

    std::optional<TValue> reduce(const std::function<TValue(const TValue&, const TValue&)>& f, TValue init) const;

    bool operator==(const AVLTree<TKey, TValue>& other) const;
    bool operator!=(const AVLTree<TKey, TValue>& other) const;


    class TreeIterator : public IEnumerator<std::pair<TKey, TValue>> {
    private:
        ArraySequence<ShrdPtr<Node>> stack_;
        ArraySequence<int> state_;
        int stackTop_;
        TraversalOrder order_;
        ShrdPtr<Node> root_;

        void pushNode(ShrdPtr<Node> node, int state) {
            if (stackTop_ < stack_.GetLength()) {
                stack_[stackTop_] = node;
                state_[stackTop_] = state;
            } else {
                stack_.Append(node);
                state_.Append(state);
            }
            stackTop_++;
        }

    public:
        TreeIterator(ShrdPtr<Node> root, TraversalOrder order)
            : stackTop_(0), order_(order), root_(root) {
            if (!root_) return;
            pushNode(root_, 0);
        }

        bool hasNext() const override { return stackTop_ > 0; }

        void reset() override {
            stackTop_ = 0;
            if (!root_) return;
            pushNode(root_, 0);
        }

        std::pair<TKey, TValue> next() override {
            // Меняем while(true) на while(stackTop_ > 0). Если стек пуст — бросаем исключение
            while (stackTop_ > 0) {
                ShrdPtr<Node> top = stack_[stackTop_ - 1];
                int state = state_[stackTop_ - 1];

                if (order_ == TraversalOrder::LKR) {
                    if (state == 0) {
                        state_[stackTop_ - 1] = 1;
                        if (top->left_) pushNode(top->left_, 0);
                    } else if (state == 1) {
                        state_[stackTop_ - 1] = 2;
                        return {top->key_, top->value_};
                    } else {
                        stackTop_--;
                        if (top->right_) pushNode(top->right_, 0);
                    }
                }
                else if (order_ == TraversalOrder::RKL) {
                    if (state == 0) {
                        state_[stackTop_ - 1] = 1;
                        if (top->right_) pushNode(top->right_, 0);
                    } else if (state == 1) {
                        state_[stackTop_ - 1] = 2;
                        return {top->key_, top->value_};
                    } else {
                        stackTop_--;
                        if (top->left_) pushNode(top->left_, 0);
                    }
                }
                else if (order_ == TraversalOrder::KLR) {
                    if (state == 0) {
                        state_[stackTop_ - 1] = 1;
                        return {top->key_, top->value_};
                    } else if (state == 1) {
                        state_[stackTop_ - 1] = 2;
                        if (top->left_) pushNode(top->left_, 0);
                    } else {
                        stackTop_--;
                        if (top->right_) pushNode(top->right_, 0);
                    }
                }
                else if (order_ == TraversalOrder::KRL) {
                    if (state == 0) {
                        state_[stackTop_ - 1] = 1;
                        return {top->key_, top->value_};
                    } else if (state == 1) {
                        state_[stackTop_ - 1] = 2;
                        if (top->right_) pushNode(top->right_, 0);
                    } else {
                        stackTop_--;
                        if (top->left_) pushNode(top->left_, 0);
                    }
                }
                else if (order_ == TraversalOrder::LRK) {
                    if (state == 0) {
                        state_[stackTop_ - 1] = 1;
                        if (top->left_) pushNode(top->left_, 0);
                    } else if (state == 1) {
                        state_[stackTop_ - 1] = 2;
                        if (top->right_) pushNode(top->right_, 0);
                    } else {
                        stackTop_--;
                        return {top->key_, top->value_};
                    }
                }
                else if (order_ == TraversalOrder::RLK) {
                    if (state == 0) {
                        state_[stackTop_ - 1] = 1;
                        if (top->right_) pushNode(top->right_, 0);
                    } else if (state == 1) {
                        state_[stackTop_ - 1] = 2;
                        if (top->left_) pushNode(top->left_, 0);
                    } else {
                        stackTop_--;
                        return {top->key_, top->value_};
                    }
                }
            }
            // Если вышли из цикла, значит элементов больше нет
            throw NodeNotFoundException("TreeIterator::next: элементы закончились");
        }
    };

    IEnumerator<std::pair<TKey, TValue>>* getEnumerator(TraversalOrder order) const {
        return new TreeIterator(root_, order);
    }

    IEnumerator<std::pair<TKey, TValue>>* getEnumerator() const override {
        return new TreeIterator(root_, TraversalOrder::LKR);
    }

    void add(const TKey& key, const TValue& value) override{insert(key,value);}
    void remove(const TKey& key) override{Remove(key);}
    TValue get(const TKey& key) const override {
        auto opt = find(key);
        if (opt.has_value()) return opt.value();
        throw std::runtime_error("AVLTree::get: ключ не найден");
    }

    bool containsKey(const TKey& key) const override {return contains(key);}

    unsigned int getCount() const override {return size();}

    unsigned int getCapacity() const override {return size();}
};



template<typename TKey, typename TValue>
bool AVLTree<TKey, TValue>::isEmpty() const { return size_ == 0; }

template<typename TKey, typename TValue>
unsigned int AVLTree<TKey, TValue>::size() const { return size_; }

template<typename TKey, typename TValue>
bool AVLTree<TKey, TValue>::contains(const TKey& key) const { return findNode(key); }

template<typename TKey, typename TValue>
std::optional<TValue> AVLTree<TKey, TValue>::find(const TKey& key) const {
    auto node = findNode(key);
    if (node) return node->value_;
    return std::nullopt;
}

template<typename TKey, typename TValue>
void AVLTree<TKey, TValue>::clear() { root_.reset(); size_ = 0; }

template<typename TKey, typename TValue>
AVLTree<TKey, TValue>::AVLTree()
    : root_(nullptr), size_(0),
      comparator_([](const TKey& a, const TKey& b) -> int {
          if (a < b) return -1;
          else if (a > b) return 1;
          else return 0;
      }) {}

template<typename TKey, typename TValue>
AVLTree<TKey, TValue>::AVLTree(AVLTree&& rhs) noexcept : root_(nullptr), size_(0), comparator_(nullptr) {
    std::swap(root_, rhs.root_); std::swap(size_, rhs.size_); std::swap(comparator_, rhs.comparator_);
}

template<typename TKey, typename TValue>
AVLTree<TKey, TValue>& AVLTree<TKey, TValue>::operator=(AVLTree&& rhs) noexcept {
    if (this != &rhs) { std::swap(root_, rhs.root_); std::swap(size_, rhs.size_); std::swap(comparator_, rhs.comparator_); }
    return *this;
}

template<typename TKey, typename TValue>
AVLTree<TKey, TValue>::AVLTree(int (*comparator)(const TKey& a, const TKey& b))
    : root_(nullptr), size_(0), comparator_(comparator) {}

template<typename TKey, typename TValue>
AVLTree<TKey, TValue>::AVLTree(const ArraySequence<TKey>& values, int (*comparator)(const TKey& a, const TKey& b))
    : root_(nullptr), size_(0), comparator_(comparator) {
    for (int i = 0; i < values.GetLength(); ++i) insert(values[i], values[i]);
}

template<typename TKey, typename TValue>
void AVLTree<TKey, TValue>::insert(const TKey& key, const TValue& value) {
    bool added = false;
    root_ = insertRec(root_, key, value, added);
    if (added) ++size_;
}

template<typename TKey, typename TValue>
void AVLTree<TKey, TValue>::Remove(const TKey& key) {
    bool removed = false;
    root_ = removeRec(root_, key, removed);
    if (removed) --size_;
}

template<typename TKey, typename TValue>
AVLTree<TKey, TValue> AVLTree<TKey, TValue>::clone() const {
    AVLTree<TKey, TValue> result;
    result.comparator_ = comparator_;
    result.root_ = cloneRec(root_);
    result.size_ = size_;
    return result;
}

template<typename TKey, typename TValue>
AVLTree<TKey, TValue>::~AVLTree() = default;

template<typename TKey, typename TValue>
void AVLTree<TKey, TValue>::traverse(TraversalOrder order, const std::function<void(const TKey&, const TValue&)>& visit) const {
    traverseRec(root_, order, visit);
}

template<typename TKey, typename TValue>
std::string AVLTree<TKey, TValue>::toStringByFixedTraversal() const { return toStringByFormat(TraversalOrder::LKR); }

template<typename TKey, typename TValue>
std::string AVLTree<TKey, TValue>::toStringByFormat(TraversalOrder order) const {
    std::string result;
    traverse(order, [&](const TKey& k, const TValue& v) {
        if (!result.empty()) result += " ";
        result += nodeToString(k, v);
    });
    return result;
}

template<typename TKey, typename TValue>
std::string AVLTree<TKey, TValue>::toStringAsPairs() const {
    std::string result;
    std::function<void(const ShrdPtr<Node>&)> rec = [&](const ShrdPtr<Node>& node) {
        if (!node) return;
        rec(node->left_);
        std::string father = toStr(node->key_);
        std::string leftChild = node->left_ ? toStr(node->left_->key_) : "null";
        std::string rightChild = node->right_ ? toStr(node->right_->key_) : "null";
        if (!result.empty()) result += " ";
        result += "[" + father + "," + leftChild + "],";
        result += "[" + father + "," + rightChild + "],";
        rec(node->right_);
    };
    rec(root_);
    if (result.empty()) return "null";
    result.pop_back();
    return result;
}

template<typename TKey, typename TValue>
std::string AVLTree<TKey, TValue>::toStringAsTree() const {
    if (!root_) return "null\n";
    std::string out = nodeToString(root_->key_, root_->value_) + "\n";
    toStringAsTreeRec(root_->left_, "", true, out);
    toStringAsTreeRec(root_->right_, "", false, out);
    return out;
}

template<typename TKey, typename TValue>
AVLTree<TKey, TValue> AVLTree<TKey, TValue>::fromStringByFixedTraversal(const std::string& s) {
    AVLTree<TKey, TValue> result;
    result.comparator_ = comparator_;
    std::istringstream iss(s);
    std::string token;
    while (iss >> token) {
        if (token == "_" || token == "null") continue;
        std::istringstream ts(token);
        TKey k;
        TValue v{};
        if (ts >> k) result.insert(k, v);
    }
    return result;
}

template<typename TKey, typename TValue>
AVLTree<TKey, TValue> AVLTree<TKey, TValue>::fromStringByFormat(const std::string& s, TraversalOrder) {
    return fromStringByFixedTraversal(s);
}

template<typename TKey, typename TValue>
AVLTree<TKey, TValue> AVLTree<TKey, TValue>::fromStringAsPairs(const std::string& s) {
    AVLTree<TKey, TValue> result;
    result.comparator_ = comparator_;
    size_t pos = 0;
    while (pos < s.size()) {
        size_t open = s.find('[', pos);
        if (open == std::string::npos) break;
        size_t comma = s.find(',', open);
        if (comma == std::string::npos) break;
        std::string valStr = s.substr(open + 1, comma - open - 1);
        while (!valStr.empty() && std::isspace(static_cast<unsigned char>(valStr.front()))) valStr.erase(valStr.begin());
        while (!valStr.empty() && std::isspace(static_cast<unsigned char>(valStr.back()))) valStr.pop_back();
        if (!valStr.empty() && valStr != "null") {
            std::istringstream ts(valStr);
            TKey k;
            if (ts >> k) if (!result.contains(k)) result.insert(k, TValue{});
        }
        pos = comma + 1;
    }
    return result;
}

template<typename TKey, typename TValue>
AVLTree<TKey, TValue> AVLTree<TKey, TValue>::extractSubtree(const TKey& key) const {
    ShrdPtr<Node> found = findNode(key);
    if (!found) throw NodeNotFoundException("extractSubtree: узел со значением не найден");
    AVLTree<TKey, TValue> result;
    result.comparator_ = comparator_;
    result.root_ = cloneRec(found);
    std::function<unsigned int(const ShrdPtr<Node>&)> countNodes = [&](const ShrdPtr<Node>& n) -> unsigned int {
        if (!n) return 0;
        return 1 + countNodes(n->left_) + countNodes(n->right_);
    };
    result.size_ = countNodes(found);
    return result;
}

template<typename TKey, typename TValue>
bool AVLTree<TKey, TValue>::containsSubtree(const AVLTree<TKey, TValue>& other) const {
    if (!other.root_) return true;
    return containsSubtreeRec(root_, other);
}

template<typename TKey, typename TValue>
TKey AVLTree<TKey, TValue>::findByAbsolutePath(const ArraySequence<TKey>& path) const {
    if (!root_) throw TreeEmptyException("findByAbsolutePath: дерево пусто");
    if (path.GetLength() == 0) return root_->key_;
    if (comparator_(root_->key_, path[0]) != 0) throw InvalidPathException("findByAbsolutePath: первый элемент пути не совпадает с корнем");
    ShrdPtr<Node> cur = root_;
    for (int i = 1; i < path.GetLength(); ++i) {
        bool matched = false;
        if (cur->left_ && comparator_(cur->left_->key_, path[i]) == 0) { cur = cur->left_; matched = true; }
        else if (cur->right_ && comparator_(cur->right_->key_, path[i]) == 0) { cur = cur->right_; matched = true; }
        if (!matched) throw InvalidPathException("findByAbsolutePath: на шаге " + std::to_string(i) + " ключ не является потомком");
    }
    return cur->key_;
}

template<typename TKey, typename TValue>
TKey AVLTree<TKey, TValue>::findByRelativePath(const TKey& fromKey, const ArraySequence<TKey>& path) const {
    ShrdPtr<Node> cur = findNode(fromKey);
    if (!cur) throw NodeNotFoundException("findByRelativePath: стартовый узел не найден");
    if (path.GetLength() == 0) return cur->key_;
    for (int i = 0; i < path.GetLength(); ++i) {
        bool matched = false;
        if (cur->left_ && comparator_(cur->left_->key_, path[i]) == 0) { cur = cur->left_; matched = true; }
        else if (cur->right_ && comparator_(cur->right_->key_, path[i]) == 0) { cur = cur->right_; matched = true; }
        if (!matched) throw InvalidPathException("findByRelativePath: на шаге " + std::to_string(i) + " ключ не является потомком");
    }
    return cur->key_;
}

template<typename TKey, typename TValue>
template<typename R>
AVLTree<TKey, R> AVLTree<TKey, TValue>::mapValues(const std::function<R(const TValue&)>& f) const {
    AVLTree<TKey, R> result;
    result.comparator_ = comparator_;
    traverse(TraversalOrder::LKR, [&](const TKey& k, const TValue& v) { result.insert(k, f(v)); });
    return result;
}

template<typename TKey, typename TValue>
std::optional<TValue> AVLTree<TKey, TValue>::reduce(const std::function<TValue(const TValue&, const TValue&)>& f, TValue init) const {
    if (isEmpty()) return init;
    try {
        TValue acc = init;
        traverse(TraversalOrder::LKR, [&](const TKey&, const TValue& v) { acc = f(acc, v); });
        return acc;
    } catch (...) { return std::nullopt; }
}

template<typename TKey, typename TValue>
bool AVLTree<TKey, TValue>::operator==(const AVLTree<TKey, TValue>& other) const {
    return isSameSubtree(root_, other.root_);
}

template<typename TKey, typename TValue>
bool AVLTree<TKey, TValue>::operator!=(const AVLTree<TKey, TValue>& other) const {
    return !(*this == other);
}

template<typename TKey, typename TValue>
std::ostream& operator<<(std::ostream& os, const AVLTree<TKey, TValue>& tree) {
    os << tree.toStringByFixedTraversal();
    return os;
}

#endif // LABA1_TERNARYTREE_H
