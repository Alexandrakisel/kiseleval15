/*
 * Лабораторная работа 15. Статический многомерный массив
 * Задание 1: двумерный массив с заполнением по принципу (6 вариантов),
 *            печать таблицей, угловые элементы, поиск в строке/столбце/диагонали
 * Задание 2: массив 7x7, транспонирование, вычисления, пары соседних,
 *            координаты максимума
 * Задание 3, вариант 7: число свободных мест в вагоне поезда
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <locale.h>
#include <windows.h>

#define NMAX 10   /* максимальная размерность массива задания 1 */
#define ROWS 7    /* строки массива задания 2 */
#define COLS 7    /* столбцы массива задания 2 */
#define WAGONS 18 /* число вагонов в задании 3 */
#define SEATS  36 /* число мест в вагоне */

/* ================= ЗАДАНИЕ 1 ================= */

/* Принцип 1: элемент равен сумме индексов */
void fill_sum(int m, double a[NMAX][NMAX], int rows, int cols)
{
    int i, j;
    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            a[i][j] = i + j;
}

/* Принцип 2: буква, порядковый номер в алфавите которой равен номеру столбца */
void fill_letters(int m, double a[NMAX][NMAX], int rows, int cols)
{
    int i, j;
    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            a[i][j] = 'A' + j;   /* храним код символа, печатаем как букву */
}

/* Принцип 3: целая часть - первый индекс, дробная - второй индекс */
void fill_parts(int m, double a[NMAX][NMAX], int rows, int cols)
{
    int i, j;
    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            a[i][j] = i + j / 10.0;
}

/* Принцип 4: отношение номера строки к номеру столбца */
void fill_ratio(int m, double a[NMAX][NMAX], int rows, int cols)
{
    int i, j;
    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            a[i][j] = (double)(i + 1) / (j + 1);
}

/* Принцип 5: случайное вещественное в интервале от номера строки до номера столбца + 1 */
void fill_random_interval(int m, double a[NMAX][NMAX], int rows, int cols)
{
    int i, j;
    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
        {
            double lo = i, hi = j + 1.0;
            a[i][j] = lo + (hi - lo) * rand() / (double)RAND_MAX;
        }
}

/* Принцип 6: единицы - номер строки, тысячи - номер столбца */
void fill_digits(int m, double a[NMAX][NMAX], int rows, int cols)
{
    int i, j;
    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            a[i][j] = (j + 1) * 1000.0 + (i + 1);
}

/* Печать массива таблицей с индексами строк и столбцов */
void put_matrix(double a[NMAX][NMAX], int rows, int cols, int as_letters)
{
    int i, j;

    printf("\n      ");
    for (j = 0; j < cols; j++)
        printf("%7d", j);
    printf("\n");

    for (i = 0; i < rows; i++)
    {
        printf("%5d ", i);
        for (j = 0; j < cols; j++)
        {
            if (as_letters)
                printf("%7c", (char)a[i][j]);
            else
                printf("%7.2f", a[i][j]);
        }
        printf("\n");
    }
}

/* Печать элементов по углам и граничным позициям (пункт 3) */
void print_corners(double a[NMAX][NMAX], int rows, int cols, int as_letters)
{
    printf("\n--- Пункт 3: элементы по позициям ---\n");
    if (as_letters)
    {
        printf("1) Правый верхний угол  a[0][%d]      = %c\n", cols - 1, (char)a[0][cols - 1]);
        printf("2) Левый нижний угол    a[%d][0]      = %c\n", rows - 1, (char)a[rows - 1][0]);
        printf("3) Правый нижний угол   a[%d][%d]      = %c\n", rows - 1, cols - 1, (char)a[rows - 1][cols - 1]);
        printf("4) Левый верхний угол   a[0][0]       = %c\n", (char)a[0][0]);
        printf("5) Вторая строка        a[1][0]       = %c\n", (char)a[1][0]);
        printf("6) Предпоследний столбец a[0][%d]     = %c\n", cols - 2, (char)a[0][cols - 2]);
    }
    else
    {
        printf("1) Правый верхний угол  a[0][%d]      = %.2f\n", cols - 1, a[0][cols - 1]);
        printf("2) Левый нижний угол    a[%d][0]      = %.2f\n", rows - 1, a[rows - 1][0]);
        printf("3) Правый нижний угол   a[%d][%d]      = %.2f\n", rows - 1, cols - 1, a[rows - 1][cols - 1]);
        printf("4) Левый верхний угол   a[0][0]       = %.2f\n", a[0][0]);
        printf("5) Вторая строка        a[1][0]       = %.2f\n", a[1][0]);
        printf("6) Предпоследний столбец a[0][%d]     = %.2f\n", cols - 2, a[0][cols - 2]);
    }
}

