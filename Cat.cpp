#include "Cat.h"
#include "Exceptions.h"

using namespace std;

Cat::Cat() : Animal() {
    cout << "  [Cat] Конструктор по умолчанию" << endl;
}

Cat::Cat(const string& breed, const string& color, const string& ownerName, const string& nickname)
    : Animal(breed, color) {
    cout << "  [Cat] Конструктор с параметрами" << endl;
    setOwnerName(ownerName);
    setNickname(nickname);
}

Cat::Cat(const Cat& other)
    : Animal(other), ownerName(other.ownerName), nickname(other.nickname) {
    cout << "  [Cat] Конструктор копирования" << endl;
}

Cat::~Cat() {
    cout << "  [Cat] Деструктор" << endl;
}

Cat& Cat::operator=(const Cat& other) {
    if (this != &other) {
        Animal::operator=(other);
        ownerName = other.ownerName;
        nickname = other.nickname;
    }
    return *this;
}

string Cat::getOwnerName() const { return ownerName; }
void Cat::setOwnerName(const string& value) { checkNotEmpty(value, "ФИО владельца"); ownerName = value; }
string Cat::getNickname() const { return nickname; }
void Cat::setNickname(const string& value) { checkNotEmpty(value, "кличка"); nickname = value; }

string Cat::getType() const { return "Кошка"; }
string Cat::getTag() const { return "CAT"; }
Animal* Cat::clone() const { return new Cat(*this); }
int Cat::fieldCount() const { return 4; }

string Cat::fieldName(int index) const {
    switch (index) {
        case 0: return "порода";
        case 1: return "окрас";
        case 2: return "ФИО владельца";
        case 3: return "кличка";
    }
    throw IndexException("У кошки нет поля с номером " + to_string(index));
}

string Cat::getField(int index) const {
    switch (index) {
        case 0: return getBreed();
        case 1: return getColor();
        case 2: return getOwnerName();
        case 3: return getNickname();
    }
    throw IndexException("У кошки нет поля с номером " + to_string(index));
}

void Cat::setField(int index, const string& value) {
    switch (index) {
        case 0: setBreed(value); return;
        case 1: setColor(value); return;
        case 2: setOwnerName(value); return;
        case 3: setNickname(value); return;
    }
    throw IndexException("У кошки нет поля с номером " + to_string(index));
}
