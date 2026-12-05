//
// Created by tereh on 13.10.2026.
//

#ifndef LABA1_TESTSTERNARYTREE_H
#define LABA1_TESTSTERNARYTREE_H

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <sstream>
#include "AVLTreeObjects/AVLTree.h"
#include "TestRunner.h"

struct TrackedValue {
    static int alive;
    int value;

    TrackedValue() : value(0) { ++alive; }
    TrackedValue(int v) : value(v) { ++alive; }
    TrackedValue(const TrackedValue& o) : value(o.value) { ++alive; }
    TrackedValue& operator=(const TrackedValue& o) { value = o.value; return *this; }
    ~TrackedValue() { --alive; }
};
int TrackedValue::alive = 0;

inline int trackedComparator(const TrackedValue& a, const TrackedValue& b) {
    if (a.value < b.value) return -1;
    if (a.value > b.value) return 1;
    return 0;
}

// Вспомогательная функция для создания путей
inline ArraySequence<int> makeKeyPath(std::initializer_list<int> list) {
    ArraySequence<int> p;
    for (int v : list) p.Append(v);
    return p;
}


inline void testDefaultEmpty() {
    beginTest();
    try {
        AVLTree<int, int> t;
        check(t.isEmpty(), "isEmpty() == true у пустого дерева");
        check(t.size() == 0, "size() == 0 у пустого дерева");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("Создаём AVLTree по умолчанию. Проверяем, что он пуст.");
}

inline void testInsertOne() {
    beginTest();
    try {
        AVLTree<int, int> t;
        t.insert(5, 5);
        check(t.size() == 1, "size() == 1 после одной вставки");
        check(!t.isEmpty(), "!isEmpty() после вставки");
        check(t.contains(5), "contains(5) == true");
        check(t.find(5).value_or(-1) == 5, "find(5) возвращает 5");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("Вставляем один элемент. Проверяем size, isEmpty, contains.");
}

inline void testInsertMany() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8, 1, 4, 9, 7}) t.insert(v, v);
        check(t.size() == 7, "size() == 7 после 7 вставок");
        for (int v : {5, 3, 8, 1, 4, 9, 7}) {
            check(t.contains(v), "contains(" + std::to_string(v) + ") == true");
        }
        check(!t.contains(100), "!contains(100)");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("Вставляем 7 элементов, проверяем все на contains + несуществующий.");
}

inline void testInsertDuplicates() {
    beginTest();
    try {
        AVLTree<int, int> t;
        t.insert(5, 5);
        t.insert(5, 10); // Должно перезаписать значение
        t.insert(5, 15);
        check(t.size() == 1, "size() == 1 после 3 вставок одного ключа");
        check(t.contains(5), "contains(5) == true");
        check(t.find(5).value_or(-1) == 15, "значение перезаписалось на 15");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("Вставляем дубликаты ключа. Размер не растет, значение перезаписывается.");
}

inline void testRemoveLeaf() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8}) t.insert(v, v);
        t.remove(3);
        check(t.size() == 2, "size() == 2 после удаления листа");
        check(!t.contains(3), "!contains(3)");
        check(t.contains(5), "contains(5) остался");
        check(t.contains(8), "contains(8) остался");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("Удаление листа. Проверяем, что остальные узлы целы.");
}

inline void testRemoveNodeWithChildren() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8, 1, 4, 9, 7}) t.insert(v, v);
        t.remove(3);
        check(t.size() == 6, "size() == 6 после удаления узла с двумя детьми");
        check(!t.contains(3), "!contains(3)");
        check(t.contains(1), "contains(1)");
        check(t.contains(4), "contains(4)");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("Удаление узла с двумя детьми (поиск преемника).");
}

inline void testRemoveRoot() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8}) t.insert(v, v);
        t.remove(5);
        check(t.size() == 2, "size() == 2 после удаления корня");
        check(!t.contains(5), "!contains(5)");
        check(t.contains(3), "contains(3)");
        check(t.contains(8), "contains(8)");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("Удаление корня. Проверяем, что дерево осталось корректным.");
}

