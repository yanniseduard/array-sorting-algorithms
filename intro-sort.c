#include <stdio.h>

// Intro sort: start with quick sort, switch to heap sort if it splits badly too
// many times, and use insertion sort for small parts.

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

static void heap_sort(int array[], int length)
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

static void insertion_sort(int array[], int low, int high)
{
    for (int i = low + 1; i <= high; i++)
    {
        int value = array[i];
        int j = i;

        while (j > low && array[j - 1] > value)
        {
            array[j] = array[j - 1];
            j--;
        }
        array[j] = value;
    }
}

// Put values smaller than the pivot on its left and the others on its right.
// Returns the final position of the pivot.
static int partition(int array[], int low, int high)
{
    // Using the middle value as pivot keeps already sorted arrays fast.
    swap(&array[low + (high - low) / 2], &array[high]);

    int pivot = array[high];
    int position = low;

    for (int i = low; i < high; i++)
    {
        if (array[i] < pivot)
        {
            swap(&array[i], &array[position]);
            position++;
        }
    }
    swap(&array[position], &array[high]);
    return position;
}

static void intro_sort(int array[], int low, int high, int depth)
{
    int length = high - low + 1;

    if (length <= 16)
    {
        insertion_sort(array, low, high);
        return;
    }
    if (depth == 0)
    {
        // "array + low" is the part of the array that starts at low.
        heap_sort(array + low, length);
        return;
    }

    int pivot = partition(array, low, high);

    intro_sort(array, low, pivot - 1, depth - 1);
    intro_sort(array, pivot + 1, high, depth - 1);
}

static void sort(int array[], int length)
{
    // Allow about 2 * log2(length) splits before switching to heap sort.
    int depth = 0;

    for (int i = length; i > 1; i /= 2)
    {
        depth += 2;
    }
    intro_sort(array, 0, length - 1, depth);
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
