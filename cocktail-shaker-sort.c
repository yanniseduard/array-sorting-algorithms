#include <stdio.h>

// Cocktail shaker sort: bubble sort that goes in both directions. One pass
// moves the biggest value to the end, the next moves the smallest to the front.

static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

static void sort(int array[], int length)
{
    int start = 0;
    int end = length - 1;

    while (start < end)
    {
        for (int i = start; i < end; i++)
        {
            if (array[i] > array[i + 1])
            {
                swap(&array[i], &array[i + 1]);
            }
        }
        end--;

        for (int i = end; i > start; i--)
        {
            if (array[i - 1] > array[i])
            {
                swap(&array[i - 1], &array[i]);
            }
        }
        start++;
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