inline void testRemoveMissing() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8}) t.insert(v, v);
        t.remove(100);
        check(t.size() == 3, "size() не изменился после удаления несуществующего");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("Удаление несуществующего элемента — no-op, size не меняется.");
}

inline void testClear() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8, 1}) t.insert(v, v);
        t.clear();
        check(t.isEmpty(), "isEmpty() после clear");
        check(t.size() == 0, "size() == 0 после clear");
        check(!t.contains(5), "!contains(5) после clear");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("clear() полностью очищает дерево.");
}

inline void testCloneIndependent() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8, 1, 4}) t.insert(v, v);
        AVLTree<int, int> c = t.clone();
        check(c.size() == t.size(), "размер клона совпадает");
        check(c.contains(5) && c.contains(3) && c.contains(8), "клоны содержат те же значения");

        c.insert(100, 100);
        check(c.size() == 6, "size клона == 6 после вставки");
        check(t.size() == 5, "size оригинала не изменился");
        check(!t.contains(100), "оригинал не содержит 100");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("clone() создаёт независимую копию: изменения клона не влияют на оригинал.");
}

inline void testMoveConstructor() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8}) t.insert(v, v);
        AVLTree<int, int> m = std::move(t);
        check(m.size() == 3, "size перемещённого == 3");
        check(m.contains(5), "перемещённое содержит 5");
        check(t.isEmpty(), "оригинал пуст после move");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("Перемещающий конструктор. Владелец переезжает, оригинал пуст.");
}



inline void testTraverseLKR() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8}) t.insert(v, v);
        std::string result;
        t.traverse(TraversalOrder::LKR, [&result](const int& k, const int& v) {
            if (!result.empty()) result += " ";
            result += std::to_string(k);
        });
        check(result == "3 5 8", "traverse(LKR) даёт \"3 5 8\", получено: " + result);
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("traverse(TraversalOrder::LKR) — симметричный обход (Left-Key-Right).");
}

inline void testToStringByFixedTraversal() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8, 1, 4, 9, 7}) t.insert(v, v);
        std::string s = t.toStringByFixedTraversal();
        check(!s.empty(), "строка не пуста");
        check(s.find("5") != std::string::npos, "строка содержит 5");
        check(s.find("3") != std::string::npos, "строка содержит 3");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("toStringByFixedTraversal — непустая строка с ожидаемыми токенами.");
}

inline void testToStringByFormat() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8}) t.insert(v, v);

        std::string sLKR = t.toStringByFormat(TraversalOrder::LKR);
        std::string sRKL = t.toStringByFormat(TraversalOrder::RKL);
        check(!sLKR.empty(), "формат LKR непустой");
        check(!sRKL.empty(), "формат RKL непустой");
        check(sLKR != sRKL, "разные форматы дают разный порядок");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("toStringByFormat: LKR и RKL дают разные строки для одного дерева.");
}

inline void testToStringByFormatInvalid() {
    beginTest();
    try {
        bool caught = false;
        try {
            parseTraversalOrder("XYZ");
        } catch (const InvalidFormatException&) {
            caught = true;
        }
        check(caught, "InvalidFormatException на неверный формат");
    } catch (...) {
        check(false, "тест упал с исключением вне try");
    }
    reportResult("parseTraversalOrder с некорректным форматом бросает InvalidFormatException.");
}



inline void testFromStringFixedRoundTrip() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8, 1, 4}) t.insert(v, v);
        std::string s = t.toStringByFixedTraversal();
        AVLTree<int, int> t2 = t.fromStringByFixedTraversal(s);
        check(t2.size() == t.size(), "размер восстановленного == исходному");
        check(t2.contains(5) && t2.contains(1) && t2.contains(4), "восстановленное содержит все значения");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("Round-trip: toStringByFixedTraversal → fromStringByFixedTraversal.");
}

inline void testFromStringFormat() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8}) t.insert(v, v);
        std::string s = t.toStringByFormat(TraversalOrder::RLK);
        AVLTree<int, int> t2 = t.fromStringByFormat(s, TraversalOrder::RLK);
        check(t2.size() == 3, "размер == 3");
        check(t2.contains(5) && t2.contains(3) && t2.contains(8), "восстановленное содержит все значения");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("Round-trip через TraversalOrder::RLK.");
}

