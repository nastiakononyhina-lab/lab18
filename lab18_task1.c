/*
 * Лабораторная работа 18. Структуры данных.
 * Задание 1. Программа для работы с точками на плоскости.
 *
 *   1) структура point (x, y, name) и тип Point через typedef;
 *   2) void  put_point(Point z)          - отображение точки;
 *   3) float dist(Point z, Point w)      - декартово расстояние между точками;
 *   4) Point middle(Point z, Point w)    - середина отрезка между двумя точками;
 *   5*) int  quarter(Point z)            - координатная четверть точки.
 *
 * Для компиляции с gcc нужна математическая библиотека:  gcc lab18_task1.c -o task1 -lm
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

struct point {
    float x;
    float y;
    char  name;
};

/* typedef для структуры point */
typedef struct point Point;

/* ---------- ввод ---------- */

float read_float(const char *prompt)
{
    float x;
    int r;
    for (;;) {
        printf("%s", prompt);
        r = scanf("%f", &x);
        if (r == EOF)
            exit(0);
        if (r == 1)
            return x;
        printf("  Ошибка: нужно число.\n");
        while (getchar() != '\n' && !feof(stdin))
            ;
    }
}

char read_char(const char *prompt)
{
    char c;
    printf("%s", prompt);
    if (scanf(" %c", &c) != 1)
        exit(0);
    return c;
}

/* Ввод точки пользователем */
Point read_point(const char *title)
{
    Point p;
    printf("%s\n", title);
    p.name = read_char("  Имя точки (одна буква): ");
    p.x = read_float("  x = ");
    p.y = read_float("  y = ");
    return p;
}

/* ---------- функции задания ---------- */

/* 2. Отображение точки */
void put_point(Point z)
{
    printf("point %c (%.1f, %.1f)", z.name, z.x, z.y);
}

/* 3. Расстояние |AB| = sqrt((x2-x1)^2 + (y2-y1)^2) */
float dist(Point z, Point w)
{
    float dx = w.x - z.x;
    float dy = w.y - z.y;
    return sqrtf(dx * dx + dy * dy);
}

/* 4. Середина отрезка M((x1+x2)/2; (y1+y2)/2) */
Point middle(Point z, Point w)
{
    Point m;
    m.x = (z.x + w.x) / 2;
    m.y = (z.y + w.y) / 2;
    m.name = 'M';
    return m;
}

/* 5*. Координатная четверть: 1..4; 0 - точка лежит на оси (или в начале координат) */
int quarter(Point z)
{
    if (z.x == 0 || z.y == 0)
        return 0;
    if (z.x > 0)
        return (z.y > 0) ? 1 : 4;
    return (z.y > 0) ? 2 : 3;
}

void put_quarter(Point z)
{
    int q = quarter(z);
    put_point(z);
    if (q == 0)
        printf(" лежит на координатной оси\n");
    else
        printf(" находится в %d четверти\n", q);
}

int main(void)
{
    Point a, b, m;

    setlocale(LC_ALL, "Russian");

    /* --- Задание 1: пример из методички --- */
    printf("=== Задание 1. Структура и её инициализация ===\n");
    a = (Point){ 1.f, 2.f, 'A' };           /* инициализация структуры */
    b.name = 'B'; b.x = 5; b.y = -3;        /* инициализация полей структуры */
    printf("point %c (%.1f, %.1f)\n", b.name, b.x, b.y);

    /* --- Задания 2-5: точки вводит пользователь --- */
    printf("\n=== Задания 2-5. Работа с двумя точками ===\n");
    a = read_point("Первая точка:");
    b = read_point("Вторая точка:");

    printf("\nЗадание 2. Точки:\n  ");
    put_point(a);
    printf("\n  ");
    put_point(b);
    printf("\n");

    printf("\nЗадание 3. Расстояние между точками %c и %c: %.3f\n",
           a.name, b.name, dist(a, b));

    m = middle(a, b);
    printf("\nЗадание 4. Середина отрезка %c%c: ", a.name, b.name);
    put_point(m);
    printf("\n");

    printf("\nЗадание 5*. Координатные четверти:\n  ");
    put_quarter(a);
    printf("  ");
    put_quarter(b);
    printf("  ");
    put_quarter(m);

    return 0;
}
