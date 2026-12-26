#include <stdio.h>

// Insertion sort: take the next value and slide it left into its place, like
// sorting playing cards in your hand.

static void sort(int array[], int length)
{
    for (int i = 1; i < length; i++)
    {
        int value = array[i];
        int j = i;

        // Move bigger values one place to the right.
        while (j > 0 && array[j - 1] > value)
        {
            array[j] = array[j - 1];
            j--;
        }
        array[j] = value;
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
