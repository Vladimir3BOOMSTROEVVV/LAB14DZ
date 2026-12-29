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


омощь с Лабораторной по C
Conversation Log
между первым и 2 заданием еще одно появилось 
Задание 2. Разработайте дополнительные собственные функции обработки массива.
2.1. Добавьте функцию вычисления суммы элементов массива от индекса begin до индекса end включительно:

double sum_elements(double *ptr_array, int begin, int end);
Выведите вычисленное этой функцией значение в функции main().

2.2 Добавьте функцию поиска элемента равного a:

int find_element(double *ptr_array, int n, double element);
возвращающую индекс найденного элемента или -1, если такого элемента нет.

Организуйте обращение к этим функциям из функции main() для вывода результата.

2.3 Реализуйте в виде отдельной функции <type> function (double *ptr_array, int n, ...) один из следующих вариантов обработки созданного массива:

Определение индекса минимального элемента.


Добавил все три функции прямо между Заданием 1 и блоком удаления/вставки и обновил весь проект:

Что добавлено

double sum_elements(double* ptr_array, int begin, int end) (п. 2.1)
Считает сумму элементов от begin до end включительно (если ввести begin > end, меняет их местами).

int find_element(double* ptr_array, int n, double element) (п. 2.2)
Ищет элемент element в массиве через сравнение fabs(ptr_array[i] - element) < 1e-6 (чтобы дробные числа double вроде 0.75 находились без сбоев из-за погрешности округления). Возвращает индекс или -1.
(При вводе дробного числа в консоли используй точку, например 0.75.)

int find_min_index(double* ptr_array, int n) (п. 2.3)
Проходит по массиву и возвращает индекс минимального элемента (или -1, если массив пуст).

