#include <stdio.h>

// Stooge sort: sort the first two thirds, then the last two thirds, then the
// first two thirds again. It works but is very slow, so use it only for fun.

static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

static void stooge(int array[], int low, int high)
{
    if (low >= high)
    {
        return;
    }
    if (array[low] > array[high])
    {
        swap(&array[low], &array[high]);
    }
    if (high - low + 1 > 2)
    {
        int third = (high - low + 1) / 3;

        stooge(array, low, high - third);
        stooge(array, low + third, high);
        stooge(array, low, high - third);
    }
}

static void sort(int array[], int length)
{
    stooge(array, 0, length - 1);
}

static void print_array(const int array[], int length)
{
    for (int i = 0; i < length; i++)
    {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main()
{
    int array[] = {42, -7, 13, 0, 99, 13, -25, 8, 61, 5};
    int length = sizeof(array) / sizeof(array[0]);

    printf("Before: ");
    print_array(array, length);

    sort(array, length);

    printf("After:  ");
    print_array(array, length);

    return 0;
}
