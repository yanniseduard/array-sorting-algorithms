#include <stdio.h>
#include <stdlib.h>

// Tim sort (simplified): sort small blocks with insertion sort, then merge the
// blocks into bigger and bigger ones. Python uses a more advanced version.

#define BLOCK 32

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

static int smaller(int a, int b)
{
    return a < b ? a : b;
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

static void sort(int array[], int length)
{
    if (length < 2)
    {
        return;
    }

    for (int start = 0; start < length; start += BLOCK)
    {
        insertion_sort(array, start, smaller(start + BLOCK, length));
    }

    int *temp = allocate(length, sizeof(int));

    for (int size = BLOCK; size < length; size *= 2)
    {
        for (int start = 0; start + size < length; start += 2 * size)
        {
            int middle = start + size;
            int end = smaller(middle + size, length);

            merge(array, temp, start, middle, end);
        }
    }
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
