#include <iostream>
#include <clocale>
#include "Keeper.h"
#include "Fish.h"
#include "Bird.h"
#include "Cat.h"
#include "Exceptions.h"
#include "Utils.h"

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

void addAnimal(Keeper& keeper) {
    cout << "Какое животное добавить?\n  1. Рыба\n  2. Птица\n  3. Кошка\n";
    int t = readInt("Ваш выбор: ", 1, 3);
    Animal* a = nullptr;
    if (t == 1) a = new Fish();
    else if (t == 2) a = new Bird();
    else a = new Cat();
    try {
        a->input();
        keeper.add(a);
    } catch (...) {
        delete a;
        throw;
    }
    cout << "Животное добавлено." << endl;
}

void removeAnimal(Keeper& keeper) {
    if (keeper.getCount() == 0) { cout << "Хранилище пусто, удалять нечего." << endl; return; }
    int n = readInt("Номер животного для удаления (1-" + to_string(keeper.getCount()) + "): ",
                    1, 1000000);
    keeper.remove(n - 1);   // при неверном номере бросит IndexException
    cout << "Животное удалено." << endl;
}

void showOne(const Keeper& keeper) {
    if (keeper.getCount() == 0) { cout << "Хранилище пусто." << endl; return; }
    int n = readInt("Номер животного (1-" + to_string(keeper.getCount()) + "): ", 1, 1000000);
    cout << "  " << n << ") " << keeper[n - 1] << endl;
}

void editAnimal(Keeper& keeper) {
    if (keeper.getCount() == 0) { cout << "Хранилище пусто, изменять нечего." << endl; return; }
    int n = readInt("Номер животного для изменения (1-" + to_string(keeper.getCount()) + "): ",
                    1, 1000000);
    Animal& a = keeper[n - 1];
    cout << "Поля объекта (" << a.getType() << "):" << endl;
    for (int i = 0; i < a.fieldCount(); ++i)
        cout << "  " << (i + 1) << ". " << a.fieldName(i) << " = " << a.getField(i) << endl;
    int f = readInt("Номер поля для изменения: ", 1, a.fieldCount());
    a.setField(f - 1, readLine("Новое значение (" + a.fieldName(f - 1) + "): "));
    cout << "Значение изменено." << endl;
}

void demoConstructors(const Keeper& keeper) {
    cout << "--- Демонстрация конструкторов Fish (данные вводите вы) ---" << endl;
    string breed = readLine("Порода: ");
    string color = readLine("Окрас: ");
    string food = readLine("Тип питания: ");
    {
        Fish f1;                           // без параметров
        Fish f2(breed, color, food);       // с параметрами
        Fish f3(f2);                       // копирования
        f1 = f3;                           // оператор присваивания
        cout << "f1 == f2 ? " << (f1 == f2 ? "да" : "нет") << endl;
        cout << "Содержимое f1: " << f1 << endl;
        cout << "--- Конец блока: вызываются деструкторы ---" << endl;
    }
    cout << "--- Копирование всего хранилища (глубокое копирование) ---" << endl;
    {
        Keeper copy(keeper);
        cout << copy << endl;
        cout << "--- Конец блока: удаляется копия хранилища ---" << endl;
    }
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    Keeper keeper;
    try {
        while (true) {
            cout << "\n===== ХРАНИЛИЩЕ ЖИВОТНЫХ =====\n"
                 << "1. Добавить животное\n"
                 << "2. Удалить животное\n"
                 << "3. Показать все\n"
                 << "4. Показать одно\n"
                 << "5. Изменить данные животного\n"
                 << "6. Сохранить в файл\n"
                 << "7. Загрузить из файла\n"
                 << "8. Демонстрация конструкторов\n"
                 << "0. Выход" << endl;
            int choice = readInt("Ваш выбор: ", 0, 8);
            if (choice == 0) break;
            try {
                switch (choice) {
                    case 1: addAnimal(keeper); break;
                    case 2: removeAnimal(keeper); break;
                    case 3: cout << "В хранилище животных: " << keeper.getCount() << "\n" << keeper << endl; break;
                    case 4: showOne(keeper); break;
                    case 5: editAnimal(keeper); break;
                    case 6: {
                        string name = readLine("Имя файла: ");
                        keeper.saveToFile(name);
                        cout << "Сохранено в файл " << name << endl;
                        break;
                    }
                    case 7: {
                        string name = readLine("Имя файла: ");
                        keeper.loadFromFile(name);
                        cout << "Загружено животных: " << keeper.getCount() << endl;
                        break;
                    }
                    case 8: demoConstructors(keeper); break;
                }
            } catch (const InputException&) {
                throw;   // поток ввода закрыт - дальше работать нельзя
            } catch (const AnimalException& e) {
                cout << "ОШИБКА: " << e.what() << endl;
            }
        }
    } catch (const exception& e) {
        cerr << "Критическая ошибка: " << e.what() << endl;
    }

    cout << "Завершение программы." << endl;
    return 0;
}
