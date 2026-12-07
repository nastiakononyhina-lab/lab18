/*
 * Лабораторная работа 18. Структуры данных.
 * Задание 2. Программа, выводящая на экран текущее время.
 *
 * 2.1  Время: time() -> localtime() -> структура tm -> printf.
 * 2.2  Двенадцать сообщений о текущем моменте; строки формируются sprintf().
 * 2.3  Те же сообщения по центру строки экрана (80 символов), свободное
 *      место заполнено '*', вывод оформлен в виде прямоугольного окна.
 *
 * Принятые допущения:
 *   - московское время берётся как UTC+3 (time() + 3 часа и gmtime()), поэтому
 *     программа показывает московское время независимо от пояса компьютера.
 *     Если нужно время компьютера, как в методичке, скомпилируйте с -DUSE_LOCALTIME;
 *   - первая пара начинается в 8:30, пара длится 90 минут (расписание пар задано
 *     таблицей PAIR_START и легко меняется);
 *   - "до воскресенья" считается до 00:00 ближайшего воскресенья; если сегодня
 *     воскресенье, выводится соответствующее сообщение;
 *   - "N месяцев и k дней" - полные месяцы и остаток дней до конца текущего месяца.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>

#define MSK_OFFSET   (3 * 3600)     /* Москва = UTC+3 */
#define SCREEN_W     80             /* ширина строки экрана */
#define DATE_SEP     '.'            /* разделитель в дате (п. 2.2.2) */
#define PAIRS        6
#define PAIR_LEN_MIN 90
#define FIRST_PAIR   510            /* 8:30 в минутах от полуночи */
#define NMSG         12

static const int PAIR_START[PAIRS] = { 510, 610, 730, 850, 950, 1050 };

static const char *WEEKDAY[7] = {
    "воскресенье", "понедельник", "вторник", "среда",
    "четверг", "пятница", "суббота"
};
static const char *MONTH_GEN[12] = {
    "января", "февраля", "марта", "апреля", "мая", "июня",
    "июля", "августа", "сентября", "октября", "ноября", "декабря"
};
static const char *ROMAN[12] = {
    "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X", "XI", "XII"
};
static const char *SEASON_NOM[4] = { "зима", "весна", "лето", "осень" };
static const char *SEASON_GEN[4] = { "зимы", "весны", "лета", "осени" };
static const int   SEASON_START_MON[4] = { 11, 2, 5, 8 };   /* дек, март, июнь, сент */

/* ---------- вспомогательные функции ---------- */

/* Склонение: 1 день, 2 дня, 5 дней */
const char *plural(int n, const char *one, const char *few, const char *many)
{
    int n100 = n % 100, n10 = n % 10;
    if (n100 >= 11 && n100 <= 14)
        return many;
    if (n10 == 1)
        return one;
    if (n10 >= 2 && n10 <= 4)
        return few;
    return many;
}

