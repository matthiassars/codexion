/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 16:11:39 by msars             #+#    #+#             */
/*   Updated: 2026/09/15 19:19:25 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	cmp_coders(t_coder *coder1, t_coder *coder2)
{
	t_coder_data	coder1_d;
	t_coder_data	coder2_d;

	pthread_mutex_lock(&coder1->lock);
	coder1_d = coder1->data;
	pthread_mutex_unlock(&coder1->lock);
	pthread_mutex_lock(&coder2->lock);
	coder2_d = coder2->data;
	pthread_mutex_unlock(&coder2->lock);
	if (coder1_d.burnout_deadline == coder2_d.burnout_deadline)
	{
		if (coder1_d.n_compilations == coder2_d.n_compilations)
			return (coder1->id % 2 != 0);
		return (coder1_d.n_compilations < coder2_d.n_compilations);
	}
	return (coder1_d.burnout_deadline < coder2_d.burnout_deadline);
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

void	enqueue_dongle(t_cdxn *cdxn, t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->lock);
	if (cdxn->scheduler_type == FIFO)
		queue_push_fifo(dongle->queue, coder);
	else
		queue_push_edf(dongle->queue, coder);
	pthread_cond_broadcast(&dongle->wakeup_cond);
	pthread_mutex_unlock(&dongle->lock);
}