/* Поиск: минимальный в строке, максимальный в столбце, значение на диагонали */
void search_matrix(double a[NMAX][NMAX], int rows, int cols)
{
    int i, j, row, col;
    int imin;
    int found = 0;
    double value;

    printf("\n--- Пункт 4: поиск ---\n");

    printf("а) Минимальный элемент в заданной строке\n");
    printf("Введите номер строки (0..%d): ", rows - 1);
    scanf("%d", &row);
    if (row < 0 || row >= rows)
    {
        printf("Неверный номер строки\n");
    }
    else
    {
        imin = 0;
        for (j = 1; j < cols; j++)
            if (a[row][j] < a[row][imin])
                imin = j;
        printf("Минимум в строке %d: a[%d][%d] = %.2f\n", row, row, imin, a[row][imin]);
    }

    printf("б) Максимальный элемент в указанном столбце\n");
    printf("Введите номер столбца (0..%d): ", cols - 1);
    scanf("%d", &col);
    if (col < 0 || col >= cols)
    {
        printf("Неверный номер столбца\n");
    }
    else
    {
        imin = 0;
        for (i = 1; i < rows; i++)
            if (a[i][col] > a[imin][col])
                imin = i;
        printf("Максимум в столбце %d: a[%d][%d] = %.2f\n", col, imin, col, a[imin][col]);
    }

    printf("в) Поиск заданного значения на диагонали\n");
    printf("Введите значение: ");
    scanf("%lf", &value);
    found = 0;
    for (i = 0; i < rows && i < cols; i++)
        if (a[i][i] == value)
        {
            printf("Значение %.2f найдено на диагонали: a[%d][%d]\n", value, i, i);
            found = 1;
        }
    if (!found)
        printf("Значение %.2f на главной диагонали не найдено\n", value);
}

void z1(void)
{
    double a[NMAX][NMAX];
    int rows, cols, m;
    int as_letters = 0;

    printf("\n--- Задание 1 ---\n");
    printf("Введите количество строк (1..%d): ", NMAX);
    if (scanf("%d", &rows) != 1 || rows < 1 || rows > NMAX)
    {
        printf("Неверный размер\n");
        return;
    }
    printf("Введите количество столбцов (1..%d): ", NMAX);
    if (scanf("%d", &cols) != 1 || cols < 1 || cols > NMAX)
    {
        printf("Неверный размер\n");
        return;
    }

    printf("Принцип заполнения:\n");
    printf("1) сумма индексов элемента\n");
    printf("2) буква по номеру столбца\n");
    printf("3) целая часть - первый индекс, дробная - второй\n");
    printf("4) отношение номера строки к номеру столбца\n");
    printf("5) случайное вещественное от номера строки до номера столбца + 1\n");
    printf("6) единицы - номер строки, тысячи - номер столбца\n");
    printf("Ваш выбор: ");
    scanf("%d", &m);

    switch (m)
    {
        case 1: fill_sum(m, a, rows, cols); break;
        case 2: fill_letters(m, a, rows, cols); as_letters = 1; break;
        case 3: fill_parts(m, a, rows, cols); break;
        case 4: fill_ratio(m, a, rows, cols); break;
        case 5: fill_random_interval(m, a, rows, cols); break;
        case 6: fill_digits(m, a, rows, cols); break;
        default:
            printf("Нет такого принципа\n");
            return;
    }

    put_matrix(a, rows, cols, as_letters);
    print_corners(a, rows, cols, as_letters);
    search_matrix(a, rows, cols);
}

