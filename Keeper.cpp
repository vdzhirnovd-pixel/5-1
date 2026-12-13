#include "Keeper.h"
#include "Fish.h"
#include "Bird.h"
#include "Cat.h"
#include "Exceptions.h"
#include <fstream>

using namespace std;

Keeper::Keeper() : items(nullptr), count(0), capacity(0) {
    cout << "[Keeper] Конструктор по умолчанию" << endl;
}

Keeper::Keeper(int cap) : items(nullptr), count(0), capacity(0) {
    cout << "[Keeper] Конструктор с параметрами" << endl;
    if (cap < 0) throw AnimalException("Вместимость хранилища не может быть отрицательной");
    if (cap > 0) {
        items = new Animal*[cap];
        capacity = cap;
    }
}

Keeper::Keeper(const Keeper& other) : items(nullptr), count(0), capacity(0) {
    cout << "[Keeper] Конструктор копирования" << endl;
    if (other.capacity > 0) {
        items = new Animal*[other.capacity];
        capacity = other.capacity;
    }
    for (int i = 0; i < other.count; ++i) {
        items[i] = other.items[i]->clone();   // глубокое копирование
        ++count;
    }
}

Keeper::~Keeper() {
    cout << "[Keeper] Деструктор" << endl;
    clear();
    delete[] items;
}

Keeper& Keeper::operator=(const Keeper& other) {
    if (this != &other) {
        Keeper tmp(other);
        swapWith(tmp);
    }
    return *this;
}

void Keeper::swapWith(Keeper& other) {
    Animal** i = items;  items = other.items;  other.items = i;
    int c = count;       count = other.count;  other.count = c;
    int p = capacity;    capacity = other.capacity;  other.capacity = p;
}

void Keeper::grow() {
    int newCap = (capacity == 0) ? 4 : capacity * 2;
    Animal** bigger = new Animal*[newCap];
    for (int i = 0; i < count; ++i) bigger[i] = items[i];
    delete[] items;
    items = bigger;
    capacity = newCap;
}

int Keeper::getCount() const { return count; }

void Keeper::add(Animal* animal) {
    if (animal == nullptr) throw AnimalException("Нельзя добавить пустой указатель");
    if (count == capacity) grow();
    items[count++] = animal;
}

void Keeper::remove(int index) {
    if (index < 0 || index >= count)
        throw IndexException("Нет животного с номером " + to_string(index + 1) +
                             " (в хранилище " + to_string(count) + " шт.)");
    delete items[index];
    for (int i = index; i < count - 1; ++i) items[i] = items[i + 1];
    --count;
}

void Keeper::clear() {
    for (int i = 0; i < count; ++i) delete items[i];
    count = 0;
}

Animal& Keeper::operator[](int index) {
    if (index < 0 || index >= count)
        throw IndexException("Нет животного с номером " + to_string(index + 1) +
                             " (в хранилище " + to_string(count) + " шт.)");
    return *items[index];
}

const Animal& Keeper::operator[](int index) const {
    if (index < 0 || index >= count)
        throw IndexException("Нет животного с номером " + to_string(index + 1) +
                             " (в хранилище " + to_string(count) + " шт.)");
    return *items[index];
}

Animal* Keeper::createByTag(const string& tag) {
    if (tag == "FISH") return new Fish();
    if (tag == "BIRD") return new Bird();
    if (tag == "CAT")  return new Cat();
    throw FormatException("Неизвестный тип животного в файле: \"" + tag + "\"");
}

void Keeper::saveToFile(const string& fileName) const {
    ofstream out(fileName.c_str());
    if (!out) throw FileException("Не удалось открыть файл для записи: " + fileName);
    out << count << "\n";
    for (int i = 0; i < count; ++i) items[i]->save(out);
    if (!out) throw FileException("Ошибка при записи в файл: " + fileName);
}

void Keeper::loadFromFile(const string& fileName) {
    ifstream in(fileName.c_str());
    if (!in) throw FileException("Не удалось открыть файл для чтения: " + fileName);

    string line;
    if (!getline(in, line)) throw FormatException("Файл пуст: " + fileName);
    int n = 0;
    try {
        size_t pos = 0;
        n = stoi(line, &pos);
        if (pos != line.size() && !(pos + 1 == line.size() && line[pos] == '\r'))
            throw invalid_argument("bad");
    } catch (const exception&) {
        throw FormatException("Первая строка файла должна содержать количество животных");
    }
    if (n < 0) throw FormatException("Количество животных в файле отрицательное");

    Keeper loaded;   // сначала читаем во временный Keeper: при ошибке текущие данные не теряются
    for (int i = 0; i < n; ++i) {
        string tag;
        if (!getline(in, tag)) throw FormatException("Неожиданный конец файла: ожидалось животных " + to_string(n));
        if (!tag.empty() && tag[tag.size() - 1] == '\r') tag.erase(tag.size() - 1);
        Animal* a = createByTag(tag);
        try {
            a->load(in);
        } catch (...) {
            delete a;
            throw;
        }
        loaded.add(a);
    }
    swapWith(loaded);   // старое содержимое удалится вместе с loaded
}

ostream& operator<<(ostream& os, const Keeper& k) {
    if (k.count == 0) {
        os << "  [хранилище пусто]";
        return os;
    }
    for (int i = 0; i < k.count; ++i) {
        os << "  " << (i + 1) << ") " << *k.items[i];
        if (i + 1 < k.count) os << "\n";
    }
    return os;
}
