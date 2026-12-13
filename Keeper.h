#ifndef KEEPER_H
#define KEEPER_H

#include "Animal.h"
#include <string>
#include <iostream>

// Контейнер-хранитель: динамический массив указателей на Animal.
// Владеет объектами (удаляет их в деструкторе).
class Keeper {
private:
    Animal** items;   // динамический массив указателей
    int count;        // сколько объектов хранится
    int capacity;     // вместимость массива

    void grow();                       // увеличение вместимости
    void swapWith(Keeper& other);      // обмен содержимым
    static Animal* createByTag(const std::string& tag);

public:
    Keeper();
    explicit Keeper(int capacity);
    Keeper(const Keeper& other);
    ~Keeper();
    Keeper& operator=(const Keeper& other);

    int getCount() const;
    void add(Animal* animal);          // добавить (Keeper становится владельцем)
    void remove(int index);            // удалить по индексу (с 0)
    void clear();

    Animal& operator[](int index);
    const Animal& operator[](int index) const;

    void saveToFile(const std::string& fileName) const;
    void loadFromFile(const std::string& fileName);

    friend std::ostream& operator<<(std::ostream& os, const Keeper& k);
};

#endif
