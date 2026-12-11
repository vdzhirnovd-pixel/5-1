#include "Exceptions.h"

AnimalException::AnimalException(const std::string& msg) : message(msg) {}
const char* AnimalException::what() const noexcept { return message.c_str(); }

EmptyFieldException::EmptyFieldException(const std::string& msg) : AnimalException(msg) {}
IndexException::IndexException(const std::string& msg) : AnimalException(msg) {}
FileException::FileException(const std::string& msg) : AnimalException(msg) {}
FormatException::FormatException(const std::string& msg) : AnimalException(msg) {}
InputException::InputException(const std::string& msg) : AnimalException(msg) {}
