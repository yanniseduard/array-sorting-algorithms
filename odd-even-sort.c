#include <stdio.h>

// Odd-even sort: bubble sort in two steps. First compare the pairs that start
// at odd positions, then the pairs that start at even positions.

static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

static void sort(int array[], int length)
{
    int sorted = 0;

    while (!sorted)
    {
        sorted = 1;

        // start is 1 for the odd step and 0 for the even step.
        for (int start = 1; start >= 0; start--)
        {
            for (int i = start; i + 1 < length; i += 2)
            {
                if (array[i] > array[i + 1])
                {
                    swap(&array[i], &array[i + 1]);
                    sorted = 0;
                }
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
