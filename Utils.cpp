#include "Utils.h"
#include "Exceptions.h"
#include <iostream>

using namespace std;

string readLine(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) throw InputException("Ввод прерван: конец потока ввода");
    size_t b = s.find_first_not_of(" \t\r");
    if (b == string::npos) return "";
    size_t e = s.find_last_not_of(" \t\r");
    return s.substr(b, e - b + 1);
}

int readInt(const string& prompt, int minValue, int maxValue) {
    while (true) {
        string s = readLine(prompt);
        try {
            size_t pos = 0;
            int v = stoi(s, &pos);
            if (pos != s.size()) throw invalid_argument("not a number");
            if (v < minValue || v > maxValue) {
                cout << "Ошибка: число должно быть от " << minValue << " до " << maxValue << endl;
                continue;
            }
            return v;
        } catch (const exception&) {
            cout << "Ошибка: нужно ввести целое число" << endl;
        }
    }
}
