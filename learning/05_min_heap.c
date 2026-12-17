/*
** ============================================================================
**  LEARNING FILE - trial and error playground (NOT part of codexion)
** ============================================================================
**  Topic : Min-heap (priority queue) with a plain int array
**  Build : cc -Wall -Wextra 05_min_heap.c -o heap && ./heap
**
**  Goal  : Understand sift_up / sift_down before writing the real heap
**          for the FIFO / EDF scheduler in codexion.
**
**  Array as a tree:
**      parent(i) = (i - 1) / 2
**      left(i)   = 2 * i + 1
**      right(i)  = 2 * i + 2
**      arr[0] is always the SMALLEST value.
**
**  Expected result: values come out sorted -> 1 2 3 5 7 8 9
**
**  Mistake I made in the first version:
**      I called swap() but never wrote it. Added below.
** ============================================================================
*/

#include <stdio.h>

static void	swap(int a, int b, int arr[])
{
	int	tmp;

	tmp = arr[a];
	arr[a] = arr[b];
	arr[b] = tmp;
}

/* New element is at the end. Move it UP while it is smaller than its parent. */
void	heap_sift_up(int arr[], int *size)
{
	int	parent;
	int	idx;

	idx = *size - 1;
	while (42)
	{
		if (idx <= 0)                   /* reached the root */
			break ;
		parent = (idx - 1) / 2;
		if (arr[idx] < arr[parent])
		{
			swap(idx, parent, arr);
			idx = parent;
		}
		else
			break ;
	}
}

/* Root was replaced. Move it DOWN while a child is smaller. */
void	heap_sift_down(int arr[], int *size)
{
	int	left;
	int	right;
	int	min_child;
	int	idx;

	idx = 0;
	while (42)
	{
		left = 2 * idx + 1;
		right = 2 * idx + 2;
		if (left >= *size)              /* no child -> stop */
			break ;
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
			break ;
	}
}

/* Small helpers added for testing */
static void	heap_push(int arr[], int *size, int value)
{
	arr[*size] = value;
	(*size)++;
	heap_sift_up(arr, size);
}

static int	heap_pop(int arr[], int *size)
{
	int	top;

	top = arr[0];
	(*size)--;
	arr[0] = arr[*size];                /* last element goes to the root */
	heap_sift_down(arr, size);
	return (top);
}

int	main(void)
{
	int	arr[16];
	int	size;
	int	input[] = {5, 3, 8, 1, 9, 2, 7};
	int	i;

	size = 0;
	i = 0;
	while (i < 7)
		heap_push(arr, &size, input[i++]);
	while (size > 0)
		printf("%d ", heap_pop(arr, &size));
	printf("\n");
	return (0);
}

/*
** NEXT STEP (done in src/heap/):
**   Replace "int" with a node {coder_id, arrival_order, deadline} and
**   replace "<" with has_priority():
**     - FIFO: smaller arrival_order first
**     - EDF : smaller deadline first, tie -> arrival_order -> coder_id
*/
