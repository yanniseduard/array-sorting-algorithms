#include <stdio.h>
#include <stdlib.h>

// Tree sort: put every value in a binary search tree, where smaller values go
// left and the others go right. Reading the tree from left to right is sorted.

struct node
{
    int value;
    struct node *left;
    struct node *right;
};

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

// Copy the tree back into the array in order, and free it on the way.
static void read_tree(struct node *node, int array[], int *position)
{
    if (node == NULL)
    {
        return;
    }
    read_tree(node->left, array, position);
    array[*position] = node->value;
    (*position)++;
    read_tree(node->right, array, position);
    free(node);
}

static void sort(int array[], int length)
{
    struct node *root = NULL;
    int position = 0;

    for (int i = 0; i < length; i++)
    {
        // Walk down the tree to the empty place where the value belongs.
        struct node **place = &root;

        while (*place != NULL)
        {
            if (array[i] < (*place)->value)
            {
                place = &(*place)->left;
            }
            else
            {
                place = &(*place)->right;
            }
        }
        *place = allocate(1, sizeof(struct node));
        (*place)->value = array[i];
    }

    read_tree(root, array, &position);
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
