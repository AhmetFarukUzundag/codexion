/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: auzundag <auzundag@student.42istanbul.com.tr  + +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 11:25:52 by auzundag          #+#    #+#             */
/*   Updated: 2026/11/28 11:26:32 by auzundag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap.h"

static int	has_priority(t_heap_node a, t_heap_node b, t_scheduler sched)
{
	if (sched == SCHEDULER_EDF)
	{
		if (a.deadline != b.deadline)
			return (a.deadline < b.deadline);
	}
	if (a.arrival_order != b.arrival_order)
		return (a.arrival_order < b.arrival_order);
	return (a.coder_id < b.coder_id);
}

static void	swap_nodes(t_heap_node *a, t_heap_node *b)
{
	t_heap_node	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	heap_sift_up(t_heap *heap, int idx)
{
	int	parent;

	while (42)
	{
		if (idx <= 0)
			break ;
		parent = (idx - 1) / 2;
		if (has_priority(heap->nodes[idx], heap->nodes[parent],
				heap->scheduler))
		{
			swap_nodes(&heap->nodes[idx], &heap->nodes[parent]);
			idx = parent;
		}
		else
			break ;
	}
}

void	heap_sift_down(t_heap *heap, int idx)
{
	int	left;
	int	right;
	int	min_child;

	while (42)
	{
		left = 2 * idx + 1;
		right = 2 * idx + 2;
		if (left >= heap->size)
			break ;
		if (right < heap->size && has_priority(heap->nodes[right],
				heap->nodes[left], heap->scheduler))
			min_child = right;
		else
			min_child = left;
		if (has_priority(heap->nodes[min_child], heap->nodes[idx],
				heap->scheduler))
		{
			swap_nodes(&heap->nodes[idx], &heap->nodes[min_child]);
			idx = min_child;
		}
		else
			break ;
	}
}
