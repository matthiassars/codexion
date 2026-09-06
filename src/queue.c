/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 16:11:39 by msars             #+#    #+#             */
/*   Updated: 2026/09/06 00:14:54 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	queue_push(void **queue, void *data)
{
	if (!queue[0])
		queue[0] = data;
	else
		queue[1] = data;
}

void	queue_push_priority(void **queue, void *data,
	int (*cmp)(void *, void *))
{
	if (!queue[0])
		queue[0] = data;
	else
	{
		if (cmp(queue[0], data))
			queue[1] = data;
		else
		{
			queue[1] = queue[0];
			queue[0] = data;
		}
	}
}

void	queue_pop(void **queue)
{
	queue[0] = queue[1];
	queue[1] = NULL;
}
