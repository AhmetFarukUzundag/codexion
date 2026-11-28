/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   min_heap.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: auzundag <auzundag@student.42istanbul.com.tr  + +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 11:26:53 by auzundag          #+#    #+#             */
/*   Updated: 2026/11/28 11:26:59 by auzundag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap.h"

int	heap_pop(t_heap *heap, t_heap_node *out)
{
	if (!heap || !heap->nodes || heap->size <= 0)
		return (-1);
	if (out)
		*out = heap->nodes[0];
	heap->size--;
	if (heap->size > 0)
	{
		heap->nodes[0] = heap->nodes[heap->size];
		heap_sift_down(heap, 0);
	}
	return (0);
}

int	heap_push(t_heap *heap, t_heap_node node)
{
	if (!heap || !heap->nodes || heap->size >= heap->capacity)
		return (-1);
	heap->nodes[heap->size] = node;
	heap->size++;
	heap_sift_up(heap, heap->size - 1);
	return (0);
}

int	heap_init(t_heap *heap, int capacity, t_scheduler scheduler)
{
	if (!heap || capacity <= 0)
		return (-1);
	heap->nodes = malloc(sizeof(t_heap_node) * capacity);
	if (!heap->nodes)
		return (-1);
	heap->capacity = capacity;
	heap->size = 0;
	heap->scheduler = scheduler;
	return (0);
}

void	heap_destroy(t_heap *heap)
{
	if (!heap)
		return ;
	if (heap->nodes)
		free(heap->nodes);
	heap->nodes = NULL;
	heap->capacity = 0;
	heap->size = 0;
}

int	heap_peek(const t_heap *heap, t_heap_node *out)
{
	if (!heap || !heap->nodes || !out || heap->size <= 0)
		return (-1);
	*out = heap->nodes[0];
	return (0);
}
