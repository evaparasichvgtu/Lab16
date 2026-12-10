
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

int task_1();
int task_2();
int homework();
double* full_elements(double* ptr_arr, int size);
double* calc_elements(double* ptr_arr, int size);
void put_elements(double* ptr_arr, int size);
int delete_k(double* ptr_arr, int size, int k);
int insert_k(double* ptr_arr, int size, int k);
int count_positive(double* a, int n);
int find_max(double* c, int l);
double* create_array(double* a, int n, double* c, int l, int h);

int main(void)
{
    setlocale(LC_ALL, "Rus");
    // task_1();
    // task_2();
    homework();
    return 0;
}

int task_1()
{
    double* ptr_arr;
    double* new_arr;
    int size;
    puts("введите размер массива:");
    if (scanf("%d", &size) != 1 || size <= 0)
        return -1;
    ptr_arr = (double*)malloc(size * sizeof(double));
    if (ptr_arr == NULL)
    {
        puts("error");
        return -1;
    }
    full_elements(ptr_arr, size);
    new_arr = calc_elements(ptr_arr, size);
    if (new_arr == NULL)
    {
        free(ptr_arr);
        puts("error");
        return -1;
    }
    puts("исходный массив:");
    put_elements(ptr_arr, size);
    puts("преобразованный массив:");
    put_elements(new_arr, size);
    free(ptr_arr);
    free(new_arr);
    return 0;
}

int task_2()
{
    double* ptr_arr;
    int size, k;
    puts("введите размер массива:");
    if (scanf("%d", &size) != 1 || size <= 0)
        return -1;
    ptr_arr = (double*)malloc(size * sizeof(double));
    if (ptr_arr == NULL)
    {
        puts("error");
        return -1;
    }
    full_elements(ptr_arr, size);
    puts("исходный массив:");
    put_elements(ptr_arr, size);
    puts("введите номер удаляемого элемента:");
    if (scanf("%d", &k) != 1 || k < 1 || k > size)
    {
        puts("error");
        free(ptr_arr);
        return -1;
    }
    size = delete_k(ptr_arr, size, k - 1);
    puts("массив после удаления:");
    put_elements(ptr_arr, size);
    k = rand() % (size + 1);
    size = insert_k(ptr_arr, size, k);
    puts("массив после вставки:");
    put_elements(ptr_arr, size);
    free(ptr_arr);
    return 0;
}

int homework()
{
    double* a, * c, * d;
    int n, l, h;
    puts("введите размер массива a:");
    if (scanf("%d", &n) != 1 || n <= 0)
        return -1;
    puts("введите размер массива c:");
    if (scanf("%d", &l) != 1 || l <= 0)
        return -1;
    a = (double*)malloc(n * sizeof(double));
    c = (double*)malloc(l * sizeof(double));
    if (a == NULL || c == NULL)
    {
        free(a);
        free(c);
        puts("error");
        return -1;
    }
    puts("заполните массив a:");
    full_elements(a, n);
    puts("заполните массив c:");
    full_elements(c, l);
    h = l + count_positive(a, n);
    d = create_array(a, n, c, l, h);
    if (d == NULL)
    {
        free(a);
        free(c);
        puts("error");
        return -1;
    }
    puts("массив a:");
    put_elements(a, n);
    puts("массив c:");
    put_elements(c, l);
    puts("массив d:");
    put_elements(d, h);
    free(a);
    free(c);
    free(d);
    return 0;
}

int delete_k(double* ptr_arr, int size, int k)
{
    for (int i = k; i < size - 1; i++)
    {
        ptr_arr[i] = ptr_arr[i + 1];
    }
    return size - 1;
}

int insert_k(double* ptr_arr, int size, int k)
{
    for (int i = size; i > k; i--)
    {
        ptr_arr[i] = ptr_arr[i - 1];
    }
    ptr_arr[k] = -999;
    return size + 1;
}

double* full_elements(double* ptr_arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("введите число:\n");
        scanf("%lf", &ptr_arr[i]);
    }
    return ptr_arr;
}

double* calc_elements(double* ptr_arr, int size)
{
    double* new_arr;
    new_arr = (double*)malloc(size * sizeof(double));
    if (new_arr == NULL)
        return NULL;
    for (int i = 0; i < size; i++)
    {
        if (i % 2 != 0)
            *(new_arr + i) = 1;
        else
            *(new_arr + i) = *(ptr_arr + i);
    }
    return new_arr;
}

void put_elements(double* ptr_arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%g ", *(ptr_arr + i));
    }
    printf("\n");
}

int count_positive(double* a, int n)
{
    int count = 0;
    for (int i = 0; i < n; i++)
    {
        if (a[i] > 0)
            count++;
    }
    return count;
}

int find_max(double* c, int l)
{
    int max = 0;
    for (int i = 1; i < l; i++)
    {
        if (c[i] > c[max])
            max = i;
    }
    return max;
}

double* create_array(double* a, int n, double* c, int l, int h)
{
    double* d;
    int max = find_max(c, l);
    int k = 0;
    d = (double*)malloc(h * sizeof(double));
    if (d == NULL)
        return NULL;
    for (int i = 0; i < max; i++)
    {
        d[k] = c[i];
        k++;
    }
    for (int i = 0; i < n; i++)
    {
        if (a[i] > 0)
        {
            d[k] = a[i];
            k++;
        }
    }
    for (int i = max; i < l; i++)
    {
        d[k] = c[i];
        k++;
    }
    return d;
}
