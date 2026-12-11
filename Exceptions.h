#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>

// Базовое исключение программы: хранит текст, поясняющий ситуацию
class AnimalException : public std::exception {
private:
    std::string message;
public:
    explicit AnimalException(const std::string& msg);
    const char* what() const noexcept override;
};

// Попытка записать пустое значение в поле
class EmptyFieldException : public AnimalException {
public:
    explicit EmptyFieldException(const std::string& msg);
};

// Неверный индекс (номер) элемента
class IndexException : public AnimalException {
public:
    explicit IndexException(const std::string& msg);
};

// Ошибка открытия/записи/чтения файла
class FileException : public AnimalException {
public:
    explicit FileException(const std::string& msg);
};

// Неверный формат данных в файле
class FormatException : public AnimalException {
public:
    explicit FormatException(const std::string& msg);
};

// Ошибка ввода с клавиатуры (поток закрыт)
class InputException : public AnimalException {
public:
    explicit InputException(const std::string& msg);
};

#endif
