#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Виведення вмісту текстового файлу на екран
void PrintTXT(const char* fname)
{
    ifstream fin(fname);
    if (!fin.is_open())
    {
        cerr << "Помилка відкриття файлу \"" << fname << "\"." << endl;
        return;
    }

    cout << "Вміст файлу \"" << fname << "\":" << endl;
    string line;
    bool isFirstLine = true;

    while (getline(fin, line))
    {
        // Пропускаємо UTF-8 BOM на початку першого рядка, якщо він є
        if (isFirstLine && line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF)
        {
            line.erase(0, 3);
        }
        isFirstLine = false;

        cout << line << endl;
    }
    cout << endl;

    fin.close();
}

// Пошук координат третьої коми: targetRow (i) та targetCol (j)
bool FindThirdCommaCPP(const char* fname, int& targetRow, int& targetCol)
{
    ifstream fin(fname);
    if (!fin.is_open())
        return false;

    string line;
    int row = 0;        // поточний номер рядка (з 1)
    int commaCount = 0; // лічильник знайдених ком

    while (getline(fin, line))
    {
        row++;

        // Пропускаємо UTF-8 BOM на початку першого рядка, якщо він є
        if (row == 1 && line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF)
        {
            line.erase(0, 3);
        }

        int col = 0; // позиція символу в поточному рядку (з 1)
        for (size_t k = 0; k < line.length(); k++)
        {
            // Рахуємо лише початкові байти UTF-8 символів (ігноруємо байти продовження 10xxxxxx)
            if ((static_cast<unsigned char>(line[k]) & 0xC0) != 0x80)
            {
                col++;
                if (line[k] == ',')
                {
                    commaCount++;
                    if (commaCount == 3)
                    {
                        targetRow = row;
                        targetCol = col;
                        fin.close();
                        return true;
                    }
                }
            }
        }
    }

    fin.close();
    return false;
}

#ifndef UNIT_TEST
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    char fname[100];
    cout << "Введіть ім'я файлу: ";
    cin >> fname;

    PrintTXT(fname);

    int i = 0, j = 0;
    if (FindThirdCommaCPP(fname, i, j))
    {
        cout << "Третя за порядком кома знайдена:" << endl;
        cout << "i (номер рядка) = " << i << endl;
        cout << "j (позиція в рядку) = " << j << endl;
    }
    else
    {
        cout << "Файл не знайдено або він містить менше трьох ком." << endl;
    }

    return 0;
}
#endif