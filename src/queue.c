/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 16:11:39 by msars             #+#    #+#             */
/*   Updated: 2026/09/06 10:10:17 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	queue_push(void **queue, void *value)
{
	if (!queue[0])
		queue[0] = value;
	else
		queue[1] = value;
}

void	queue_push_priority(void **queue, void *value,
	int (*cmp)(void *, void *))
{
	if (!queue[0])
		queue[0] = value;
	else
	{
		if (cmp(queue[0], value))
			queue[1] = value;
		else
		{
			queue[1] = queue[0];
			queue[0] = value;
		}
	}
}

void	*queue_pop(void **queue)
{
	void	*value;

	value = queue[0];
	queue[0] = queue[1];
	queue[1] = NULL;
	return (value);
}
