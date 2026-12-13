#include "Fish.h"
#include "Exceptions.h"

using namespace std;

Fish::Fish() : Animal() {
    cout << "  [Fish] Конструктор по умолчанию" << endl;
}

Fish::Fish(const string& breed, const string& color, const string& foodType)
    : Animal(breed, color) {
    cout << "  [Fish] Конструктор с параметрами" << endl;
    setFoodType(foodType);
}

Fish::Fish(const Fish& other) : Animal(other), foodType(other.foodType) {
    cout << "  [Fish] Конструктор копирования" << endl;
}

Fish::~Fish() {
    cout << "  [Fish] Деструктор" << endl;
}

Fish& Fish::operator=(const Fish& other) {
    if (this != &other) {
        Animal::operator=(other);
        foodType = other.foodType;
    }
    return *this;
}

string Fish::getFoodType() const { return foodType; }
void Fish::setFoodType(const string& value) { checkNotEmpty(value, "тип питания"); foodType = value; }

string Fish::getType() const { return "Рыба"; }
string Fish::getTag() const { return "FISH"; }
Animal* Fish::clone() const { return new Fish(*this); }
int Fish::fieldCount() const { return 3; }

string Fish::fieldName(int index) const {
    switch (index) {
        case 0: return "порода";
        case 1: return "окрас";
        case 2: return "тип питания";
    }
    throw IndexException("У рыбы нет поля с номером " + to_string(index));
}

string Fish::getField(int index) const {
    switch (index) {
        case 0: return getBreed();
        case 1: return getColor();
        case 2: return getFoodType();
    }
    throw IndexException("У рыбы нет поля с номером " + to_string(index));
}

void Fish::setField(int index, const string& value) {
    switch (index) {
        case 0: setBreed(value); return;
        case 1: setColor(value); return;
        case 2: setFoodType(value); return;
    }
    throw IndexException("У рыбы нет поля с номером " + to_string(index));
}
