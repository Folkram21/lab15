#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define N 7

void print(int a[N][N]);
void transpose(int a[N][N], int t[N][N]);

int main() {
    setlocale(LC_CTYPE, "RUS");

    int a[N][N], t[N][N];
    srand(time(0));

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            a[i][j] = rand() % 21 - 10;

    transpose(a, t);

    printf("Исходный:\n"); print(a);
    printf("\nТранспонированный:\n"); print(t);

    // 2.2
    int s1 = 0, s2 = 0, k1 = 0, k2 = 0;
    double s3 = 0; int c3 = 0, s4 = 0, c4 = 0, s5 = 0;

    for (int i = 0; i < N; i++) {
        if (a[i][1] > 10) s1 += a[i][1];
        if (a[i][1] < -5) k2++;
    }
    for (int j = 0; j < N; j++) {
        if (a[2][j] <= 25) s2 += a[2][j];
        if (a[0][j] != 0) k1++;
        if (a[j][2] % 2 == 0) { s3 += a[j][2]; c3++; }
    }
    for (int j = 0; j < N; j++) {
        if (a[3][j] % 3 == 0) { s4 += a[3][j]; c4++; }
        if (a[4][j] < 0) s5 += a[4][j];
    }

    printf("\nСумма 2-го столбца >10: %d\n", s1);
    printf("Сумма 3-й строки <=25: %d\n", s2);
    printf("Ненулевых в 1-й строке: %d\n", k1);
    printf("Во 2-м столбце < -5: %d\n", k2);
    printf("Среднее чётных 3-го столбца: %.2f\n", c3 ? s3 / c3 : 0);
    printf("Среднее кратных 3 в 4-й строке: %.2f\n", c4 ? (double)s4 / c4 : 0);
    printf("Сумма отрицательных 5-й строки: %d\n", s5);

    // 2.3
    int pairsRow = 0, pairsCol = 0, pairsBoth = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N - 1; j++) {
            if (a[i][j] == a[i][j + 1]) pairsRow++;
            if (a[j][i] == a[j + 1][i]) pairsCol++;
            if (a[i][j] == a[i][j + 1] && a[j][i] == a[j + 1][i]) pairsBoth++;
        }
    printf("\nПар по строкам: %d\nПар по столбцам: %d\nПар по строкам и столбцам: %d\n",
        pairsRow, pairsCol, pairsBoth);

    // 2.4
    int mx = a[0][0], mi = 0, mj = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (a[i][j] >= mx) { mx = a[i][j]; mi = i; mj = j; }
    printf("\nМаксимум %d в [%d][%d] (самый нижний)\n", mx, mi, mj);

    return 0;
}

// функции 
void print(int a[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf("%4d", a[i][j]);
        printf("\n");
    }
}

void transpose(int a[N][N], int t[N][N]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            t[j][i] = a[i][j];
}