/* ================= ЗАДАНИЕ 2 ================= */

/* Заполнение массива 7x7 случайными целыми от -10 до 10 */
void fill_random7(int a[ROWS][COLS])
{
    int i, j;
    for (i = 0; i < ROWS; i++)
        for (j = 0; j < COLS; j++)
            a[i][j] = rand() % 21 - 10;
}

/* Печать целочисленного массива таблицей с индексами */
void put_int_matrix(int a[ROWS][COLS])
{
    int i, j;

    printf("\n      ");
    for (j = 0; j < COLS; j++)
        printf("%5d", j);
    printf("\n");

    for (i = 0; i < ROWS; i++)
    {
        printf("%5d ", i);
        for (j = 0; j < COLS; j++)
            printf("%5d", a[i][j]);
        printf("\n");
    }
}

/* Транспонирование: строки становятся столбцами */
void transpose(int a[ROWS][COLS], int t[COLS][ROWS])
{
    int i, j;
    for (i = 0; i < ROWS; i++)
        for (j = 0; j < COLS; j++)
            t[j][i] = a[i][j];
}

/* Пункт 2.2: вычисления по строкам и столбцам */
void calc_task2(int a[ROWS][COLS])
{
    int i, j;
    int sum, cnt;
    double avg;

    printf("\n--- Пункт 2.2 ---\n");

    sum = 0;
    for (i = 0; i < ROWS; i++)
        if (a[i][1] > 10)
            sum += a[i][1];
    printf("Сумма элементов 2-го столбца, больших 10: %d\n", sum);

    sum = 0;
    for (j = 0; j < COLS; j++)
        if (a[2][j] <= 25)
            sum += a[2][j];
    printf("Сумма элементов 3-й строки, не превышающих 25: %d\n", sum);

    cnt = 0;
    for (j = 0; j < COLS; j++)
        if (a[0][j] != 0)
            cnt++;
    printf("Количество ненулевых элементов 1-й строки: %d\n", cnt);

    cnt = 0;
    for (i = 0; i < ROWS; i++)
        if (a[i][1] < -5)
            cnt++;
    printf("Количество элементов 2-го столбца, меньших -5: %d\n", cnt);

    sum = 0;
    cnt = 0;
    for (i = 0; i < ROWS; i++)
        if (a[i][2] % 2 == 0)
        {
            sum += a[i][2];
            cnt++;
        }
    if (cnt > 0)
        printf("Среднее арифметическое четных элементов 3-го столбца: %.4f\n",
               (double)sum / cnt);
    else
        printf("Четных элементов в 3-м столбце нет\n");

    sum = 0;
    cnt = 0;
    for (j = 0; j < COLS; j++)
        if (a[3][j] % 3 == 0)
        {
            sum += a[3][j];
            cnt++;
        }
    if (cnt > 0)
        printf("Среднее арифметическое элементов 4-й строки, кратных трем: %.4f\n",
               (double)sum / cnt);
    else
        printf("Элементов, кратных трем, в 4-й строке нет\n");

    sum = 0;
    for (j = 0; j < COLS; j++)
        if (a[4][j] < 0)
            sum += a[4][j];
    printf("Сумма отрицательных элементов 5-й строки: %d\n", sum);
}

