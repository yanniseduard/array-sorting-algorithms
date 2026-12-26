#include <stdio.h>

// Gnome sort: walk forward while the values are in order. When two are not,
// swap them and take one step back.

static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

static void sort(int array[], int length)
{
    int i = 1;

    while (i < length)
    {
        if (i == 0 || array[i - 1] <= array[i])
        {
            i++;
        }
        else
        {
            swap(&array[i - 1], &array[i]);
            i--;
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
