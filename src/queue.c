/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 16:11:39 by msars             #+#    #+#             */
/*   Updated: 2026/09/12 11:31:42 by msars            ###   ########.fr       */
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

static int	cmp_coders(t_coder *coder1, t_coder *coder2)
{
	if (get_burnout_deadline(coder1) == get_burnout_deadline(coder2))
		return (coder1->id <= coder2->id);
	return (get_burnout_deadline(coder1) <= get_burnout_deadline(coder2));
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
		if (cmp_coders(queue[0], coder))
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
