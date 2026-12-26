#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Radix sort: sort by the last digit, then by the one before it, and so on.
// Here a "digit" is one byte (0 to 255), so an int needs only a few rounds.

// Ask for memory, and stop the program if there is none left.
static void *allocate(size_t count, size_t size)
{
    void *memory = calloc(count, size);

    if (memory == NULL)
    {
        printf("Not enough memory\n");
        exit(1);
    }
    return memory;
}

// Get one byte of the value. Digit 0 is the last one.
static int get_digit(int value, int digit)
{
    // Subtracting INT_MIN makes negative numbers come before positive ones.
    unsigned int key = (unsigned int)value - (unsigned int)INT_MIN;

    return (key >> (8 * digit)) & 255;
}

static void sort(int array[], int length)
{
    if (length < 2)
    {
        return;
    }

    int *sorted = allocate(length, sizeof(int));

    for (int digit = 0; digit < (int)sizeof(int); digit++)
    {
        int start[257] = {0};

        // Count each digit, then add the counts up to find where the
        // values with that digit start.
        for (int i = 0; i < length; i++)
        {
            start[get_digit(array[i], digit) + 1]++;
        }
        for (int d = 0; d < 256; d++)
        {
            start[d + 1] += start[d];
        }

        // Place the values, keeping equal digits in the same order.
        for (int i = 0; i < length; i++)
        {
            int d = get_digit(array[i], digit);

            sorted[start[d]] = array[i];
            start[d]++;
        }
        for (int i = 0; i < length; i++)
        {
            array[i] = sorted[i];
        }
    }
    free(sorted);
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
