#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <locale.h>

#define MAXN 100

int main() {
    setlocale(LC_CTYPE, "RUS");

    int n, m, i, j, variant;

    printf("Введите количество строк n: ");
    scanf("%d", &n);
    printf("Введите количество столбцов m: ");
    scanf("%d", &m);

    if (n < 1 || n > MAXN || m < 1 || m > MAXN) {
        printf("Некорректная размерность!\n");
        return 1;
    }

    printf("Выберите принцип заполнения (1-6): ");
    scanf("%d", &variant);

    double a[MAXN][MAXN];
    srand(time(0));

    // заполнение массива
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            switch (variant) {
            case 1: a[i][j] = i + j; break; // сумма индексов
            case 2: a[i][j] = 'A' + j; break; // буква по номеру столбца
            case 3: a[i][j] = i + j / 10.0; break; // целая, дробная
            case 4: a[i][j] = (double)(i + 1) / (j + 1); break;// отношение строки к столбцу
            case 5: a[i][j] = i + (j + 1 - i) * rand() / RAND_MAX; break; // случайное
            case 6: a[i][j] = j * 1000 + i; break; // тысячи, единицы
            }
        }
    }

    // вывод таблицы с индексами
    printf("\n     ");
    for (j = 0; j < m; j++) printf("%8d", j);
    printf("\n");

    for (i = 0; i < n; i++) {
        printf("%4d ", i);
        for (j = 0; j < m; j++) {
            if (variant == 2)
                printf("%8c", (char)a[i][j]);
            else
                printf("%8.2f", a[i][j]);
        }
        printf("\n");
    }

    // угловые элементы
    printf("\nПравый верхний  [0][%d] = %.2f\n", m - 1, a[0][m - 1]);
    printf("Левый нижний    [%d][0] = %.2f\n", n - 1, a[n - 1][0]);
    printf("Правый нижний   [%d][%d] = %.2f\n", n - 1, m - 1, a[n - 1][m - 1]);
    printf("Левый верхний   [0][0] = %.2f\n", a[0][0]);

    if (n >= 2) printf("Вторая строка   [1][0] = %.2f\n", a[1][0]);
    if (m >= 2) printf("Предпоследний столбец [0][%d] = %.2f\n", m - 2, a[0][m - 2]);

    // минимальный
    int row;
    printf("\nНомер строки для минимума: ");
    scanf("%d", &row);
    if (row >= 0 && row < n) {
        double mn = a[row][0];
        int mnj = 0;
        for (j = 1; j < m; j++)
            if (a[row][j] < mn) { mn = a[row][j]; mnj = j; }
        printf("Минимум: a[%d][%d] = %.2f\n", row, mnj, mn);
    }
    else printf("Неверная строка!\n");

    // максимальный
    int col;
    printf("Номер столбца для максимума: ");
    scanf("%d", &col);
    if (col >= 0 && col < m) {
        double mx = a[0][col];
        int mxi = 0;
        for (i = 1; i < n; i++)
            if (a[i][col] > mx) { mx = a[i][col]; mxi = i; }
        printf("Максимум: a[%d][%d] = %.2f\n", mxi, col, mx);
    }
    else printf("Неверный столбец!\n");

    // значение на главной диаганали
    double target;
    printf("Значение для поиска на диагонали: ");
    scanf("%lf", &target);
    int found = 0, d = n < m ? n : m;
    for (i = 0; i < d; i++)
        if (fabs(a[i][i] - target) < 1e-9) {
            printf("Найдено: a[%d][%d] = %.2f\n", i, i, a[i][i]);
            found = 1;
        }
    if (!found) printf("Не найдено.\n");

    return 0;
}
