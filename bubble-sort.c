#include <stdio.h>

// Bubble sort: compare neighbours and swap them when they are in the wrong
// order. After each pass the biggest remaining value is at the end.

static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

static void sort(int array[], int length)
{
    for (int end = length - 1; end > 0; end--)
    {
        int swapped = 0;

        for (int i = 0; i < end; i++)
        {
            if (array[i] > array[i + 1])
            {
                swap(&array[i], &array[i + 1]);
                swapped = 1;
            }
        }

        // No swaps means the array is already sorted.
        if (!swapped)
        {
            return;
        }
    }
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
