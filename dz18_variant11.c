/*
 * Домашнее задание к работе 18 «Структуры данных», вариант 11.
 *
 * Запись «Автомобиль»:
 *     марка автомобиля, производитель, тип, год выпуска, дата регистрации.
 * Ввести 5-10 различных записей и вывести сведения о машинах марки "Ford",
 * зарегистрированных до 2000-го года.
 *
 * Принятые уточнения:
 *   - марка сравнивается без учёта регистра (Ford, FORD, ford - одна марка);
 *   - "до 2000-го года" означает год регистрации < 2000 (машины, зарегистрированные
 *     1 января 2000 года, в выборку не входят);
 *   - дата регистрации - вложенная структура Date (день, месяц, год);
 *   - ввод можно сделать вручную либо загрузить готовый набор из 8 записей.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#define NAME_LEN   40
#define MIN_CARS   5
#define MAX_CARS   10
#define LIMIT_YEAR 2000
#define MAKE_TO_FIND "Ford"

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char brand[NAME_LEN];       /* марка автомобиля */
    char maker[NAME_LEN];       /* производитель */
    char type[NAME_LEN];        /* тип (кузова) */
    int  year;                  /* год выпуска */
    Date reg;                   /* дата регистрации */
} Car;

/* ---------- ввод ---------- */

/* Чтение строки целиком (с пробелами), без перевода строки */
void read_line(const char *prompt, char *buf, int size)
{
    for (;;) {
        printf("%s", prompt);
        if (fgets(buf, size, stdin) == NULL)
            exit(0);
        buf[strcspn(buf, "\r\n")] = '\0';
        if (buf[0] != '\0')
            return;
        printf("  Ошибка: строка не должна быть пустой.\n");
    }
}

int read_int(const char *prompt, int lo, int hi)
{
    char line[64];
    int x;
    for (;;) {
        printf("%s", prompt);
        if (fgets(line, sizeof line, stdin) == NULL)
            exit(0);
        if (sscanf(line, "%d", &x) == 1 && x >= lo && x <= hi)
            return x;
        printf("  Ошибка: нужно целое число от %d до %d.\n", lo, hi);
    }
}

int days_in_month(int year, int month)
{
    static const int d[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    return (month == 2 && leap) ? 29 : d[month - 1];
}

Car read_car(int number)
{
    Car c;

    printf("\n--- Автомобиль %d ---\n", number);
    read_line("Марка автомобиля: ", c.brand, NAME_LEN);
    read_line("Производитель: ", c.maker, NAME_LEN);
    read_line("Тип: ", c.type, NAME_LEN);
    c.year = read_int("Год выпуска (1900-2100): ", 1900, 2100);
    for (;;) {
        printf("Дата регистрации:\n");
        c.reg.year  = read_int("  год: ", 1900, 2100);
        c.reg.month = read_int("  месяц (1-12): ", 1, 12);
        c.reg.day   = read_int("  день: ", 1, days_in_month(c.reg.year, c.reg.month));
        if (c.reg.year >= c.year)
            break;
        printf("  Ошибка: автомобиль не может быть зарегистрирован раньше, чем выпущен.\n");
    }
    return c;
}

/* Готовый набор записей для проверки */
int load_demo(Car *cars)
{
    static const Car demo[8] = {
        { "Ford",   "Ford Motor Company", "седан",    1995, { 12,  3, 1996 } },
        { "Toyota", "Toyota Motor",       "хэтчбек",  1998, {  2,  5, 1999 } },
        { "Ford",   "Ford Motor Company", "универсал",1999, {  1, 12, 1999 } },
        { "Ford",   "Ford Motor Company", "хэтчбек",  2005, { 20,  6, 2006 } },
        { "BMW",    "BMW AG",             "седан",    1997, {  5,  9, 1997 } },
        { "ford",   "Ford Werke",         "пикап",    1988, { 30, 10, 1989 } },
        { "Lada",   "АвтоВАЗ",            "седан",    1999, { 31, 12, 1999 } },
        { "Ford",   "Ford Motor Company", "купе",     1999, {  1,  1, 2000 } }
    };
    int i;
    for (i = 0; i < 8; i++)
        cars[i] = demo[i];
    return 8;
}

/* ---------- обработка и вывод ---------- */

/* Сравнение строк без учёта регистра (для латиницы) */
int equal_nocase(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}

void put_car(const Car *c)
{
    printf("  Марка: %s\n", c->brand);
    printf("  Производитель: %s\n", c->maker);
    printf("  Тип: %s\n", c->type);
    printf("  Год выпуска: %d\n", c->year);
    printf("  Дата регистрации: %02d.%02d.%d\n", c->reg.day, c->reg.month, c->reg.year);
}

/* Подходит ли машина под условие индивидуального варианта */
int is_needed(const Car *c)
{
    return equal_nocase(c->brand, MAKE_TO_FIND) && c->reg.year < LIMIT_YEAR;
}

/* Вывод всех записей массива */
void put_all(const Car *cars, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        printf("\nЗапись %d:\n", i + 1);
        put_car(&cars[i]);
    }
}

/* Поиск и вывод подходящих машин; возвращает их количество */
int find_and_print(const Car *cars, int n)
{
    int i, found = 0;

    for (i = 0; i < n; i++)
        if (is_needed(&cars[i])) {
            found++;
            printf("\nЗапись %d:\n", i + 1);
            put_car(&cars[i]);
        }
    return found;
}

int main(void)
{
    Car cars[MAX_CARS];
    int n, i, mode, found;

    setlocale(LC_ALL, "Russian");

    printf("1 - ввести записи вручную, 2 - загрузить готовый набор\n");
    mode = read_int("Ваш выбор: ", 1, 2);

    if (mode == 1) {
        n = read_int("Сколько записей ввести (5-10): ", MIN_CARS, MAX_CARS);
        for (i = 0; i < n; i++)
            cars[i] = read_car(i + 1);
    } else {
        n = load_demo(cars);
    }

    printf("\n===== Все записи (%d) =====", n);
    put_all(cars, n);

    printf("\n===== Машины марки \"%s\", зарегистрированные до %d года =====", MAKE_TO_FIND, LIMIT_YEAR);
    found = find_and_print(cars, n);
    if (found == 0)
        printf("\nТаких автомобилей нет.\n");
    else
        printf("\nНайдено автомобилей: %d\n", found);

    return 0;
}
