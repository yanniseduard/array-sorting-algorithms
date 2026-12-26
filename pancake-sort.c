#include <stdio.h>

// Pancake sort: the only allowed move is to flip the first few values, like a
// stack of pancakes. Flip the biggest to the front, then flip it to the end.

static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Reverse the first "count" values.
static void flip(int array[], int count)
{
    for (int i = 0; i < count / 2; i++)
    {
        swap(&array[i], &array[count - 1 - i]);
    }
}

static void sort(int array[], int length)
{
    for (int size = length; size > 1; size--)
    {
        int biggest = 0;

        for (int i = 1; i < size; i++)
        {
            if (array[i] > array[biggest])
            {
                biggest = i;
            }
        }
        flip(array, biggest + 1);
        flip(array, size);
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
