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

Вот полностью собранный `Source.c`, где шаг 4 (`full_elements`) уже переделан под `calculate(x)` на промежутке `[A; B]` (`A = 0`, `B = 2`), без ошибок и предупреждений Visual Studio — можно копировать целиком:

```c
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#define A 0.0
#define B 2.0
#define MAX_LEN 256

// Очистка буфера ввода (нужна перед fgets после scanf)
void clear_input_buffer(void);

// --- Задание 1 (шаги 4–6) ---
double calculate(double x);
double* full_elements(double* ptr_array, int size);
double* calc_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);

// --- Шаг 8: ДЗ 14 ---
double findMaxInRange(const double* arr, int size, int K, int M);

// --- Шаг 9: ДЗ 13 ---
int countShortWords(const char* str);

// --- Задание 2 (вариант 2) ---
int delete_k(double* ptr_arr, int size, int k);
int delete_each_k(double** ptr_arr, int size, int k);
int insert_at(double* ptr_arr, int size, int pos, double value);
int insert_after_each_k(double** ptr_arr, int size, int k, double value);

int main(void) {
    setlocale(LC_CTYPE, "RUS");

    // ================= ЗАДАНИЕ 1 =================
    double* ptr_array = NULL; // шаг 1
    int size;

    // шаг 2: ввод размера массива
    printf("Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        printf("Ошибка: некорректный размер массива.\n");
        return -1;
    }

    // шаг 3: выделение памяти
    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    // шаг 4: заполнение массива значениями функции calculate(x) на [A, B]
    full_elements(ptr_array, size);

    // шаг 5: преобразование (лаб. 13, вариант 2) в НОВЫЙ массив
    double* calc_array = calc_elements(ptr_array, size);
    if (calc_array == NULL) {
        puts("error");
        free(ptr_array);
        return -1;
    }

    // шаг 6: вывод исходного и преобразованного массивов
    printf("\nИсходный массив (f(x) = x^2 + 3x - 1 на [%.1lf; %.1lf]):\n", A, B);
    put_elements(ptr_array, size);

    printf("\nПреобразованный массив (каждый второй элемент увеличен на 1):\n");
    put_elements(calc_array, size);

    // шаг 8: функция из ДЗ 14 (максимум в интервале [K, M])
    printf("\n--- ДЗ 14: максимум в интервале [K, M] ---\n");
    int K, M;
    printf("Введите индекс K (от 0 до %d): ", size - 1);
    if (scanf("%d", &K) != 1) {
        printf("Ошибка ввода K.\n");
        clear_input_buffer();
    }
    else {
        printf("Введите индекс M (от 0 до %d): ", size - 1);
        if (scanf("%d", &M) != 1) {
            printf("Ошибка ввода M.\n");
            clear_input_buffer();
        }
        else if (K < 0 || K >= size || M < 0 || M >= size) {
            printf("Ошибка: индексы выходят за границы [0, %d].\n", size - 1);
        }
        else {
            double maxRes = findMaxInRange(ptr_array, size, K, M);
            printf("Максимальное значение в интервале [%d, %d] = %.2lf\n", K, M, maxRes);
        }
    }

    // шаг 9: функция из ДЗ 13 (подсчет слов длиной <= 3 букв)
    printf("\n--- ДЗ 13: подсчет слов длиной <= 3 букв ---\n");
    clear_input_buffer();
    char str[MAX_LEN];
    printf("Введите предложение: ");
    if (fgets(str, sizeof(str), stdin) != NULL) {
        size_t len = strlen(str);
        if (len > 0 && str[len - 1] == '\n') {
            str[len - 1] = '\0';
        }
        int shortWords = countShortWords(str);
        printf("Количество слов длиной не более 3 букв: %d\n", shortWords);
    }

    // ================= ЗАДАНИЕ 2 (вариант 2) =================
    // 2.1: Удаление каждого k-го элемента
    printf("\n--- Задание 2.1: удаление каждого k-го элемента ---\n");
    int k_del;
    printf("Введите k (удалить каждый k-й элемент, k >= 1): ");
    if (scanf("%d", &k_del) == 1 && k_del >= 1) {
        size = delete_each_k(&ptr_array, size, k_del);
        printf("Массив после удаления каждого %d-го элемента:\n", k_del);
        put_elements(ptr_array, size);
    }
    else {
        printf("Некорректное значение k.\n");
        clear_input_buffer();
    }

    // 2.2: Вставка -999 после каждого k-го элемента
    printf("\n--- Задание 2.2: вставка -999 после каждого k-го элемента ---\n");
    if (size > 0) {
        int k_ins;
        printf("Введите k (вставить -999 после каждого k-го элемента, k >= 1): ");
        if (scanf("%d", &k_ins) == 1 && k_ins >= 1) {
            size = insert_after_each_k(&ptr_array, size, k_ins, -999.0);
            printf("Массив после вставки -999 после каждого %d-го элемента:\n", k_ins);
            put_elements(ptr_array, size);
        }
        else {
            printf("Некорректное значение k.\n");
        }
    }
    else {
        printf("Массив пуст, вставка невозможна.\n");
    }

    // шаг 10: освобождение памяти
    free(ptr_array);
    free(calc_array);

    return 0;
}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// Вычисление значения функции f(x) = x^2 + 3x - 1
double calculate(double x) {
    return x * x + 3.0 * x - 1.0;
}

// Шаг 4: заполнение массива значениями calculate(x) на [A, B]
double* full_elements(double* ptr_array, int size) {
    double step = (size > 1) ? (B - A) / (size - 1) : 0.0;

    for (int i = 0; i < size; i++) {
        double x = A + i * step;
        ptr_array[i] = calculate(x);
    }
    return ptr_array;
}

// Шаг 5: преобразование (лаб. 13, вар. 2) — +1.0 к каждому второму элементу
double* calc_elements(double* ptr_array, int size) {
    double* new_arr = (double*)malloc(size * sizeof(double));
    if (new_arr == NULL) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        if (i % 2 == 0) {
            new_arr[i] = ptr_array[i];
        }
        else {
            new_arr[i] = ptr_array[i] + 1.0;
        }
    }
    return new_arr;
}

// Шаг 6: печать элементов массива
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

// Шаг 8 (ДЗ 14): поиск максимума в интервале индексов [K, M]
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

// Шаг 9 (ДЗ 13): подсчет слов длиной не более 3 букв
int countShortWords(const char* str) {
    int count = 0;
    int word_len = 0;

    for (int i = 0; ; i++) {
        unsigned char ch = (unsigned char)str[i];
        if (isalpha(ch)) {
            word_len++;
        }
        else {
            if (word_len > 0 && word_len <= 3) {
                count++;
            }
            word_len = 0;
            if (ch == '\0') {
                break;
            }
        }
    }
    return count;
}

// Базовая функция удаления элемента по индексу k (из методички)
int delete_k(double* ptr_arr, int size, int k) {
    int n = size - 1;
    for (int i = k; i < (size - 1); i++) {
        ptr_arr[i] = ptr_arr[i + 1];
    }
    return n;
}

// Задание 2.1 (вариант 2): удаление каждого k-го элемента
int delete_each_k(double** ptr_arr, int size, int k) {
    if (k <= 0 || size <= 0) {
        return size;
    }
    int last = (size / k) * k - 1;
    for (int idx = last; idx >= k - 1; idx -= k) {
        size = delete_k(*ptr_arr, size, idx);
    }
    if (size > 0) {
        double* tmp = (double*)realloc(*ptr_arr, size * sizeof(double));
        if (tmp != NULL) {
            *ptr_arr = tmp;
        }
    }
    return size;
}

// Вставка элемента value в позицию pos (память уже расширена)
int insert_at(double* ptr_arr, int size, int pos, double value) {
    for (int i = size; i > pos; i--) {
        ptr_arr[i] = ptr_arr[i - 1];
    }
    ptr_arr[pos] = value;
    return size + 1;
}

// Задание 2.2 (вариант 2): вставка value (-999) после каждого k-го элемента
int insert_after_each_k(double** ptr_arr, int size, int k, double value) {
    if (k <= 0 || size <= 0) {
        return size;
    }
    int count = size / k;
    if (count == 0) {
        return size;
    }

    int new_size = size + count;
    double* tmp = (double*)realloc(*ptr_arr, new_size * sizeof(double));
    if (tmp == NULL) {
        printf("Ошибка выделения памяти при вставке.\n");
        return size;
    }
    *ptr_arr = tmp;

    for (int pos = count * k; pos >= k; pos -= k) {
        size = insert_at(*ptr_arr, size, pos, value);
    }
    return size;
}
```

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>
#include <stdlib.h>
#define A 0.0
#define B 2.0
#define MAX_LEN 256


