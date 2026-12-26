#include <stdio.h>

// Comb sort: bubble sort that first compares values far apart. The gap shrinks
// until it is 1, which moves small values to the front much faster.

static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

static void sort(int array[], int length)
{
    int gap = length;
    int swapped = 1;

    while (gap > 1 || swapped)
    {
        // Divide the gap by about 1.3 each time.
        gap = (int)(gap / 1.3);
        if (gap < 1)
        {
            gap = 1;
        }

        swapped = 0;
        for (int i = 0; i + gap < length; i++)
        {
            if (array[i] > array[i + gap])
            {
                swap(&array[i], &array[i + gap]);
                swapped = 1;
            }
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
