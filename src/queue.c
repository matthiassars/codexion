/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 16:11:39 by msars             #+#    #+#             */
/*   Updated: 2026/09/05 17:37:11 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	enqueue(void **queue, void *data)
{
	if (queue[0])
		queue[1] = data;
	else
		queue[0] = data;
}

void	enqueue_priority(void **queue, void *data)
{
	if (queue[0])
		queue[1] = data;
	// {
	// 	if (cmp_coders(queue[0], coder))
	// 		queue[1] = coder;
	// 	else
	// 	{
	// 		queue[1] = queue[0];
	// 		queue[0] = coder;
	// 	}
	// }
	else
		queue[0] = data;
}

void	pop(void **queue)
{
	queue[0] = queue[1];
	queue[1] = NULL;
}
