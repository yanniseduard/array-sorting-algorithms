#include <stdio.h>
#include <stdlib.h>

// Bucket sort: spread the values over buckets, so that each bucket holds bigger
// values than the one before. Then sort each bucket with insertion sort.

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

// Choose the bucket for a value, from 0 to buckets - 1.
static int bucket_of(int value, int min, double range, int buckets)
{
    return (int)(((double)value - min) / range * buckets);
}

// Sort the values from start to end - 1.
static void insertion_sort(int array[], int start, int end)
{
    for (int i = start + 1; i < end; i++)
    {
        int value = array[i];
        int j = i;

        while (j > start && array[j - 1] > value)
        {
            array[j] = array[j - 1];
            j--;
        }
        array[j] = value;
    }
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

    // Use as many buckets as there are values.
    // start[b] will be the position where bucket b begins.
    double range = (double)max - min + 1;
    int *start = allocate((size_t)length + 1, sizeof(int));
    int *next = allocate(length, sizeof(int));
    int *sorted = allocate(length, sizeof(int));

    // Count the values in each bucket, then add the counts up.
    for (int i = 0; i < length; i++)
    {
        start[bucket_of(array[i], min, range, length) + 1]++;
    }
    for (int b = 0; b < length; b++)
    {
        start[b + 1] += start[b];
        next[b] = start[b];
    }

    // Put every value in its bucket.
    for (int i = 0; i < length; i++)
    {
        int b = bucket_of(array[i], min, range, length);

        sorted[next[b]] = array[i];
        next[b]++;
    }

    for (int b = 0; b < length; b++)
    {
        insertion_sort(sorted, start[b], start[b + 1]);
    }
    for (int i = 0; i < length; i++)
    {
        array[i] = sorted[i];
    }

    free(start);
    free(next);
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
