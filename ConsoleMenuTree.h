#ifndef LABA1_CONSOLEMENU_H
#define LABA1_CONSOLEMENU_H

#include <iostream>
#include <string>
#include <limits>
#include <sstream>
#include <map>
#include <type_traits>
#include <cctype>
#include <vector>
#include <memory>
#include "AVLTreeObjects/AVLTree.h"
#include "Tests/TestRunner.h"
#include "Tests/TestsAVLTree.h"
#include "Tests/PerformanceTests.h"


enum class DataType { Int, Char, Float, String };

inline const char* typeName(DataType t) {
    switch (t) {
        case DataType::Int:    return "int";
        case DataType::Char:   return "char";
        case DataType::Float:  return "float";
        case DataType::String: return "string";
    }
    return "?";
}


inline std::string readLineTrimmed() {
    std::string s;
    std::getline(std::cin, s);
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.front()))) s.erase(s.begin());
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back()))) s.pop_back();
    return s;
}

inline bool readInt(int& out, std::string& err) {
    std::string s = readLineTrimmed();
    if (s.empty()) { err = "пустой ввод"; return false; }
    try {
        size_t pos = 0;
        int v = std::stoi(s, &pos);
        if (pos != s.size()) { err = "лишние символы после числа"; return false; }
        out = v;
        return true;
    } catch (...) { err = "ожидалось целое число"; return false; }
}

inline bool readChar(char& out, std::string& err) {
    std::string s = readLineTrimmed();
    if (s.empty()) { err = "пустой ввод, нужен один символ"; return false; }
    out = s[0];
    return true;
}

inline bool readFloat(float& out, std::string& err) {
    std::string s = readLineTrimmed();
    if (s.empty()) { err = "пустой ввод"; return false; }
    try {
        size_t pos = 0;
        float v = std::stof(s, &pos);
        if (pos != s.size()) { err = "лишние символы после числа"; return false; }
        out = v;
        return true;
    } catch (...) { err = "ожидалось вещественное число"; return false; }
}

template<typename T>
inline bool readValue(T& out, std::string& err) {
    if constexpr (std::is_same_v<T, int>)         return readInt(out, err);
    else if constexpr (std::is_same_v<T, char>)   return readChar(out, err);
    else if constexpr (std::is_same_v<T, float>)  return readFloat(out, err);
    else if constexpr (std::is_same_v<T, std::string>) { out = readLineTrimmed(); return true; }
    else { err = "неподдерживаемый тип"; return false; }
}

template<typename T> struct TypeName;
template<> struct TypeName<int>         { static std::string get() { return "int"; } };
template<> struct TypeName<char>        { static std::string get() { return "char"; } };
template<> struct TypeName<float>       { static std::string get() { return "float"; } };
template<> struct TypeName<std::string> { static std::string get() { return "string"; } };

// ==================== Интерфейс-обертка ====================
class ITreeWrapper {
public:
    virtual ~ITreeWrapper() = default;
    virtual std::string getTypeName() const = 0;
    virtual std::string getInfo() const = 0;
    virtual ITreeWrapper* clone() const = 0;
    virtual ITreeWrapper* fromStringInteractive() = 0;

    virtual void insert() = 0;
    virtual void find() = 0;
    virtual void remove() = 0;
    virtual void showFixed() = 0;
    virtual void showFormat() = 0;
    virtual void showPairs() = 0;
    virtual void showTreeGraphic() = 0; // Новый метод
    virtual void showSize() = 0;
    virtual void mapValues() = 0;
    virtual void reduce() = 0;
    virtual void extractSubtree(ITreeWrapper*& outSubtree) = 0;
    virtual void containsSubtree(const ITreeWrapper* other) = 0;
    virtual void findAbsPath() = 0;
    virtual void findRelPath() = 0;
    virtual void saveToString() = 0;
    virtual void clear() = 0;
    virtual void testIterators() = 0;
};

