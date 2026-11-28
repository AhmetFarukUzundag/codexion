/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: auzundag <auzundag@student.42istanbul.com.tr  + +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 11:27:40 by auzundag          #+#    #+#             */
/*   Updated: 2026/11/28 11:27:49 by auzundag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEAP_H
# define HEAP_H

# include "args.h"
# include <stdlib.h>

typedef struct s_heap_node
{
	int			coder_id;
	long		arrival_order;
	long		deadline;
}				t_heap_node;

typedef struct s_heap
{
	t_heap_node	*nodes;
	int			capacity;
	int			size;
	t_scheduler	scheduler;
}				t_heap;

int				heap_init(t_heap *heap, int capacity, t_scheduler scheduler);
void			heap_destroy(t_heap *heap);
int				heap_push(t_heap *heap, t_heap_node node);
int				heap_pop(t_heap *heap, t_heap_node *out);
int				heap_peek(const t_heap *heap, t_heap_node *out);
void			heap_sift_down(t_heap *heap, int idx);
void			heap_sift_up(t_heap *heap, int idx);

#endif
