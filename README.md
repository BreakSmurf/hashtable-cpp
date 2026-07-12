# 🔑 Custom Hash Table (C++)

Реализация хеш-таблицы с нуля на C++17 — с открытой адресацией (linear probing) и автоматическим ресайзом при превышении load factor. Написана как шаблонный класс (`template<K, V>`), чтобы работать с любыми типами ключей и значений.

## Почему open addressing, а не chaining

Open addressing даёт лучшую кэш-локальность (данные лежат в одном непрерывном массиве, а не в связных списках по бакетам), что на практике быстрее для небольших/средних значений — это было целью проекта: разобраться, как работают структуры данных под капотом, а не полагаться на `std::unordered_map`.

## Возможности

- `insert(key, value)` — вставка / обновление
- `find(key)` — поиск, возвращает `std::optional<V>`
- `remove(key)` — удаление (через tombstone-маркировку)
- `contains(key)`, `size()`, `capacity()`, `empty()`
- Автоматический ресайз (×2) при load factor > 0.7

## Сборка и тесты

```bash
g++ -std=c++17 -O2 -Wall -o tests tests.cpp
./tests
```

Вывод:

```
11 passed, 0 failed
```

## Пример использования

```cpp
#include "HashTable.h"

HashTable<std::string, int> table;
table.insert("apples", 10);
table.insert("bananas", 5);

if (auto val = table.find("apples")) {
    std::cout << *val << "\n"; // 10
}

table.remove("apples");
```

## Стек

C++17, только стандартная библиотека — без внешних зависимостей.

## Возможные улучшения

- Сравнение производительности с `std::unordered_map` (бенчмарк)
- Robin Hood hashing вместо линейного пробинга
- Поддержка кастомных хеш-функций через шаблонный параметр