/* Пункт 2.3: подсчет пар одинаковых соседних элементов */
void count_pairs(int a[ROWS][COLS])
{
    int i, j;
    int in_row = 0, in_col = 0, both = 0;

    for (i = 0; i < ROWS; i++)
        for (j = 0; j < COLS - 1; j++)
            if (a[i][j] == a[i][j + 1])
                in_row++;

    for (j = 0; j < COLS; j++)
        for (i = 0; i < ROWS - 1; i++)
            if (a[i][j] == a[i + 1][j])
                in_col++;

    both = in_row + in_col;

    printf("\n--- Пункт 2.3: пары одинаковых соседних элементов ---\n");
    printf("В одной строке:  %d\n", in_row);
    printf("В одном столбце: %d\n", in_col);
    printf("Всего (строка + столбец): %d\n", both);
}

/* Пункт 2.4: координаты максимального элемента (самый нижний из максимальных) */
void find_max_coords(int a[ROWS][COLS])
{
    int i, j;
    int imax = 0, jmax = 0;

    for (i = 0; i < ROWS; i++)
        for (j = 0; j < COLS; j++)
            if (a[i][j] >= a[imax][jmax])
            {
                imax = i;
                jmax = j;
            }

    printf("\n--- Пункт 2.4 ---\n");
    printf("Максимальный элемент %d в координатах a[%d][%d]\n",
           a[imax][jmax], imax, jmax);
    if (imax != ROWS - 1)
        printf("(при повторах максимума в столбце взят самый нижний)\n");
}

void z2(void)
{
    int a[ROWS][COLS];
    int t[COLS][ROWS];

    printf("\n--- Задание 2 ---\n");

    fill_random7(a);
    printf("Исходный массив 7x7:\n");
    put_int_matrix(a);

    transpose(a, t);
    printf("Транспонированный массив:\n");
    put_int_matrix(t);

    calc_task2(a);
    count_pairs(a);
    find_max_coords(a);
}

/* ================= ЗАДАНИЕ 3, вариант 7 ================= */

/* Заполнение массива проданных билетов: 1 - продан, 0 - свободен */
void fill_tickets(int tickets[WAGONS][SEATS])
{
    int i, j;
    for (i = 0; i < WAGONS; i++)
        for (j = 0; j < SEATS; j++)
            tickets[i][j] = rand() % 2;
}

/* Подсчет свободных мест в заданном вагоне */
int free_seats(int tickets[WAGONS][SEATS], int wagon)
{
    int j, cnt = 0;

    for (j = 0; j < SEATS; j++)
        if (tickets[wagon][j] == 0)
            cnt++;
    return cnt;
}

void z3(void)
{
    int tickets[WAGONS][SEATS];
    int wagon, i;

    printf("\n--- Задание 3, вариант 7: свободные места в поезде ---\n");

    fill_tickets(tickets);
    printf("Карта проданных билетов (1 - продан, 0 - свободен):\n\n");

    printf("вагон ");
    for (i = 1; i <= SEATS; i++)
        printf("%3d", i);
    printf("\n");

    for (i = 0; i < WAGONS; i++)
    {
        int j;
        printf("%5d ", i + 1);
        for (j = 0; j < SEATS; j++)
            printf("%3d", tickets[i][j]);
        printf("\n");
    }

    printf("Введите номер вагона (1..%d): ", WAGONS);
    scanf("%d", &wagon);
    if (wagon < 1 || wagon > WAGONS)
    {
        printf("Неверный номер вагона\n");
        return;
    }

    printf("Свободных мест в вагоне %d: %d из %d\n", wagon, free_seats(tickets, wagon - 1), SEATS);
}

int main()
{
    int k = 0;
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, "Russian");
    while (k != 4)
    {
        printf("\n1 - Задание 1 (двумерный массив, 6 принципов заполнения)\n");
        printf("2 - Задание 2 (массив 7x7, транспонирование, вычисления)\n");
        printf("3 - Задание 3 вар.7 (свободные места в вагоне поезда)\n");
        printf("4 - Выход\n");
        printf("Ваш выбор: ");
        if (scanf("%d", &k) != 1)
            break;

        switch (k)
        {
            case 1: z1(); break;
            case 2: z2(); break;
            case 3: z3(); break;
            case 4: printf("Выход\n"); break;
            default: printf("Нет такого пункта\n");
        }
    }
    return 0;
}