Какие файлы обновлены
arrays.h — добавлены прототипы и Doxygen-заметки (@param, @return).
arrays.c — добавлена реализация функций (и #include <math.h> для fabs).
main.c — добавлен ввод и вывод результатов всех трёх функций сразу после ДЗ 13 и перед удалением/вставкой.
test_arrays.c — добавлены тесты для новых функций и для удаления/вставки.
README.md и Makefile — обновлены описание функций и сборка.
Проверка
Решение lab-arrays.slnx собралось в MSBuild без ошибок и предупреждений.
Все 10 тестов из test_arrays.c успешно пройдены (All tests passed!).
напиши сюда в чат что добавить в файлы с кодом я не за компьютером сейчас

Вот точные фрагменты, которые нужно добавить в файлы с кодом (я уже записал их у тебя на ПК, здесь — чтобы можно было посмотреть с телефона или перенести вручную).

1. В src/arrays.h

Добавить после averageWithoutMin (перед delete_k):

c
/**
 * Вычисление суммы элементов массива в диапазоне индексов [begin, end] включительно
 * @param ptr_array указатель на массив
 * @param begin начальный индекс (включительно)
 * @param end конечный индекс (включительно)
 * @return сумма элементов на отрезке [begin, end]
 */
double sum_elements(double* ptr_array, int begin, int end);
/**
 * Поиск элемента, равного заданному значению element
 * @param ptr_array указатель на массив
 * @param n размер массива
 * @param element искомое значение
 * @return индекс найденного элемента или -1, если элемент не найден
 */
int find_element(double* ptr_array, int n, double element);
/**
 * Определение индекса минимального элемента массива
 * @param ptr_array указатель на массив
 * @param n размер массива
 * @return индекс минимального элемента (или -1, если массив пуст)
 */
int find_min_index(double* ptr_array, int n);
2. В src/arrays.c
В самом верху подключить <math.h> (нужен для fabs):
c
#include <math.h>
После функции averageWithoutMin (перед delete_k) добавить 3 функции:
c
double sum_elements(double* ptr_array, int begin, int end) {
    if (begin > end) {
        int temp = begin;
        begin = end;
        end = temp;
    }
    double sum = 0.0;
    for (int i = begin; i <= end; i++) {
        sum = sum + ptr_array[i];
    }
    return sum;
}
int find_element(double* ptr_array, int n, double element) {
    for (int i = 0; i < n; i++) {
        if (fabs(ptr_array[i] - element) < 1e-6) {
            return i;
        }
    }
    return -1;
}
int find_min_index(double* ptr_array, int n) {
    if (n <= 0) {
        return -1;
    }
    int min_index = 0;
    for (int i = 1; i < n; i++) {
        if (ptr_array[i] < ptr_array[min_index]) {
            min_index = i;
        }
    }
    return min_index;
}
3. В src/main.c

Добавить после вывода ДЗ 13 (averageWithoutMin) и перед удалением каждого k-го элемента:

c
    printf("\n--- Доп. задание 2.1: сумма элементов от begin до end ---\n");
    int begin, end;
    printf("Введите индекс begin (от 0 до %d): ", size - 1);
    scanf("%d", &begin);
    printf("Введите индекс end (от 0 до %d): ", size - 1);
    scanf("%d", &end);
    if (begin < 0 || begin >= size || end < 0 || end >= size) {
        printf("Ошибка: индексы выходят за границы [0, %d].\n", size - 1);
    }
    else {
        double sumRes = sum_elements(ptr_array, begin, end);
        printf("Сумма элементов на интервале [%d, %d] = %.2lf\n", begin, end, sumRes);
    }
    printf("\n--- Доп. задание 2.2: поиск элемента ---\n");
    double target;
    printf("Введите искомое значение элемента: ");
    if (scanf("%lf", &target) == 1) {
        int foundIdx = find_element(ptr_array, size, target);
        if (foundIdx != -1) {
            printf("Элемент %.2lf найден на индексе %d\n", target, foundIdx);
        }
        else {
            printf("Элемент %.2lf не найден (результат: -1)\n", target);
        }
    }
    printf("\n--- Доп. задание 2.3: индекс минимального элемента ---\n");
    int minIdx = find_min_index(ptr_array, size);
    if (minIdx != -1) {
        printf("Индекс минимального элемента: %d (значение = %.2lf)\n", minIdx, ptr_array[minIdx]);
}
// Сумма элементов от индекса k1 до k2 включительно:
double sumRes = sum_elements(ptr_array + k1, ptr_array + k2);
// (то же самое можно записать как &ptr_array[k1], &ptr_array[k2])

// Сумма всего массива целиком:
double total = sum_elements(ptr_array, ptr_array + size - 1);

double sum_elements(double* begin, double* end) {
    if (begin > end) {
        double* temp = begin;
        begin = end;
        end = temp;
    }

    double sum = 0.0;
    for (double* p = begin; p <= end; p++) {
        sum = sum + *p;
    }
    return sum;
}

    if (size > 0) {
        int k_ins;
        printf("Введите k (k >= 1): ");
        if (scanf("%d", &k_ins) == 1 && k_ins >= 1) {
            ptr_array = insert_after_each_k(ptr_array, &size, k_ins, -999.0);
            printf("Массив после вставки -999 после каждого %d-го элемента:\n", k_ins);
            put_elements(ptr_array, size);
        }
        else {
            printf("Ошибка: некорректное значение k.\n");
        }
}

double* insert_after_each_k(double* ptr_arr, int* size, int k, double value) {
    if (k <= 0 || *size <= 0) {
        return ptr_arr;
    }

    int count = *size / k;
    if (count == 0) {
        return ptr_arr;
    }

    int new_size = *size + count;
    double* tmp = (double*)realloc(ptr_arr, new_size * sizeof(double));
    if (tmp == NULL) {
        puts("error");
        return ptr_arr;
    }
    ptr_arr = tmp;

    int cur_size = *size;
    for (int pos = count * k; pos >= k; pos -= k) {
        cur_size = insert_at(ptr_arr, cur_size, pos, value);
    }

    *size = cur_size;
    return ptr_arr;
}

// Шейкерная сортировка (перемешиванием)
void sort_kokteil(double* ptrarr, int n) {
    int left = 0;
    int right = n - 1;
    int swapped = 1;

    while (left < right && swapped) {
        swapped = 0;

        // Проход слева направо: "всплывает" максимальный элемент
        for (int i = left; i < right; i++) {
            if (ptrarr[i] > ptrarr[i + 1]) {
                double temp = ptrarr[i];
                ptrarr[i] = ptrarr[i + 1];
                ptrarr[i + 1] = temp;
                swapped = 1;
            }
        }
        right--;

        // Проход справа налево: "тонет" минимальный элемент
        for (int i = right; i > left; i--) {
            if (ptrarr[i - 1] > ptrarr[i]) {
                double temp = ptrarr[i - 1];
                ptrarr[i - 1] = ptrarr[i];
                ptrarr[i] = temp;
                swapped = 1;
            }
        }
        left++;
    }
}

// Сортировка простыми вставками
void sort_insert(double* ptrarr, int n) {
    for (int i = 1; i < n; i++) {
        double temp = ptrarr[i];
        int j = i - 1;

        while (j >= 0 && ptrarr[j] > temp) {
            ptrarr[j + 1] = ptrarr[j];
            j--;
        }
        ptrarr[j + 1] = temp;
    }
}

// Создание списка из массива (идём с конца — элементы ложатся в том же порядке)
Node* create_list(double* arr, int size) {
    Node* head = NULL;
    for (int i = size - 1; i >= 0; i--) {
        Node* node = (Node*)malloc(sizeof(Node));
        node->data = arr[i];
        node->next = head;
        head = node;
    }
    return head;
}

// Сортировка списка вставками
Node* sort_list(Node* head) {
    Node* sorted = NULL;
    while (head != NULL) {
        Node* cur = head;
        head = head->next;

        if (sorted == NULL || cur->data < sorted->data) {
            cur->next = sorted;
            sorted = cur;
        }
        else {
            Node* p = sorted;
            while (p->next != NULL && p->next->data < cur->data) {
                p = p->next;
            }
            cur->next = p->next;
            p->next = cur;
        }
    }
    return sorted;
}

// Освобождение памяти списка
void free_list(Node* head) {
    while (head != NULL) {
        Node* tmp = head;
        head = head->next;
        free(tmp);
    }
}


void print_list(Node* head) {
    int i = 0;
    while (head != NULL) {
        printf("[%d] -> %.2lf\n", i, head->data);
        head = head->next; // переходим к следующему узлу
        i++;
    }
}

Node* create_list(double* arr, int size) {
    Node* head = NULL;
    for (int i = size - 1; i >= 0; i--) {
        Node* node = (Node*)malloc(sizeof(Node));
        node->data = arr[i];
        node->next = head;
        head = node;
    }
    return head;
}

void print_list(Node* head) {
    Node* p = head;
    int i = 0;
    while (p != NULL) {
        printf("[%d] -> %.2lf\n", i, p->data);
        p = p->next;
        i++;
    }
}

void free_list(Node* head) {
    while (head != NULL) {
        Node* tmp = head;
        head = head->next;
        free(tmp);
    }
}


typedef struct Node {
    double data;
    struct Node* next;
} Node;

Node* create_list(double* arr, int size);
void print_list(Node* head);
void free_list(Node* head);


Node* create_list(double* arr, int size) {
    Node* head = NULL;
    for (int i = size - 1; i >= 0; i--) {
        Node* node = (Node*)malloc(sizeof(Node));
        node->data = arr[i];
        node->next = head;
        node->prev = NULL;
        if (head != NULL) {
            head->prev = node;
        }
        head = node;
    }
    return head;
}

void sort_list_kokteil(Node* head) {
    if (head == NULL) return;

    // Ставим left на начало, right на конец списка
    Node* left = head;
    Node* right = head;
    while (right->next != NULL) {
        right = right->next;
    }

    int swapped = 1;
    while (left != right && swapped) {
        swapped = 0;

        // Проход слева направо
        for (Node* p = left; p != right; p = p->next) {
            if (p->data > p->next->data) {
                double tmp = p->data;
                p->data = p->next->data;
                p->next->data = tmp;
                swapped = 1;
            }
        }
        right = right->prev;

        if (left == right || !swapped) break;

        // Проход справа налево
        for (Node* p = right; p != left; p = p->prev) {
            if (p->prev->data > p->data) {
                double tmp = p->prev->data;
                p->prev->data = p->data;
                p->data = tmp;
                swapped = 1;
            }
        }
        left = left->next;
    }
}

node->prev = NULL;
        if (head != NULL) {
            head->prev = node;
        }
        head = node;



for (i = 0; i < N; i++) {
    if (data.has_que[i] == 1) {
        n_que++;
    }
    else {
        break;
    }
}
for (i = 0; i < N; i++) {
    if (data.has_tls[i] == 1) {
        n_tls++;
    }
    else {
        break;
    }
}
for (i = 0; i < N; i++) {
    if (data.has_dns[i] == 1) {
        n_dns++;
    }
    else {
        break;
    }
}

actual_n = n_que;
if (n_tls < actual_n) {
    actual_n = n_tls;
}
if (n_dns < actual_n) {
    actual_n = n_dns;
}
if (actual_n == 0) {
    printf("Ошибка: нет ни одного полного отсчёта по всем трём компонентам.\n");
    return 1;
}