inline void testFromStringPairs() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8, 1}) t.insert(v, v);
        std::string s = t.toStringAsPairs();
        AVLTree<int, int> t2 = t.fromStringAsPairs(s);
        check(t2.size() == 4, "размер восстановленного == 4");
        check(t2.contains(5) && t2.contains(1), "все значения на месте");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("Round-trip через toStringAsPairs / fromStringAsPairs.");
}



inline void testMapValues() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {1, 2, 3}) t.insert(v, v);
        AVLTree<int, int> doubled = t.mapValues<int>([](const int& v) { return v * 2; });
        check(doubled.size() == 3, "размер == 3");
        check(doubled.contains(1) && doubled.find(1).value_or(-1) == 2, "ключ 1, значение 2");
        check(doubled.contains(2) && doubled.find(2).value_or(-1) == 4, "ключ 2, значение 4");
        check(doubled.contains(3) && doubled.find(3).value_or(-1) == 6, "ключ 3, значение 6");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("mapValues<int→int>: умножаем значения на 2, ключи не меняются.");
}

inline void testReduceSum() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {1, 2, 3, 4, 5}) t.insert(v, v);
        auto opt = t.reduce([](int acc, int v) { return acc + v; }, 0);
        int sum = opt.value_or(-1);
        check(sum == 15, "reduce(sum) == 15, получено: " + std::to_string(sum));
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("reduce: сумма значений элементов.");
}

inline void testReduceProduct() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {1, 2, 3, 4}) t.insert(v, v);
        auto opt = t.reduce([](int acc, int v) { return acc * v; }, 1);
        int prod = opt.value_or(-1);
        check(prod == 24, "reduce(product) == 24, получено: " + std::to_string(prod));
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("reduce: произведение значений элементов.");
}



inline void testExtractSubtree() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8, 1, 4, 9, 7}) t.insert(v, v);
        AVLTree<int, int> sub = t.extractSubtree(3);
        check(sub.size() == 3, "поддерево содержит 3 узла (3,1,4)");
        check(sub.contains(3) && sub.contains(1) && sub.contains(4), "поддерево содержит 3, 1, 4");
        check(t.size() == 7, "исходное дерево не изменилось");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("extractSubtree: находим поддерево с корнем 3.");
}

inline void testExtractSubtreeNotFound() {
    beginTest();
    try {
        AVLTree<int, int> t;
        t.insert(5, 5);
        bool caught = false;
        try {
            t.extractSubtree(100);
        } catch (const NodeNotFoundException&) {
            caught = true;
        }
        check(caught, "NodeNotFoundException на отсутствующий узел");
    } catch (...) {
        check(false, "тест упал с исключением вне try");
    }
    reportResult("extractSubtree несуществующего узла бросает NodeNotFoundException.");
}

inline void testContainsSubtree() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8, 1, 4}) t.insert(v, v);

        AVLTree<int, int> sub;
        sub.insert(3, 3);
        sub.insert(1, 1);
        sub.insert(4, 4);
        check(t.containsSubtree(sub), "t содержит поддерево 3(1,4)");

        AVLTree<int, int> noSub;
        noSub.insert(100, 100);
        check(!t.containsSubtree(noSub), "t не содержит поддерево 100");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("containsSubtree: структурное вхождение поддерева.");
}



inline void testFindByAbsolutePath() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {10, 5, 15, 3, 7}) t.insert(v, v);
        check(t.findByAbsolutePath(makeKeyPath({10})) == 10, "путь {10} → 10 (корень)");
        check(t.findByAbsolutePath(makeKeyPath({10, 5})) == 5, "путь {10, 5} → 5");
        check(t.findByAbsolutePath(makeKeyPath({10, 15})) == 15, "путь {10, 15} → 15");
        check(t.findByAbsolutePath(makeKeyPath({10, 5, 3})) == 3, "путь {10, 5, 3} → 3");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("findByAbsolutePath: путь по ключам от корня.");
}

