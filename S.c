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



#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

double calculate(double x);
int t4();

int main() {
    setlocale(LC_CTYPE, "RUS");
    t4();

    return 0;
}

int t4() {
    double x, a, b, f, h;
    a = -1.0;
    b = 2.0;
    h = 0.2;

    char fname[20] = "number.txt";
    FILE* out;

    puts("Создание файла");
    if ((out = fopen(fname, "wt")) == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }

    puts("\n   x          y");
    puts("-----------------------");

    for (x = a; x <= b + (h / 2.0); x += h) {
        f = calculate(x);
        printf("%6.2lf %10.4lf\n", x, f);
        fprintf(out, "%.2lf\n", f); // если нужны и x, и y: fprintf(out, "%6.2lf %10.4lf\n", x, f);
    }

    fclose(out);
    puts("\nДанные записаны в number.txt");
    return 1;
}

double calculate(double x) {
    return x * x + 3 * x - 1;
}


double step = (size > 1) ? (B - A) / (size - 1) : 0.0;

    for (int i = 0; i < size; i++) {
        double x = A + i * step;
        ptr_array[i] = calculate(x);
    }
    return ptr_array;
int put_elements(double* ptr_array, int size) {
    if (size <= 0) {
        printf("Массив пуст.\n");
        return 0;
    }
    for (int i = 0; i < size; i++) {
        printf("[%d] -> %.2lf\n", i, ptr_array[i]);
    }
    return size;
}

интервале индексов [K, M]
double findMaxInRange(const double* arr, int size, int K, int M) {
    if (K > M) {
        int temp = K;
        K = M;
        M = temp;
    }
    if (K < 0 || M >= size) {
        printf("Ошибка: индексы выходят за границы массива.\n");
        return 0.0;
    }

    double maxVal = arr[K];
    for (int i = K + 1; i <= M; i++) {
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }
    return maxVal;
}
