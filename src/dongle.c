/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 11:03:16 by msars             #+#    #+#             */
/*   Updated: 2026/09/05 19:35:40 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	enqueue_for_dongle(t_cdxn *cdxn, t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->lock);
	if (cdxn->scheduler_type == FIFO)
		enqueue(dongle->queue, coder);
	else
		enqueue_priority(dongle->queue, coder, cmp_coders);
	pthread_cond_broadcast(&dongle->queue_changed);
	pthread_mutex_unlock(&dongle->lock);
}

static void	wait_for_dongle(t_cdxn *cdxn, t_dongle *dongle, t_coder *coder)
{
	pthread_mutex_lock(&dongle->lock);
	while (dongle->queue[0] != coder && !cdxn->is_finished)
		pthread_cond_wait(&dongle->queue_changed, &dongle->lock);
	pthread_mutex_unlock(&dongle->lock);
}

void	acquire_dongles(t_cdxn *cdxn, t_coder *coder)
{
	if (coder->id % 2 == 0)
	{
		enqueue_for_dongle(cdxn, coder, coder->dongle_l);
		enqueue_for_dongle(cdxn, coder, coder->dongle_r);
	}
	else
	{
		enqueue_for_dongle(cdxn, coder, coder->dongle_r);
		enqueue_for_dongle(cdxn, coder, coder->dongle_l);
	}
	wait_for_dongle(cdxn, coder->dongle_l, coder);
	log_coder(cdxn, coder, "has taken a dongle");
	wait_for_dongle(cdxn, coder->dongle_r, coder);
	log_coder(cdxn, coder, "has taken a dongle");
}

void	release_dongle(t_cdxn *cdxn, t_coder *coder, t_dongle *dongle)
{
	(void)cdxn;
	(void)coder;
	pthread_mutex_lock(&dongle->lock);
	pop(dongle->queue);
	pthread_cond_broadcast(&dongle->queue_changed);
	pthread_mutex_unlock(&dongle->lock);
}