double calculate(double x);
double* full_elements(double* ptr_array, int size);
double* calc_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);
double findMaxInRange(const double* arr, int size, int K, int M);

int main(void) {
    setlocale(LC_CTYPE, "RUS");
    system("chcp 1251");
    double* ptr_array = NULL;
    int size;

    printf("Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        printf("Ошибка: некорректный размер массива.\n");
        return -1;
    }

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    full_elements(ptr_array, size);
    double* calc_array = calc_elements(ptr_array, size);
    if (calc_array == NULL) {
        puts("error");
        free(ptr_array);
        return -1;
    }

    printf("\nИсходный массив (f(x) = x^2 + 3x - 1 на [%.1lf; %.1lf]):\n", A, B);
    put_elements(ptr_array, size);
    printf("\nПреобразованный массив (каждый второй элемент увеличен на 1):\n");
    put_elements(calc_array, size);

    printf("\nДЗ13 подсчет слов длиной <= 3 букв\n");
    clear_input_buffer();
    char str[MAX_LEN];
    printf("Введите предложение: ");
    if (fgets(str, sizeof(str), stdin) == NULL) {
        int len = strlen(str);
        if (len > 0 && str[len - 1] == '\n') {
            str[len - 1] = '\0';
        }
        int shortWords = countShortWords(str);
        printf("Количество слов длиной не более 3 букв: %d\n", shortWords);
    }

}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}


