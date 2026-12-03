// ConsoleApplication1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <windows.h> 
using namespace std;

// 1. Построение префикс-функции (для кириллицы)
vector<int> getPi(const wstring& p) {
    int m = p.length();
    vector<int> pi(m, 0);
    for (int i = 1, j = 0; i < m; i++) {
        while (j > 0 && p[i] != p[j]) j = pi[j - 1];
        if (p[i] == p[j]) j++;
        pi[i] = j;
    }
    return pi;
}

// 2. Алгоритм КМП
vector<int> kmpSearch(const wstring& text, const wstring& pat) {
    vector<int> res;
    if (pat.empty()) return res;
    vector<int> pi = getPi(pat);
    for (int i = 0, j = 0; i < text.length(); i++) {
        while (j > 0 && text[i] != pat[j]) j = pi[j - 1];
        if (text[i] == pat[j]) j++;
        if (j == pat.length()) {
            res.push_back(i - j + 1);
            j = pi[j - 1];
        }
    }
    return res;
}

// 3. Частотный словарь через unordered_map
void printFreq(const wstring& text) {
    unordered_map<wchar_t, int> freq; // wchar_t — чтобы хранить русские буквы
    for (wchar_t c : text) {
        if (c != L' ') freq[c]++; // Пробелы не считаем (по желанию можно убрать if)
    }

    wcout << L"\nЧастотный словарь символов:\n";
    for (const auto& pair : freq) {
        wcout << L"'" << pair.first << L"': " << pair.second << L"\n";
    }
}

int main() {
    SetConsoleCP(1251);       // Устанавливаем кодировку ввода (кириллица Windows)
    SetConsoleOutputCP(1251); // Устанавливаем кодировку вывода (кириллица Windows)
    setlocale(LC_ALL, "ru");

    // 2. Считывание текста с клавиатуры
    wstring text;
    wcout << L"Введите текст: ";
    getline(wcin, text); // Читаем всю строку, включая пробелы

    // 3. Считывание образца для поиска
    wstring pattern;
    wcout << L"Введите образец для поиска: ";
    getline(wcin, pattern);

    // 4. Поиск вхождений (КМП)
    vector<int> pos = kmpSearch(text, pattern);

    // 5. Вывод позиций
    wcout << L"\nВхождения на позициях (с 0): ";
    if (pos.empty()) wcout << L"не найдено";
    else for (int p : pos) wcout << p << L" ";
    wcout << L"\n";

    // 6. Доп. обработка (STL: Частотный словарь)
    printFreq(text);

    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
