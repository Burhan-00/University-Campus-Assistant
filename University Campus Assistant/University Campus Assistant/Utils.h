#ifndef UTILS_H
#define UTILS_H

// Small text helpers used by the whole program.

#include <string.h>
#include <stdlib.h>

static const char* const CATEGORIES[5] = { "Study", "Food", "Medical", "Sports", "Administration" };

// Copies text into a fixed-size array without overflowing it
inline void CopyText(char* destination, const char* source, int destinationSize)
{
    strncpy(destination, source, destinationSize - 1);
    destination[destinationSize - 1] = '\0';
}

// Compares two texts ignoring upper / lower case
inline bool IsSameText(const char* first, const char* second)
{
    while (*first != '\0' && *second != '\0')
    {
        char a = *first;
        char b = *second;

        if (a >= 'A' && a <= 'Z')
        {
            a = (char)(a + 32);
        }
        if (b >= 'A' && b <= 'Z')
        {
            b = (char)(b + 32);
        }
        if (a != b)
        {
            return false;
        }

        first++;
        second++;
    }

    return *first == *second;
}

// Removes spaces and tabs at the start and at the end
inline void Trim(char* text)
{
    int length = (int)strlen(text);

    while (length > 0 && (text[length - 1] == ' ' || text[length - 1] == '\t'))
    {
        length--;
        text[length] = '\0';
    }

    int start = 0;

    while (text[start] == ' ' || text[start] == '\t')
    {
        start++;
    }

    if (start > 0)
    {
        memmove(text, text + start, strlen(text + start) + 1);
    }
}

// Reads a positive whole number (returns false if the text is not one)
inline bool ReadPositiveInt(const char* text, int& number)
{
    int length = (int)strlen(text);

    if (length == 0 || length > 9)
    {
        return false;
    }

    for (int i = 0; i < length; i++)
    {
        if (text[i] < '0' || text[i] > '9')
        {
            return false;
        }
    }

    number = atoi(text);
    return number > 0;
}

// Accepts dates written as YYYY-MM-DD
inline bool IsValidDate(const char* text)
{
    if (strlen(text) != 10)
    {
        return false;
    }

    for (int i = 0; i < 10; i++)
    {
        bool isDash = (i == 4 || i == 7);

        if (isDash && text[i] != '-')
        {
            return false;
        }
        if (!isDash && (text[i] < '0' || text[i] > '9'))
        {
            return false;
        }
    }

    int month = (text[5] - '0') * 10 + (text[6] - '0');
    int day = (text[8] - '0') * 10 + (text[9] - '0');

    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
}

// Returns the correctly written category name, or nullptr if the text is not a category
inline const char* FindCategoryName(const char* text)
{
    for (int i = 0; i < 5; i++)
    {
        if (IsSameText(text, CATEGORIES[i]))
        {
            return CATEGORIES[i];
        }
    }

    return nullptr;
}

#endif
