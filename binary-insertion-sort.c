#include <stdio.h>

// Binary insertion sort: insertion sort that uses binary search to find where
// each value belongs, so it makes fewer comparisons.

static void sort(int array[], int length)
{
    for (int i = 1; i < length; i++)
    {
        int value = array[i];
        int low = 0;
        int high = i;

        // Find the first position that holds a bigger value.
        while (low < high)
        {
            int middle = low + (high - low) / 2;

            if (array[middle] <= value)
            {
                low = middle + 1;
            }
            else
            {
                high = middle;
            }
        }

        // Make room and put the value there.
        for (int j = i; j > low; j--)
        {
            array[j] = array[j - 1];
        }
        array[low] = value;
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
