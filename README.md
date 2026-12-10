# Домашнее задание к работе 16
# Вариант 18
# Условие задачи
18. Массив d0, d1, d2, ..., dh в котором разместить значения массива с0,с1, с2, ..., сl разместив перед максимальным элементом положительные элементы массива а0 ,а1 , а2, ..., аn.

# Блок схема
<img width="2044" height="16000" alt="gost-flowchart" src="https://github.com/user-attachments/assets/c46ea789-12e7-4c03-a474-448efc029a73" />

# Код

```c

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

int homework();
double* full_elements(double* ptr_arr, int size);
int put_elements(double* ptr_arr, int size);
int count_positive(double* a, int n);
int find_max(double* c, int l);
double* calc_elements(double* a, int n, double* c, int l);

int main(void)
{
    setlocale(LC_ALL, "Rus");
    homework();
    return 0;
}

int homework()
{
    double *a, *c, *d;
    int n, l, h;

    puts("Введите размер массива A:");
    if (scanf("%d", &n) != 1 || n <= 0)
        return -1;

    puts("Введите размер массива C:");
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

    puts("Заполните массив A:");
    full_elements(a, n);

    puts("Заполните массив C:");
    full_elements(c, l);

    h = l + count_positive(a, n);

    d = calc_elements(a, n, c, l);

    if (d == NULL)
    {
        free(a);
        free(c);
        puts("error");
        return -1;
    }

    puts("Массив A:");
    put_elements(a, n);

    puts("Массив C:");
    put_elements(c, l);

    puts("Массив D:");
    put_elements(d, h);

    free(a);
    free(c);
    free(d);

    return 0;
}

double* full_elements(double* ptr_arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        scanf("%lf", &ptr_arr[i]);
    }
    return ptr_arr;
}

int put_elements(double* ptr_arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%g ", ptr_arr[i]);
    }
    printf("\n");
    return 0;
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

double* calc_elements(double* a, int n, double* c, int l)
{
    int h = l + count_positive(a, n);
    int max = find_max(c, l);
    int k = 0;
    double* d = (double*)malloc(h * sizeof(double));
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

```

    return d;
}
