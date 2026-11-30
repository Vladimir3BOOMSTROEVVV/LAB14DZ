#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <string.h>

void task1();
void task2();

int main() {
    setlocale(LC_CTYPE, "RUS");
    printf("=== Задание 1 ===\n");
    task1();
    printf("\n=== Задание 2 ===\n");
    task2();
    return 0;
}
void task1() {
    char fname[50] = "number.txt";
    FILE* in;
    double a, sum = 0.0;
    int n = 0;
    if ((in = fopen(fname, "rt")) == NULL) {
        printf("Ошибка открытия файла %s\n", fname);
        return;
    }
    while (fscanf(in, "%lf", &a) == 1) {
        sum += a;
        n++;
    }
    fclose(in);
    if (n > 0) {
        printf("Прочитано чисел: %d\n", n);
        printf("Сумма: %.2lf\n", sum);
        printf("Среднее арифметическое: %.2lf\n", sum / n);
    }
    else {
        printf("Файл пуст или не содержит чисел.\n");
    }
}
void task2() {
    char fname[100];
    char out_fname[150];
    char add[] = "zero2";
    FILE* in;
    FILE* out;
    double a;
    int count = 0;
    printf("Введите имя файла (например, number.txt): ");
    scanf("%99s", fname);
    if ((in = fopen(fname, "rt")) == NULL) {
        printf("Ошибка открытия файла %s\n", fname);
        return;
    }
    int i = 0, j = 0, k = 0;
    while (fname[i] != '.' && fname[i] != '\0') {
        out_fname[j] = fname[i];
        i++;
        j++;
    }
    while (add[k] != '\0') {
        out_fname[j] = add[k];
        j++;
        k++;
    }
    while (fname[i] != '\0') {
        out_fname[j] = fname[i];
        i++;
        j++;
    }
    out_fname[j] = '\0'; 
    if ((out = fopen(out_fname, "wt")) == NULL) {
        printf("Ошибка создания файла %s\n", out_fname);
        fclose(in);
        return;
    }
    while (fscanf(in, "%lf", &a) == 1) {
        count++;
        if (count % 2 == 0) {
            a = 0.0;
        }
        fprintf(out, "%.2lf\n", a);
    }
    fclose(in);
    fclose(out);
    printf("Готово! Результат записан в файл: %s\n", out_fname);
}
