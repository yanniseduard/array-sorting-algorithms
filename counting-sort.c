#include <stdio.h>
#include <stdlib.h>

// Counting sort: count how many times each value appears, then write the values
// back in order. It needs one counter for every number between the smallest and
// the biggest value, so it is only good when they are close together.

#define MAX_RANGE 10000000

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

static void sort(int array[], int length)
{
    if (length < 2)
    {
        return;
    }

    int min = array[0];
    int max = array[0];

    for (int i = 1; i < length; i++)
    {
        if (array[i] < min)
        {
            min = array[i];
        }
        if (array[i] > max)
        {
            max = array[i];
        }
    }

    // long long, because max - min can be too big for an int.
    long long range = (long long)max - min + 1;

    if (range > MAX_RANGE)
    {
        printf("The values are too far apart for counting sort\n");
        exit(1);
    }

    int *count = allocate(range, sizeof(int));
    int position = 0;

    for (int i = 0; i < length; i++)
    {
        count[array[i] - min]++;
    }

    for (int i = 0; i < range; i++)
    {
        while (count[i] > 0)
        {
            array[position] = min + i;
            position++;
            count[i]--;
        }
    }
    free(count);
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
