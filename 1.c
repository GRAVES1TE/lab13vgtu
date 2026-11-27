#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <ctype.h>

int main(void)
{
    setlocale(LC_ALL, "RUS");

    char name[50];
    char greeting[128];

    printf("Введите ваше имя: ");
    if (scanf("%49s", name) != 1)
    {
        printf("Ошибка: не удалось прочитать имя.\n");
        return 1;
    }

    for (size_t i = 0; name[i] != '\0'; i++)
    {
        name[i] = (char)toupper((unsigned char)name[i]);
    }

    strcpy(greeting, "Привет, ");
    strcat(greeting, name);

    while (strlen(greeting) < 40 && strlen(greeting) < sizeof(greeting) - 1)
    {
        strcat(greeting, "!");
    }

    printf("%s\n", greeting);
    printf("Длина строки (в байтах): %lu\n", (unsigned long)strlen(greeting));

    return 0;
}
