#include <iostream>
#include <string>
#include <io.h>
#include <fcntl.h>

void formatText(std::wstring& s)
{
    bool big = true;
    for (int i = 0; i < s.length(); i++)
    {
        if (s[i] == L' ')
        {
            big = true;
        }

        else
        {
            if (big)
            {
                if (s[i] >= L'а' && s[i] <= L'я')
                    s[i] -= 32;
                else if (s[i] == L'ё')
                    s[i] = L'Ё';
            }
            else
            {
                if (s[i] >= L'А' && s[i] <= L'Я')
                    s[i] += 32;
                else if (s[i] == L'Ё')
                    s[i] = L'ё';
            }
            big = false;
        }
    }
}

bool findWord(std::wstring s, std::wstring word)
{
    if (s.find(word) < s.length())
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool findWord2(std::wstring s, std::wstring word)
{
    for (int i = 0; i < s.length(); i++)
    {
        if (s[i] >= L'А' && s[i] <= L'Я')
        {
            s[i] += 32;
        }
        else if (s[i] == L'Ё')
        {
            s[i] = L'ё';
        }
    }
    for (int i = 0; i < word.length(); i++)
    {
        if (word[i] >= L'А' && word[i] <= L'Я')
        {
            word[i] += 32;
        }
        else if (word[i] == L'Ё')
        {
            word[i] = L'ё';
        }
    }
    if (s.find(word) < s.length())
    {
        return true;
    }
    else
    {
        return false;
    }
}


int main()
{
    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);
    std::wstring s, word;
    std::wcout << L"Введите предложение: ";
    std::getline(std::wcin, s);

    if (s.length() == 0) {
        std::wcout << L"Строка пустая!";
        return 0;
    }

    formatText(s);

    if (s[s.length() - 1] != L'.')
        s += L'.';
    std::wcout << L"Результат: " << s << std::endl;

    std::wcout << L"\n\nЗадание 4\n\n";
    std::wcout << L"Введите слово: ";
    std::wcin >> word;
    if (findWord(s, word))
    {
        std::wcout << L"Слово найдено" << std::endl;
    }
    else
    {
        std::wcout << L"Слово не найдено" << std::endl;
    }

    std::wcout << L"\n\nЗадание 5\n\n";
    if (findWord2(s, word))
    {
        std::wcout << L"Найдено без учета регистра\n";
    }
    else
    {
        std::wcout << L"Не найдено без учета регистра\n";
    }
    return 0;
}