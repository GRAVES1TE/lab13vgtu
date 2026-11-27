#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <string.h>

static int starts_with_upper(const char *word)
{
    if (word == NULL || word[0] == '\0')
    {
        return 0;
    }

    unsigned char c0 = (unsigned char)word[0];
    if (c0 >= 'A' && c0 <= 'Z')
    {
        return 1;
    }

    if (c0 == 0xD0)
    {
        unsigned char c1 = (unsigned char)word[1];
        if (c1 == 0x81 || (c1 >= 0x90 && c1 <= 0xAF))
        {
            return 1;
        }
    }

    return 0;
}

int main(void)
{
    setlocale(LC_ALL, "RUS");

    char str[512];
    printf("Введите строку текста:\n");
    if (fgets(str, (int)sizeof(str), stdin) == NULL)
    {
        printf("Ошибка: не удалось прочитать строку.\n");
        return 1;
    }

    const char *delims = " \t\r\n.,!?;:\"()[]{}";
    char *prev_word = NULL;
    int prev_upper = 0;
    int found_pairs = 0;

    char *curr_word = strtok(str, delims);
    while (curr_word != NULL)
    {
        int curr_upper = starts_with_upper(curr_word);
        if (prev_word != NULL && prev_upper && curr_upper)
        {
            if (found_pairs == 0)
            {
                printf("Найденные пары соседних слов с заглавной буквы:\n");
            }
            printf("  %s %s\n", prev_word, curr_word);
            found_pairs++;
        }
        prev_word = curr_word;
        prev_upper = curr_upper;
        curr_word = strtok(NULL, delims);
    }

    if (found_pairs == 0)
    {
        printf("Двух соседних слов, начинающихся с большой буквы, не найдено.\n");
    }

    return 0;
}
