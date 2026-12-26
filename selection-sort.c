#include <stdio.h>

// Selection sort: find the smallest remaining value and put it next in line.

static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

static void sort(int array[], int length)
{
    for (int i = 0; i < length - 1; i++)
    {
        int smallest = i;

        for (int j = i + 1; j < length; j++)
        {
            if (array[j] < array[smallest])
            {
                smallest = j;
            }
        }
        swap(&array[i], &array[smallest]);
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