inline void testFindByAbsolutePathInvalid() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {10, 5, 15}) t.insert(v, v);
        bool caught = false;
        try {
            t.findByAbsolutePath(makeKeyPath({10, 5, 15})); // 15 не ребенок 5
        } catch (const InvalidPathException&) {
            caught = true;
        }
        check(caught, "InvalidPathException на неверный путь");
    } catch (...) {
        check(false, "тест упал с исключением вне try");
    }
    reportResult("findByAbsolutePath по неверному пути бросает исключение.");
}

inline void testFindByRelativePath() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {10, 5, 15, 3, 7}) t.insert(v, v);
        check(t.findByRelativePath(10, makeKeyPath({5})) == 5, "от 10 {5} → 5");
        check(t.findByRelativePath(10, makeKeyPath({15})) == 15, "от 10 {15} → 15");
        check(t.findByRelativePath(5, makeKeyPath({3})) == 3, "от 5 {3} → 3");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("findByRelativePath: путь по ключам от указанного узла.");
}


inline void testOperatorEquality() {
    beginTest();
    try {
        AVLTree<int, int> a, b;
        for (int v : {5, 3, 8}) { a.insert(v, v); b.insert(v, v); }
        check(a == b, "a == b для одинаковых деревьев");
        b.insert(100, 100);
        check(a != b, "a != b после вставки в b");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("operator== и operator!= структурно сравнивают деревья.");
}

inline void testOperatorOutput() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8}) t.insert(v, v);
        std::ostringstream oss;
        oss << t;
        check(!oss.str().empty(), "operator<< вывел непустую строку");
        check(oss.str().find("5") != std::string::npos, "строка содержит 5");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("operator<< выводит дерево в поток.");
}



inline void testEnumerator() {
    beginTest();
    try {
        AVLTree<int, int> t;
        for (int v : {5, 3, 8}) t.insert(v, v);
        IEnumerator<std::pair<int, int>>* it = t.getEnumerator();
        int count = 0;
        std::string order;
        while (it->hasNext()) {
            auto p = it->next();
            order += std::to_string(p.first) + " ";
            ++count;
        }
        check(count == 3, "итератор прошёл 3 элемента");
        check(order == "3 5 8 ", "LKR итератор выдал отсортированный порядок: " + order);
        it->reset();
        check(it->hasNext(), "после reset hasNext() == true");
        delete it;
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("TreeIterator (LKR): hasNext, next, reset, ленивый обход.");
}



inline void testNoLeakOnDestructor() {
    beginTest();
    try {
        TrackedValue::alive = 0;
        {
            AVLTree<TrackedValue, TrackedValue> t(trackedComparator);
            for (int v : {5, 3, 8, 1, 4}) t.insert(TrackedValue(v), TrackedValue(v));
            check(TrackedValue::alive == 10, "alive == 10 после 5 вставок (ключ + значение)");
        }
        check(TrackedValue::alive == 0, "alive == 0 после разрушения дерева");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("Нет утечек: все узлы удалены деструктором (через ShrdPtr).");
}


inline void runAllAVLTreeTests() {
    std::cout << "\n===== Функциональные тесты AVLTree =====\n\n";

    testDefaultEmpty();
    testInsertOne();
    testInsertMany();
    testInsertDuplicates();
    testRemoveLeaf();
    testRemoveNodeWithChildren();
    testRemoveRoot();
    testRemoveMissing();
    testClear();
    testCloneIndependent();
    testMoveConstructor();

    testTraverseLKR();
    testToStringByFixedTraversal();
    testToStringByFormat();
    testToStringByFormatInvalid();

    testFromStringFixedRoundTrip();
    testFromStringFormat();
    testFromStringPairs();

    testMapValues();
    testReduceSum();
    testReduceProduct();

    testExtractSubtree();
    testExtractSubtreeNotFound();
    testContainsSubtree();

    testFindByAbsolutePath();
    testFindByAbsolutePathInvalid();
    testFindByRelativePath();

    testOperatorEquality();
    testOperatorOutput();
    testEnumerator();
    testNoLeakOnDestructor();
}

#endif // LABA1_TESTSTERNARYTREE_H
