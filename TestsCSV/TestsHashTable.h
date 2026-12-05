#ifndef TESTS_HASHTABLE_H
#define TESTS_HASHTABLE_H

#include <iostream>
#include <string>
#include "DataStructures/HashTable.h"
#include "TestsCSV/TestRunner.h"

// Вспомогательная структура для проверки утечек (аналогично AVL)
struct TrackedHashValue {
    static inline int alive = 0;
    int value;
    TrackedHashValue(int v = 0) : value(v) { ++alive; }
    TrackedHashValue(const TrackedHashValue& o) : value(o.value) { ++alive; }
    ~TrackedHashValue() { --alive; }
    bool operator==(const TrackedHashValue& o) const { return value == o.value; }
};

inline void testHashInsertAndFind() {
    beginTest();
    try {
        HashTable<int, int> table(10);
        table.add(1, 100);
        table.add(2, 200);
        check(table.getCount() == 2, "Count == 2 после двух вставок");
        check(table.get(1) == 100, "get(1) == 100");
        check(table.get(2) == 200, "get(2) == 200");
        check(table.containsKey(1), "containsKey(1) == true");
        check(!table.containsKey(3), "!containsKey(3)");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("HashTable: базовая вставка и поиск.");
}

inline void testHashUpdateValue() {
    beginTest();
    try {
        HashTable<int, int> table(10);
        table.add(5, 50);
        table.add(5, 500); // Перезапись
        check(table.getCount() == 1, "Count == 1 после перезаписи ключа");
        check(table.get(5) == 500, "Значение перезаписано на 500");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("HashTable: вставка существующего ключа перезаписывает значение.");
}

inline void testHashRemove() {
    beginTest();
    try {
        HashTable<int, int> table(10);
        table.add(1, 10);
        table.add(2, 20);
        table.remove(1);
        check(table.getCount() == 1, "Count == 1 после удаления");
        check(!table.containsKey(1), "!containsKey(1)");
        check(table.get(2) == 20, "get(2) всё ещё работает");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("HashTable: удаление существующего ключа.");
}

inline void testHashRemoveMissing() {
    beginTest();
    try {
        HashTable<int, int> table(10);
        table.add(1, 10);
        bool caught = false;
        try {
            table.remove(99);
        } catch (const std::runtime_error&) {
            caught = true;
        }
        check(caught, "Исключение при удалении несуществующего ключа");
    } catch (...) {
        check(false, "тест упал с исключением вне try");
    }
    reportResult("HashTable: удаление несуществующего ключа бросает исключение.");
}

inline void testHashResize() {
    beginTest();
    try {
        HashTable<int, int> table(5); // Маленькая вместимость
        // Вставляем больше, чем LOAD_FACTOR * capacity
        for (int i = 0; i < 20; ++i) {
            table.add(i, i * 10);
        }
        check(table.getCount() == 20, "Count == 20 после вставки");
        check(table.getCapacity() > 5, "Вместимость увеличилась после ресайза");
        // Проверяем, что все элементы на месте после перестройки
        for (int i = 0; i < 20; ++i) {
            check(table.get(i) == i * 10, "get(" + std::to_string(i) + ") == " + std::to_string(i * 10));
        }
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("HashTable: автоматическая перестройка при превышении LOAD_FACTOR.");
}

inline void testHashCollisions() {
    beginTest();
    try {
        // Хеш-функция для int — это просто значение, но мы можем создать коллизии,
        // используя ключи, которые дают одинаковый остаток от деления.
        // Например, capacity = 10, ключи 1, 11, 21 дадут коллизию.
        HashTable<int, int> table(10);
        table.add(1, 100);
        table.add(11, 200);
        table.add(21, 300);
        check(table.getCount() == 3, "Count == 3");
        check(table.get(1) == 100, "get(1) == 100");
        check(table.get(11) == 200, "get(11) == 200");
        check(table.get(21) == 300, "get(21) == 300");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("HashTable: обработка коллизий (цепочки).");
}

inline void testHashIterator() {
    beginTest();
    try {
        HashTable<int, int> table(10);
        table.add(1, 10);
        table.add(2, 20);
        table.add(3, 30);

        IEnumerator<std::pair<int, int>>* it = table.getEnumerator();
        int count = 0;
        int sumKeys = 0;
        while (it->hasNext()) {
            auto pair = it->next();
            sumKeys += pair.first;
            ++count;
        }
        check(count == 3, "Итератор прошёл 3 элемента");
        check(sumKeys == 6, "Сумма ключей == 6 (1+2+3)");
        it->reset();
        check(it->hasNext(), "После reset hasNext() == true");
        delete it;
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("HashTable: итератор (hasNext, next, reset).");
}

inline void testHashNoLeakOnDestructor() {
    beginTest();
    try {
        TrackedHashValue::alive = 0;
        {
            HashTable<int, TrackedHashValue> table(10);
            for (int i = 0; i < 5; ++i) {
                table.add(i, TrackedHashValue(i));
            }
            check(TrackedHashValue::alive == 5, "alive == 5 после 5 вставок");
        }
        check(TrackedHashValue::alive == 0, "alive == 0 после разрушения таблицы");
    } catch (...) {
        check(false, "тест упал с исключением");
    }
    reportResult("HashTable: отсутствие утечек памяти (деструктор).");
}

inline void runAllHashTableTests() {
    std::cout << "\n===== Функциональные тесты HashTable =====\n\n";
    testHashInsertAndFind();
    testHashUpdateValue();
    testHashRemove();
    testHashRemoveMissing();
    testHashResize();
    testHashCollisions();
    testHashIterator();
    testHashNoLeakOnDestructor();
}

#endif // TESTS_HASHTABLE_H
