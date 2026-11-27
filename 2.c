#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <string.h>

int main(void)
{
    setlocale(LC_ALL, "RUS");

    char name[50];
    char spaced[150];
    char greeting[200];

    printf("Введите ваше имя: ");
    if (scanf("%49s", name) != 1)
    {
        printf("Ошибка: не удалось прочитать имя.\n");
        return 1;
    }

    size_t j = 0;
    for (size_t i = 0; name[i] != '\0'; i++)
    {
        spaced[j++] = name[i];
        unsigned char next = (unsigned char)name[i + 1];
        if (next == '\0' || (next & 0xC0) != 0x80)
        {
            spaced[j++] = ' ';
        }
    }
    spaced[j] = '\0';

    strcpy(greeting, "Привет, ");
    strcat(greeting, spaced);
    strcat(greeting, "!");

    printf("%s\n", greeting);

    return 0;
}