// ==================== Шаблонная реализация ====================
template<typename K, typename V>
class TreeWrapper : public ITreeWrapper {
private:
    AVLTree<K, V> tree;

public:
    TreeWrapper() = default;
    explicit TreeWrapper(AVLTree<K, V>&& t) : tree(std::move(t)) {}

    std::string getTypeName() const override {
        return TypeName<K>::get() + " -> " + TypeName<V>::get();
    }

    std::string getInfo() const override {
        return "size=" + std::to_string(tree.size());
    }

    ITreeWrapper* clone() const override {
        return new TreeWrapper<K, V>(tree.clone());
    }

    ITreeWrapper* fromStringInteractive() override {
        std::cout << "Введите строку ключей через пробел:\n> ";
        std::string line = readLineTrimmed();
        AVLTree<K, V> parsed = tree.fromStringByFixedTraversal(line);
        return new TreeWrapper<K, V>(std::move(parsed));
    }

    void insert() override {
        std::cout << "Введите ключ (" << TypeName<K>::get() << "): ";
        K k; std::string err;
        if (!readValue(k, err)) { std::cout << "Ошибка: " << err << "\n"; return; }

        std::cout << "Введите значение (" << TypeName<V>::get() << "): ";
        V v;
        if (!readValue(v, err)) { std::cout << "Ошибка: " << err << "\n"; return; }

        tree.insert(k, v);
        std::cout << "Вставлено. Размер: " << tree.size() << "\n";
    }

    void find() override {
        std::cout << "Введите ключ (" << TypeName<K>::get() << "): ";
        K k; std::string err;
        if (!readValue(k, err)) { std::cout << "Ошибка: " << err << "\n"; return; }
        auto opt = tree.find(k);
        if (opt.has_value()) std::cout << "Найдено. Значение: " << opt.value() << "\n";
        else std::cout << "Не найдено.\n";
    }

    void remove() override {
        std::cout << "Введите ключ (" << TypeName<K>::get() << "): ";
        K k; std::string err;
        if (!readValue(k, err)) { std::cout << "Ошибка: " << err << "\n"; return; }
        tree.remove(k);
        std::cout << "Удалено (если было). Размер: " << tree.size() << "\n";
    }

    void showFixed() override {
        std::cout << "Дерево (LKR): " << tree.toStringByFixedTraversal() << "\n";
    }

