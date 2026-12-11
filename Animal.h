#ifndef ANIMAL_H
#define ANIMAL_H

#include <string>
#include <iostream>

// Абстрактный базовый класс "Животное"
class Animal {
protected:
    std::string breed;   // порода
    std::string color;   // окрас

    static void checkNotEmpty(const std::string& value, const std::string& fieldName);

public:
    Animal();
    Animal(const std::string& breed, const std::string& color);
    Animal(const Animal& other);
    virtual ~Animal();
    Animal& operator=(const Animal& other);

    // set / get
    std::string getBreed() const;
    void setBreed(const std::string& value);
    std::string getColor() const;
    void setColor(const std::string& value);

    // Чисто виртуальные методы: каждый наследник определяет свою сущность
    virtual std::string getType() const = 0;            // название вида ("Рыба")
    virtual std::string getTag() const = 0;             // метка для файла ("FISH")
    virtual Animal* clone() const = 0;                  // полная копия объекта
    virtual int fieldCount() const = 0;                 // число полей
    virtual std::string fieldName(int index) const = 0; // название поля
    virtual std::string getField(int index) const = 0;  // значение поля по номеру
    virtual void setField(int index, const std::string& value) = 0;

    // Общие операции (работают через виртуальные методы)
    void print(std::ostream& os) const;
    void input();                         // ввод всех полей с клавиатуры
    void save(std::ostream& os) const;    // запись в поток (файл)
    void load(std::istream& is);          // чтение из потока (файла)

    bool operator==(const Animal& other) const;
    bool operator!=(const Animal& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Animal& a);
    friend std::istream& operator>>(std::istream& is, Animal& a);
};

#endif
