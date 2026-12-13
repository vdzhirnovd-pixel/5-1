#include "Bird.h"
#include "Exceptions.h"

using namespace std;

Bird::Bird() : Animal() {
    cout << "  [Bird] Конструктор по умолчанию" << endl;
}

Bird::Bird(const string& breed, const string& color, const string& diet, const string& habitat)
    : Animal(breed, color) {
    cout << "  [Bird] Конструктор с параметрами" << endl;
    setDiet(diet);
    setHabitat(habitat);
}

Bird::Bird(const Bird& other) : Animal(other), diet(other.diet), habitat(other.habitat) {
    cout << "  [Bird] Конструктор копирования" << endl;
}

Bird::~Bird() {
    cout << "  [Bird] Деструктор" << endl;
}

Bird& Bird::operator=(const Bird& other) {
    if (this != &other) {
        Animal::operator=(other);
        diet = other.diet;
        habitat = other.habitat;
    }
    return *this;
}

string Bird::getDiet() const { return diet; }
void Bird::setDiet(const string& value) { checkNotEmpty(value, "чем питается"); diet = value; }
string Bird::getHabitat() const { return habitat; }
void Bird::setHabitat(const string& value) { checkNotEmpty(value, "где обитает"); habitat = value; }

string Bird::getType() const { return "Птица"; }
string Bird::getTag() const { return "BIRD"; }
Animal* Bird::clone() const { return new Bird(*this); }
int Bird::fieldCount() const { return 4; }

string Bird::fieldName(int index) const {
    switch (index) {
        case 0: return "порода";
        case 1: return "окрас";
        case 2: return "чем питается";
        case 3: return "где обитает";
    }
    throw IndexException("У птицы нет поля с номером " + to_string(index));
}

string Bird::getField(int index) const {
    switch (index) {
        case 0: return getBreed();
        case 1: return getColor();
        case 2: return getDiet();
        case 3: return getHabitat();
    }
    throw IndexException("У птицы нет поля с номером " + to_string(index));
}

void Bird::setField(int index, const string& value) {
    switch (index) {
        case 0: setBreed(value); return;
        case 1: setColor(value); return;
        case 2: setDiet(value); return;
        case 3: setHabitat(value); return;
    }
    throw IndexException("У птицы нет поля с номером " + to_string(index));
}