    void showFormat() override {
        std::cout << "Введите формат обхода (LKR / LRK / KLR / KRL / RLK / RKL):\n> ";
        std::string fmt = readLineTrimmed();
        try {
            TraversalOrder order = parseTraversalOrder(fmt);
            std::cout << "Дерево (" << order << "): " << tree.toStringByFormat(order) << "\n";
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }

    void showPairs() override {
        std::cout << "Пары: " << tree.toStringAsPairs() << "\n";
    }

    void showTreeGraphic() override {
        std::cout << "Графическое представление дерева:\n";
        std::cout << tree.toStringAsTree();
    }

    void showSize() override {
        std::cout << "Размер: " << tree.size() << ", пусто: " << (tree.isEmpty() ? "да" : "нет") << "\n";
    }

    void mapValues() override {
        std::cout << "Введите имя для результата mapValues: ";
        std::string name = readLineTrimmed();
        if (name.empty()) { std::cout << "Ошибка: имя не может быть пустым.\n"; return; }

        if constexpr (std::is_arithmetic_v<V>) {
            auto result = tree.template mapValues<V>([](const V& v) { return v * 2; });
            std::cout << "mapValues(x*2): " << result.toStringByFixedTraversal() << "\n";
            saveTreeToGlobal(name, new TreeWrapper<K, V>(std::move(result)));
        } else if constexpr (std::is_same_v<V, std::string>) {
            auto result = tree.template mapValues<std::string>([](const std::string& s) { return s + "!"; });
            std::cout << "mapValues(s+\"!\"): " << result.toStringByFixedTraversal() << "\n";
            saveTreeToGlobal(name, new TreeWrapper<K, V>(std::move(result)));
        } else {
            std::cout << "Преобразование для данного типа не поддерживается.\n";
        }
    }

    void reduce() override {
        if constexpr (std::is_arithmetic_v<V>) {
            V s = tree.reduce([](V a, V b) { return a + b; }, V{}).value_or(V{});
            std::cout << "reduce(сумма) = " << s << "\n";
        } else {
            std::cout << "reduce не поддерживается для строк.\n";
        }
    }

    void extractSubtree(ITreeWrapper*& outSubtree) override {
        std::cout << "Введите ключ корня поддерева (" << TypeName<K>::get() << "): ";
        K k; std::string err;
        if (!readValue(k, err)) { std::cout << "Ошибка: " << err << "\n"; return; }
        try {
            AVLTree<K, V> sub = tree.extractSubtree(k);
            std::cout << "Поддерево: " << sub.toStringByFixedTraversal() << "\n";
            outSubtree = new TreeWrapper<K, V>(std::move(sub));
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }

    void containsSubtree(const ITreeWrapper* other) override {
        const TreeWrapper<K, V>* o = dynamic_cast<const TreeWrapper<K, V>*>(other);
        if (!o) {
            std::cout << "Ошибка: типы деревьев не совпадают.\n";
            return;
        }
        std::cout << "Содержится ли поддерево? — " << (tree.containsSubtree(o->tree) ? "ДА" : "НЕТ") << "\n";
    }

    void findAbsPath() override {
        std::cout << "Введите абсолютный путь (ключи через пробел):\n> ";
        std::string line = readLineTrimmed();
        try {
            ArraySequence<K> path;
            std::istringstream iss(line);
            K val;
            while (iss >> val) path.Append(val);
            std::cout << "Найденный ключ: " << tree.findByAbsolutePath(path) << "\n";
        } catch (const std::exception& e) { std::cout << "Ошибка: " << e.what() << "\n"; }
    }

    void findRelPath() override {
        std::cout << "Введите стартовый ключ (" << TypeName<K>::get() << "): ";
        K start; std::string err;
        if (!readValue(start, err)) { std::cout << "Ошибка: " << err << "\n"; return; }

        std::cout << "Введите относительный путь (ключи через пробел):\n> ";
        std::string line = readLineTrimmed();
        try {
            ArraySequence<K> path;
            std::istringstream iss(line);
            K val;
            while (iss >> val) path.Append(val);
            std::cout << "Найденный ключ: " << tree.findByRelativePath(start, path) << "\n";
        } catch (const std::exception& e) { std::cout << "Ошибка: " << e.what() << "\n"; }
    }

    void saveToString() override {
        std::cout << tree.toStringByFixedTraversal() << "\n";
    }

    void clear() override {
        tree.clear();
        std::cout << "Дерево очищено.\n";
    }

    void testIterators() override {
        std::cout << "Демонстрация всех итераторов (первые 10 элементов):\n";
        std::vector<TraversalOrder> orders = {
            TraversalOrder::LKR, TraversalOrder::LRK, TraversalOrder::KLR,
            TraversalOrder::KRL, TraversalOrder::RLK, TraversalOrder::RKL
        };
        for (auto order : orders) {
            std::cout << "  " << order << ": ";
            auto* it = tree.getEnumerator(order);
            int count = 0;
            while (it->hasNext() && count < 10) {
                auto pair = it->next();
                std::cout << pair.first << " ";
                count++;
            }
            std::cout << "\n";
            delete it;
        }
    }
};

// Глобальные переменные
inline std::map<std::string, ITreeWrapper*>& getTrees() { static std::map<std::string, ITreeWrapper*> m; return m; }
inline std::string& currentName() { static std::string s; return s; }
inline int& currentTypeKey() { static int k = 0; return k; }
inline int& currentTypeVal() { static int v = 0; return v; }

inline ITreeWrapper* createTree(DataType kt, DataType vt) {
    if (kt == DataType::Int) {
        if (vt == DataType::Int) return new TreeWrapper<int, int>();
        if (vt == DataType::Char) return new TreeWrapper<int, char>();
        if (vt == DataType::Float) return new TreeWrapper<int, float>();
        if (vt == DataType::String) return new TreeWrapper<int, std::string>();
    } else if (kt == DataType::Char) {
        if (vt == DataType::Int) return new TreeWrapper<char, int>();
        if (vt == DataType::Char) return new TreeWrapper<char, char>();
        if (vt == DataType::Float) return new TreeWrapper<char, float>();
        if (vt == DataType::String) return new TreeWrapper<char, std::string>();
    } else if (kt == DataType::Float) {
        if (vt == DataType::Int) return new TreeWrapper<float, int>();
        if (vt == DataType::Char) return new TreeWrapper<float, char>();
        if (vt == DataType::Float) return new TreeWrapper<float, float>();
        if (vt == DataType::String) return new TreeWrapper<float, std::string>();
    } else if (kt == DataType::String) {
        if (vt == DataType::Int) return new TreeWrapper<std::string, int>();
        if (vt == DataType::Char) return new TreeWrapper<std::string, char>();
        if (vt == DataType::Float) return new TreeWrapper<std::string, float>();
        if (vt == DataType::String) return new TreeWrapper<std::string, std::string>();
    }
    throw std::runtime_error("Неподдерживаемая комбинация типов");
}

inline void saveTreeToGlobal(const std::string& name, ITreeWrapper* tree) {
    if (name.empty()) { std::cout << "Ошибка: имя не может быть пустым.\n"; delete tree; return; }
    if (getTrees().count(name)) { std::cout << "Ошибка: имя уже занято.\n"; delete tree; return; }
    getTrees()[name] = tree;
    std::cout << "Сохранено как " << name << " (" << tree->getTypeName() << ", " << tree->getInfo() << ").\n";
}

inline ITreeWrapper* getCurrentTree() {
    if (currentName().empty() || !getTrees().count(currentName())) return nullptr;
    return getTrees()[currentName()];
}

inline void initTrees() {
    static bool initialized = false;
    if (initialized) return;
    initialized = true;
    currentName() = "default_int_int";
    currentTypeKey() = 0;
    currentTypeVal() = 0;
    getTrees()[currentName()] = new TreeWrapper<int, int>();
}

inline void resetTestCounters() {
    g_passed = 0;
    g_total = 0;
    g_nextNumber = 1;
    g_currentTestPassed = true;
}

// ==================== Обработчики меню ====================
inline void printMainMenu() {
    auto tree = getCurrentTree();
    std::cout << "\n=====================================\n";
    std::cout << "    Лабораторная работа №1 (AVL Tree)\n";
    std::cout << "    Текущее дерево: " << currentName()
              << " (" << (tree ? tree->getTypeName() : "<нет>") << ")\n";
    std::cout << "=====================================\n";
    std::cout << "0.  Переключить тип (ключ -> значение)\n";
    std::cout << "1.  Список всех деревьев\n";
    std::cout << "2.  Создать новое дерево\n";
    std::cout << "3.  Удалить дерево\n";
    std::cout << "4.  Выбрать дерево по имени\n";
    std::cout << "5.  Вставить значение\n";
    std::cout << "6.  Найти значение\n";
    std::cout << "7.  Удалить значение\n";
    std::cout << "8.  Показать дерево (LKR)\n";
    std::cout << "9.  Показать дерево по формату\n";
    std::cout << "10. Показать дерево в виде пар\n";
    std::cout << "11. Размер / пустота\n";
    std::cout << "12. mapValues\n";
    std::cout << "13. reduce\n";
    std::cout << "14. Извлечь поддерево\n";
    std::cout << "15. Проверить вхождение поддерева\n";
    std::cout << "16. Найти по абсолютному пути\n";
    std::cout << "17. Найти по относительному пути\n";
    std::cout << "18. Загрузить из строки (создаёт новое)\n";
    std::cout << "19. Сохранить в строку\n";
    std::cout << "20. Клонировать дерево\n";
    std::cout << "21. Очистить дерево\n";
    std::cout << "22. Запустить функциональные тесты\n";
    std::cout << "23. Запустить тесты производительности\n";
    std::cout << "24. Продемонстрировать итераторы\n";
    std::cout << "25. Показать дерево (графически)\n";
    std::cout << "q.  Выход\nВыбор:";
}

inline void handleSwitchType() {
    std::cout << "Выберите тип ключа:\n 1 — int\n 2 — char\n 3 — float\n 4 — string\n> ";
    int k; std::string err;
    if (!readInt(k, err)) { std::cout << "Ошибка: " << err << "\n"; return; }

    std::cout << "Выберите тип значения:\n 1 — int\n 2 — char\n 3 — float\n 4 — string\n> ";
    int v;
    if (!readInt(v, err)) { std::cout << "Ошибка: " << err << "\n"; return; }

    if (k < 1 || k > 4 || v < 1 || v > 4) { std::cout << "Неверный выбор.\n"; return; }

    currentTypeKey() = k - 1;
    currentTypeVal() = v - 1;
    currentName() = "tree_" + std::to_string(k) + "_" + std::to_string(v);

    if (!getTrees().count(currentName())) {
        getTrees()[currentName()] = createTree(static_cast<DataType>(k-1), static_cast<DataType>(v-1));
    }
    std::cout << "Текущее дерево: " << currentName() << "\n";
}

inline void handleListTrees() {
    std::cout << "\n--- Все деревья ---\n";
    if (getTrees().empty()) std::cout << "  (нет)\n";
    for (auto& p : getTrees()) {
        std::cout << (p.first == currentName() ? " > " : "   ")
                  << p.first << " (" << p.second->getTypeName() << ", " << p.second->getInfo() << ")\n";
    }
}

inline void handleCreateTree() {
    std::cout << "Выберите тип ключа:\n 1 — int\n 2 — char\n 3 — float\n 4 — string\n> ";
    int k; std::string err;
    if (!readInt(k, err)) { std::cout << "Ошибка: " << err << "\n"; return; }

    std::cout << "Выберите тип значения:\n 1 — int\n 2 — char\n 3 — float\n 4 — string\n> ";
    int v;
    if (!readInt(v, err)) { std::cout << "Ошибка: " << err << "\n"; return; }

    std::cout << "Введите имя дерева: ";
    std::string name = readLineTrimmed();
    if (name.empty() || getTrees().count(name)) { std::cout << "Ошибка имени.\n"; return; }

    if (k < 1 || k > 4 || v < 1 || v > 4) { std::cout << "Неверный выбор.\n"; return; }
    getTrees()[name] = createTree(static_cast<DataType>(k-1), static_cast<DataType>(v-1));
    std::cout << "Создано дерево " << name << ".\n";
}

inline void handleDeleteTree() {
    auto tree = getCurrentTree();
    if (!tree) { std::cout << "Нет текущего дерева.\n"; return; }
    std::cout << "Удалить текущее дерево \"" << currentName() << "\"? (y/n): ";
    std::string confirm = readLineTrimmed();
    if (confirm != "y" && confirm != "Y") return;

    delete getTrees()[currentName()];
    getTrees().erase(currentName());
    if (!getTrees().empty()) currentName() = getTrees().begin()->first;
    else currentName() = "";
}

inline void handleSelectTree() {
    handleListTrees();
    if (getTrees().empty()) return;
    std::cout << "Введите имя дерева: ";
    std::string name = readLineTrimmed();
    if (!getTrees().count(name)) { std::cout << "Не найдено.\n"; return; }
    currentName() = name;
    std::cout << "Выбрано дерево " << name << ".\n";
}

// ==================== Маршрутизация ====================
template<typename Func>
void routeToCurrent(Func func) {
    auto tree = getCurrentTree();
    if (tree) func(tree);
    else std::cout << "Нет текущего дерева.\n";
}

inline void runConsoleMenu() {
    initTrees();
    while (true) {
        printMainMenu();
        std::string input;
        if (!std::getline(std::cin, input)) { std::cout << "\nВыход.\n"; return; }
        while (!input.empty() && std::isspace(static_cast<unsigned char>(input.front()))) input.erase(input.begin());
        while (!input.empty() && std::isspace(static_cast<unsigned char>(input.back()))) input.pop_back();
        if (input.empty()) continue;
        if (input == "q" || input == "Q") { std::cout << "\nВыход.\n"; return; }

        int choice = -1;
        try { size_t pos = 0; choice = std::stoi(input, &pos); if (pos != input.size()) throw std::exception(); }
        catch (...) { std::cout << "\nОшибка ввода.\n"; continue; }

        switch (choice) {
            case 0:  handleSwitchType(); break;
            case 1:  handleListTrees(); break;
            case 2:  handleCreateTree(); break;
            case 3:  handleDeleteTree(); break;
            case 4:  handleSelectTree(); break;
            case 5:  routeToCurrent([](ITreeWrapper* t){ t->insert(); }); break;
            case 6:  routeToCurrent([](ITreeWrapper* t){ t->find(); }); break;
            case 7:  routeToCurrent([](ITreeWrapper* t){ t->remove(); }); break;
            case 8:  routeToCurrent([](ITreeWrapper* t){ t->showFixed(); }); break;
            case 9:  routeToCurrent([](ITreeWrapper* t){ t->showFormat(); }); break;
            case 10: routeToCurrent([](ITreeWrapper* t){ t->showPairs(); }); break;
            case 11: routeToCurrent([](ITreeWrapper* t){ t->showSize(); }); break;
            case 12: routeToCurrent([](ITreeWrapper* t){ t->mapValues(); }); break;
            case 13: routeToCurrent([](ITreeWrapper* t){ t->reduce(); }); break;
            case 14: {
                ITreeWrapper* sub = nullptr;
                routeToCurrent([&sub](ITreeWrapper* t){ t->extractSubtree(sub); });
                if (sub) {
                    std::cout << "Имя для сохранения (Enter = не сохранять): ";
                    std::string name = readLineTrimmed();
                    if (!name.empty()) saveTreeToGlobal(name, sub);
                    else delete sub;
                }
                break;
            }
            case 15: {
                handleListTrees();
                std::cout << "Введите имя дерева для сравнения: ";
                std::string name = readLineTrimmed();
                if (!getTrees().count(name)) { std::cout << "Не найдено.\n"; break; }
                auto tree = getCurrentTree();
                if (tree) tree->containsSubtree(getTrees()[name]);
                break;
            }
            case 16: routeToCurrent([](ITreeWrapper* t){ t->findAbsPath(); }); break;
            case 17: routeToCurrent([](ITreeWrapper* t){ t->findRelPath(); }); break;
            case 18: {
                ITreeWrapper* parsed = nullptr;
                routeToCurrent([&parsed](ITreeWrapper* t){ parsed = t->fromStringInteractive(); });
                if (parsed) {
                    std::cout << "Имя для нового дерева: ";
                    std::string name = readLineTrimmed();
                    if (!name.empty()) saveTreeToGlobal(name, parsed);
                    else delete parsed;
                }
                break;
            }
            case 19: routeToCurrent([](ITreeWrapper* t){ t->saveToString(); }); break;
            case 20: {
                auto tree = getCurrentTree();
                if (!tree) { std::cout << "Нет дерева.\n"; break; }
                std::cout << "Имя для клона: ";
                std::string name = readLineTrimmed();
                if (!name.empty()) saveTreeToGlobal(name, tree->clone());
                break;
            }
            case 21: routeToCurrent([](ITreeWrapper* t){ t->clear(); }); break;
            case 22: {
                resetTestCounters();
                runAllAVLTreeTests();
                std::cout << "\n";
                printSummary();
                break;
            }
            case 23: runPerformanceTests(); break;
            case 24: routeToCurrent([](ITreeWrapper* t){ t->testIterators(); }); break;
            case 25: routeToCurrent([](ITreeWrapper* t){ t->showTreeGraphic(); }); break; // Новый кейс
            default: std::cout << "\nНеизвестный пункт.\n"; break;
        }
    }
}

#endif // LABA1_CONSOLEMENU_H