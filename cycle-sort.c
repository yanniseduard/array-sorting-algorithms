#include <stdio.h>

// Cycle sort: count how many values are smaller than the current one. That
// count is its final position, so the array is written to as little as possible.

static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

static void sort(int array[], int length)
{
    for (int start = 0; start < length - 1; start++)
    {
        int value = array[start];
        int position;

        do
        {
            // Find where this value belongs.
            position = start;
            for (int i = start + 1; i < length; i++)
            {
                if (array[i] < value)
                {
                    position++;
                }
            }

            // The value is already in the right place.
            if (position == start && value == array[start])
            {
                break;
            }

            // Skip over equal values.
            while (position != start && array[position] == value)
            {
                position++;
            }

            // Place the value and continue with the one that was there.
            swap(&value, &array[position]);
        } while (position != start);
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
