#include "Animal.h"
#include "Exceptions.h"
#include "Utils.h"

using namespace std;

Animal::Animal() {
    cout << "  [Animal] Конструктор по умолчанию" << endl;
}

Animal::Animal(const string& breed, const string& color) {
    cout << "  [Animal] Конструктор с параметрами" << endl;
    setBreed(breed);
    setColor(color);
}

Animal::Animal(const Animal& other) : breed(other.breed), color(other.color) {
    cout << "  [Animal] Конструктор копирования" << endl;
}

Animal::~Animal() {
    cout << "  [Animal] Деструктор" << endl;
}

Animal& Animal::operator=(const Animal& other) {
    if (this != &other) {
        breed = other.breed;
        color = other.color;
    }
    return *this;
}

void Animal::checkNotEmpty(const string& value, const string& fieldName) {
    if (value.empty())
        throw EmptyFieldException("Поле \"" + fieldName + "\" не может быть пустым");
}

string Animal::getBreed() const { return breed; }
void Animal::setBreed(const string& value) { checkNotEmpty(value, "порода"); breed = value; }
string Animal::getColor() const { return color; }
void Animal::setColor(const string& value) { checkNotEmpty(value, "окрас"); color = value; }

void Animal::print(ostream& os) const {
    os << getType();
    for (int i = 0; i < fieldCount(); ++i)
        os << "\n      " << fieldName(i) << ": " << getField(i);
}

void Animal::input() {
    for (int i = 0; i < fieldCount(); ++i) {
        while (true) {
            try {
                setField(i, readLine("  Введите (" + fieldName(i) + "): "));
                break;
            } catch (const EmptyFieldException& e) {
                cout << "  Ошибка: " << e.what() << endl;
            }
        }
    }
}

void Animal::save(ostream& os) const {
    os << getTag() << "\n";
    for (int i = 0; i < fieldCount(); ++i) os << getField(i) << "\n";
}

void Animal::load(istream& is) {
    for (int i = 0; i < fieldCount(); ++i) {
        string line;
        if (!getline(is, line))
            throw FormatException("Неожиданный конец файла при чтении поля \"" + fieldName(i) + "\"");
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        setField(i, line);
    }
}

bool Animal::operator==(const Animal& other) const {
    if (getTag() != other.getTag() || fieldCount() != other.fieldCount()) return false;
    for (int i = 0; i < fieldCount(); ++i)
        if (getField(i) != other.getField(i)) return false;
    return true;
}

bool Animal::operator!=(const Animal& other) const { return !(*this == other); }

ostream& operator<<(ostream& os, const Animal& a) { a.print(os); return os; }
istream& operator>>(istream& is, Animal& a) { a.load(is); return is; }
