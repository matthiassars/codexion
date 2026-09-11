/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 16:11:39 by msars             #+#    #+#             */
/*   Updated: 2026/09/11 12:55:04 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static time_t	get_burnout_deadline(t_coder *coder)
{
	time_t	deadline;

	pthread_mutex_lock(&coder->lock);
	deadline = coder->data.burnout_deadline;
	pthread_mutex_unlock(&coder->lock);
	return (deadline);
}

void	queue_push_fifo(t_coder **queue, t_coder *coder)
{
	if (!queue[0])
		queue[0] = coder;
	else
		queue[1] = coder;
}

void	queue_push_edf(t_coder **queue, t_coder *coder)
{
	if (!queue[0])
		queue[0] = coder;
	else
	{
		if (get_burnout_deadline(queue[0]) <= get_burnout_deadline(coder))
			queue[1] = coder;
		else
		{
			queue[1] = queue[0];
			queue[0] = coder;
		}
	}
}

t_coder	*queue_pop(t_coder **queue)
{
	t_coder	*coder;

	coder = queue[0];
	queue[0] = queue[1];
	queue[1] = NULL;
	return (coder);
}
