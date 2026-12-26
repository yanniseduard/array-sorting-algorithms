#include <stdio.h>
#include <stdlib.h>

// Merge sort: split the array in half, sort each half, then merge the two
// sorted halves.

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

// Merge two sorted parts, start..middle-1 and middle..end-1, into one.
static void merge(int array[], int temp[], int start, int middle, int end)
{
    int left = start;
    int right = middle;

    for (int i = start; i < end; i++)
    {
        // Take from the left part if the right one is used up,
        // or if the left value is not bigger.
        if (right >= end || (left < middle && array[left] <= array[right]))
        {
            temp[i] = array[left++];
        }
        else
        {
            temp[i] = array[right++];
        }
    }

    for (int i = start; i < end; i++)
    {
        array[i] = temp[i];
    }
}

// Sort the values from start to end - 1.
static void merge_sort(int array[], int temp[], int start, int end)
{
    if (end - start < 2)
    {
        return;
    }

    int middle = start + (end - start) / 2;

    merge_sort(array, temp, start, middle);
    merge_sort(array, temp, middle, end);
    merge(array, temp, start, middle, end);
}

static void sort(int array[], int length)
{
    if (length < 2)
    {
        return;
    }

    int *temp = allocate(length, sizeof(int));

    merge_sort(array, temp, 0, length);
    free(temp);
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