int is_leap(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

/* Число дней в месяце (mon: 0..11) */
int days_in_month(int year, int mon)
{
    static const int d[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    return (mon == 1 && is_leap(year)) ? 29 : d[mon];
}

/* Номер дня в году (1..366) */
int day_of_year(int year, int mon, int mday)
{
    int i, n = mday;
    for (i = 0; i < mon; i++)
        n += days_in_month(year, i);
    return n;
}

/* Время года: 0 - зима, 1 - весна, 2 - лето, 3 - осень */
int season_of(int mon)
{
    if (mon == 11 || mon <= 1)
        return 0;
    if (mon <= 4)
        return 1;
    if (mon <= 7)
        return 2;
    return 3;
}

/* Ширина строки в символах: работает и для UTF-8, и для однобайтовой кодировки */
int text_width(const char *s)
{
    const unsigned char *p = (const unsigned char *)s;
    int utf8 = 0, n = 0;

    for (; *p; p++)                          /* есть ли пары байтов UTF-8 для кириллицы? */
        if ((*p == 0xD0 || *p == 0xD1) && (p[1] & 0xC0) == 0x80) {
            utf8 = 1;
            break;
        }
    for (p = (const unsigned char *)s; *p; p++)
        if (!utf8 || (*p & 0xC0) != 0x80)    /* в UTF-8 байты-продолжения не считаем */
            n++;
    return n;
}

/* ---------- формирование сообщений п. 2.2 ---------- */

void build_messages(const struct tm *t, char msg[NMSG][160])
{
    int year  = t->tm_year + 1900;
    int mon   = t->tm_mon;
    int dim   = days_in_month(year, mon);
    int sec_of_day = t->tm_hour * 3600 + t->tm_min * 60 + t->tm_sec;
    int min_of_day = sec_of_day / 60;
    int season = season_of(mon);
    int i, k, m, s, d, total;

    /* 1. День недели словами */
    sprintf(msg[0], "День недели: %s", WEEKDAY[t->tm_wday]);

    /* 2. День, месяц и год через разделитель */
    sprintf(msg[1], "Дата: %02d%c%02d%c%d",
            t->tm_mday, DATE_SEP, mon + 1, DATE_SEP, year);

    /* 3. День (цифра) и месяц (слово) */
    sprintf(msg[2], "Сегодня %d %s", t->tm_mday, MONTH_GEN[mon]);

    /* 4. «сегодня N-й день k года» */
    sprintf(msg[3], "Сегодня %d-й день %d года", t->tm_yday + 1, year);

    /* 5. «до воскресенья k дней и m часов» */
    if (t->tm_wday == 0) {
        sprintf(msg[4], "Сегодня воскресенье!");
    } else {
        total = (7 - t->tm_wday) * 86400 - sec_of_day;   /* секунд до 00:00 воскресенья */
        k = total / 86400;
        m = (total % 86400) / 3600;
        sprintf(msg[4], "До воскресенья %d %s и %d %s",
                k, plural(k, "день", "дня", "дней"),
                m, plural(m, "час", "часа", "часов"));
    }

    /* 6. «с первой пары прошло k часов m минут» */
    if (min_of_day < FIRST_PAIR) {
        sprintf(msg[5], "Первая пара ещё не началась");
    } else {
        total = min_of_day - FIRST_PAIR;
        k = total / 60;
        m = total % 60;
        sprintf(msg[5], "С первой пары прошло %d %s %d %s",
                k, plural(k, "час", "часа", "часов"),
                m, plural(m, "минута", "минуты", "минут"));
    }

    /* 7. «до Нового года осталось m месяцев и k дней» */
    m = 11 - mon;                  /* полные месяцы после текущего */
    k = dim - t->tm_mday + 1;      /* дни до начала следующего месяца */
    sprintf(msg[6], "До Нового года осталось %d %s и %d %s",
            m, plural(m, "месяц", "месяца", "месяцев"),
            k, plural(k, "день", "дня", "дней"));

    /* 8. «до конца пары m минут и s секунд» */
    strcpy(msg[7], "Сейчас не идёт пара");
    for (i = 0; i < PAIRS; i++) {
        int start = PAIR_START[i] * 60;
        int end   = start + PAIR_LEN_MIN * 60;
        if (sec_of_day >= start && sec_of_day < end) {
            total = end - sec_of_day;
            m = total / 60;
            s = total % 60;
            sprintf(msg[7], "До конца пары %d %s и %d %s",
                    m, plural(m, "минута", "минуты", "минут"),
                    s, plural(s, "секунда", "секунды", "секунд"));
            break;
        }
    }

    /* 9. «до конца месяца d дней, до конца года m месяцев» */
    d = dim - t->tm_mday;
    m = 11 - mon;
    sprintf(msg[8], "До конца месяца %d %s, до конца года %d %s",
            d, plural(d, "день", "дня", "дней"),
            m, plural(m, "месяц", "месяца", "месяцев"));

    /* 10. Месяц (римская цифра) и год (число) */
    sprintf(msg[9], "Месяц и год: %s %d", ROMAN[mon], year);

    /* 11. Время года и две последние цифры года */
    sprintf(msg[10], "Время года: %s, год: %02d", SEASON_NOM[season], year % 100);

    /* 12. «идёт k день зимы/осени» */
    if (season == 0)
        k = (mon == 11) ? t->tm_mday : 31 + day_of_year(year, mon, t->tm_mday);
    else
        k = day_of_year(year, mon, t->tm_mday)
            - day_of_year(year, SEASON_START_MON[season], 1) + 1;
    sprintf(msg[11], "Идёт %d день %s", k, SEASON_GEN[season]);
}

/* ---------- 2.3: окно из '*' ---------- */

/* Строка шириной SCREEN_W: сообщение по центру, остальное - '*' */
void make_row(char *row, const char *text)
{
    char left[SCREEN_W + 1], right[SCREEN_W + 1];
    int len = text_width(text) + 2;          /* текст и по пробелу с обеих сторон */
    int nl, nr;

    if (len > SCREEN_W)
        len = SCREEN_W;
    nl = (SCREEN_W - len) / 2;
    nr = SCREEN_W - len - nl;
    memset(left, '*', nl);
    left[nl] = '\0';
    memset(right, '*', nr);
    right[nr] = '\0';
    sprintf(row, "%s %s %s", left, text, right);
}

void put_window(char msg[NMSG][160], int n)
{
    char row[SCREEN_W * 2 + 160];
    char border[SCREEN_W + 1];
    int i;

    memset(border, '*', SCREEN_W);
    border[SCREEN_W] = '\0';

    printf("%s\n", border);
    make_row(row, "");                       /* пустая строка окна */
    printf("%s\n", row);
    for (i = 0; i < n; i++) {
        make_row(row, msg[i]);
        printf("%s\n", row);
    }
    make_row(row, "");
    printf("%s\n", row);
    printf("%s\n", border);
}

int main(void)
{
    struct tm *mytime;           /* указатель на структуру tm */
    time_t t;                    /* переменная для значения системного времени */
    char msg[NMSG][160];
    int i;

    setlocale(LC_ALL, "Russian");

    t = time(NULL);                              /* Шаг 2. системное время */
#ifdef USE_LOCALTIME
    mytime = localtime(&t);                      /* Шаг 3. время компьютера */
#else
    t += MSK_OFFSET;
    mytime = gmtime(&t);                         /* Шаг 3. московское время (UTC+3) */
#endif

    /* Задание 2.1 */
    printf("=== Задание 2.1 ===\n");
    printf("Московское время %02d:%02d:%02d \n",
           mytime->tm_hour, mytime->tm_min, mytime->tm_sec);

    /* Задание 2.2 */
    build_messages(mytime, msg);
    printf("\n=== Задание 2.2 ===\n");
    for (i = 0; i < NMSG; i++)
        printf("%2d. %s\n", i + 1, msg[i]);

    /* Задание 2.3 */
    printf("\n=== Задание 2.3 ===\n");
    put_window(msg, NMSG);

    return 0;
}
