/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 11:03:16 by msars             #+#    #+#             */
/*   Updated: 2026/09/05 18:48:40 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	enqueue_dongle(t_cdxn *cdxn, t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->lock);
	if (cdxn->scheduler_type == FIFO)
		enqueue(dongle->queue, coder);
	else
		enqueue_priority(dongle->queue, coder, cmp_coders);
	pthread_mutex_unlock(&dongle->lock);
}

void	acquire_dongles(t_cdxn *cdxn, t_coder *coder)
{
	if (coder->id % 2 == 0)
	{
		enqueue_dongle(cdxn, coder, coder->dongle_l);
		enqueue_dongle(cdxn, coder, coder->dongle_r);
	}
	else
	{
		enqueue_dongle(cdxn, coder, coder->dongle_r);
		enqueue_dongle(cdxn, coder, coder->dongle_l);
	}
	while (coder->dongle_l->queue[0] != coder
		&& coder->dongle_r->queue[0] != coder)
		;
	log_coder(cdxn, coder, "has taken a dongle");
	while (coder->dongle_l->queue[0] != coder
		|| coder->dongle_r->queue[0] != coder)
		;
	log_coder(cdxn, coder, "has taken a dongle");
}

void	release_dongle(t_cdxn *cdxn, t_coder *coder, t_dongle *dongle)
{
	(void)cdxn;
	(void)coder;
	pthread_mutex_lock(&dongle->lock);
	pop(dongle->queue);
	pthread_mutex_unlock(&dongle->lock);
}

// static void	acquire_dongle(t_cdxn *cdxn, t_coder *coder, t_dongle *dongle)
// {
// 	pthread_mutex_lock(&dongle->lock);
// 	while (dongle->coder != coder && !cdxn->is_finished)
// 	{
// 		if (!dongle->coder)
// 		{
// 			dongle->coder = coder;
// 			log_coder(cdxn, coder, "has taken a dongle");
// 		}
// 	}
// 	pthread_mutex_unlock(&dongle->lock);
// }

// void	release_dongle(t_cdxn *cdxn, t_dongle *dongle)
// {
// 	dongle->coder = NULL;
// 	dongle->last_compile_finish = get_time(cdxn);
// }
