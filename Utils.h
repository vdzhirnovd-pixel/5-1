#ifndef UTILS_H
#define UTILS_H

#include <string>

// Читает строку с клавиатуры (с пробелами), убирает пробелы по краям
std::string readLine(const std::string& prompt);

// Читает целое число из диапазона [minValue, maxValue], повторяя запрос при ошибке
int readInt(const std::string& prompt, int minValue, int maxValue);

#endif
