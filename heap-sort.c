#include <stdio.h>

// Heap sort: arrange the array as a heap, a tree where every parent is bigger
// than its children. Then keep taking the biggest value from the top.

static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Move the value at "root" down until it is bigger than both of its children.
// The children of position i are at positions 2 * i + 1 and 2 * i + 2.
static void sift_down(int array[], int root, int length)
{
    while (2 * root + 1 < length)
    {
        int child = 2 * root + 1;

        // Pick the bigger of the two children.
        if (child + 1 < length && array[child + 1] > array[child])
        {
            child++;
        }
        if (array[root] >= array[child])
        {
            return;
        }
        swap(&array[root], &array[child]);
        root = child;
    }
}

static void sort(int array[], int length)
{
    // Turn the array into a heap, so the biggest value is at the front.
    for (int i = length / 2 - 1; i >= 0; i--)
    {
        sift_down(array, i, length);
    }

    // Move the biggest value to the end, then repair the smaller heap.
    for (int end = length - 1; end > 0; end--)
    {
        swap(&array[0], &array[end]);
        sift_down(array, 0, end);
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