double calculate(double x) {
    return x * x + 3.0 * x - 1.0;
}

double* full_elements(double* ptr_array, int size) {
    double step = (size > 1) ? (B - A) / (size - 1) : 0.0;

    for (int i = 0; i < size; i++) {
        double x = A + i * step;
        ptr_array[i] = calculate(x);
    }
    return ptr_array;
}

double* calc_elements(double* ptr_array, int size) {
    double* new_arr = (double*)malloc(size * sizeof(double));
    if (new_arr == NULL) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        if (i % 2 == 0) {
            new_arr[i] = ptr_array[i];
        }
        else {
            new_arr[i] = ptr_array[i] + 1.0;
        }
    }
    return new_arr;
}

int put_elements(double* ptr_array, int size) {
    if (size <= 0) {
        printf("Массив пуст.\n");
        return 0;
    }
    for (int i = 0; i < size; i++) {
        printf("[%d] -> %.2lf\n", i+1, ptr_array[i]);
    }
    return size;
}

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

int countShortWords(const char* str) {
    int count = 0;
    int word_len = 0;
    for (int i = 0; ; i++) {
        unsigned char ch = (unsigned char)str[i];
        if (isalpha(ch)) {
            word_len++;
        }
        else {
            if (word_len > 0 && word_len <= 3) {
                count++;
            }
            word_len = 0;
            if (ch == '\0') {
                break;
            }
        }
    }
    return count;
}



#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>
#include <stdlib.h>
#define A 0.0
#define B 2.0
#define MAX_LEN 256

void clear_input_buffer(void);
double calculate(double x);
double* full_elements(double* ptr_array, int size);
double* calc_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);
double findMaxInRange(const double* arr, int size, int K, int M);
double sredarif(const char* str);

int main(void) {
    setlocale(LC_CTYPE, "RUS");
    system("chcp 1251");
    double* ptr_array;
    int size;

    printf("Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        printf("Ошибка: некорректный размер массива.\n");
        return -1;
    }

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    full_elements(ptr_array, size);
    double* calc_array = calc_elements(ptr_array, size);
    if (calc_array == NULL) {
        puts("error");
        free(ptr_array);
        return -1;
    }

    printf("\nИсходный массив (f(x) = x^2 + 3x - 1 на [%.1lf; %.1lf]):\n", A, B);
    put_elements(ptr_array, size);
    printf("\nПреобразованный массив (каждый второй элемент увеличен на 1):\n");
    put_elements(calc_array, size);

    
}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}


double calculate(double x) {
    return x * x + 3.0 * x - 1.0;
}

double* full_elements(double* ptr_array, int size) {
    double step = (size > 1) ? (B - A) / (size - 1) : 0.0;

    for (int i = 0; i < size; i++) {
        double x = A + i * step;
        ptr_array[i] = calculate(x);
    }
    return ptr_array;
}

double* calc_elements(double* ptr_array, int size) {
    double* new_arr = (double*)malloc(size * sizeof(double));
    if (new_arr == NULL) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        if (i % 2 == 0) {
            new_arr[i] = ptr_array[i];
        }
        else {
            new_arr[i] = ptr_array[i] + 1.0;
        }
    }
    return new_arr;
}

int put_elements(double* ptr_array, int size) {
    if (size <= 0) {
        printf("Массив пуст.\n");
        return 0;
    }
    for (int i = 0; i < size; i++) {
        printf("[%d] -> %.2lf\n", i+1, ptr_array[i]);
    }
    return size;
}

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

double sredarif(const char* str) {
    
}
