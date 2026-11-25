#include <stdio.h>
#include <string.h>

// FIFO

// int pop(int arr[], int *size)
// {
//     if (!size || *size <= 0)
//         return (-1);

//     int removed = arr[*size - 1];
//     (*size)--;

//     return removed;
// }

void swap(int a, int b, int arr[])
{
    int		temp;

    temp = arr[a];
    arr[a] = arr[b];
    arr[b] = temp;
}

void sift_up(int arr[], int *size)
{
    int parent;
    int idx;

    if (!size)
        return;

    idx = *size - 1;
    while (42)
    {
        if (idx <= 0)
            break;
        parent = (idx - 1) / 2;
        if (arr[idx] < arr[parent])
        {
            swap(idx, parent, arr);
            idx = parent;
        }
        else
            break;
    }
}

void sift_down(int arr[], int *size)
{
    int		left;
    int		right;
    int		min_child;
    int		idx;

    idx = 0;
    while (42)
    {
        left = 2 * idx + 1;
        right = 2 * idx + 2;
        if (left >= *size)
            break;
        if (right < *size && arr[right] < arr[left])
            min_child = right;
        else
            min_child = left;
        if (arr[idx] > arr[min_child])
        {
            swap(idx, min_child, arr);
            idx = min_child;
        }
        else
            break;
    }
}

int pop(int arr[], int *size)
{
    int removed;

    if (!size || *size <= 0)
        return (-1);

    removed = arr[0];

    arr[0] = arr[*size - 1];
    (*size)--;

    if (*size > 0)
        sift_down(arr, size);

    return (removed);
}

void push(int arr[], int length, int *size, int num)
{
    if (!size || *size >= length)
        return;

    arr[*size] = num;
    (*size)++;

    sift_up(arr, size);
}

/* test */
int main(void)
{
    int arr[] = {20, 5, 8, 12, 10, 15, 18};

    size_t length = sizeof(arr) / sizeof(arr[0]); // 7
    int size = 0;

    int i = 0;
    while (i < length)
    {
        push(arr, length, &size, arr[i]);
        printf("%d\n", arr[i]);
        i++;
    }

    printf("\n\n");

    i = 0;
    while (i < length)
    {
        printf("%d\n", arr[i]);
        i++;
    }
    
    /* pq init*/
    return 0;
}
