#include <stdio.h>

// Shell sort: insertion sort on values that are "gap" places apart. The gap is
// halved each time, and the last round is a normal insertion sort.

static void sort(int array[], int length)
{
    for (int gap = length / 2; gap > 0; gap /= 2)
    {
        for (int i = gap; i < length; i++)
        {
            int value = array[i];
            int j = i;

            while (j >= gap && array[j - gap] > value)
            {
                array[j] = array[j - gap];
                j -= gap;
            }
            array[j] = value;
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
