#include <stdio.h>

// Quick sort: pick a value called the pivot, put smaller values on its left and
// bigger values on its right, then do the same for each side.

static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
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

static void quick_sort(int array[], int low, int high)
{
    if (low >= high)
    {
        return;
    }

    int pivot = partition(array, low, high);

    quick_sort(array, low, pivot - 1);
    quick_sort(array, pivot + 1, high);
}

static void sort(int array[], int length)
{
    quick_sort(array, 0, length - 1);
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
