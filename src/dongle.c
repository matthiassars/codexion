/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 11:03:16 by msars             #+#    #+#             */
/*   Updated: 2026/09/05 17:31:29 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	enqueue_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->lock);
	enqueue(dongle->queue, coder);
	pthread_mutex_unlock(&dongle->lock);
}

void	acquire_dongles(t_coder *coder)
{
	if (coder->id % 2 == 0)
	{
		enqueue_dongle(coder, coder->dongle_l);
		enqueue_dongle(coder, coder->dongle_r);
	}
	else
	{
		enqueue_dongle(coder, coder->dongle_r);
		enqueue_dongle(coder, coder->dongle_l);
	}
	while (coder->dongle_l->queue[0] != coder
		&& coder->dongle_r->queue[0] != coder
		&& coder->dongle_l->queue[0] != coder->dongle_r->queue[0])
		;
}

void	release_dongle(t_cdxn *cdxn, t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->lock);
	pop(dongle->queue);
	log_coder(cdxn, coder, "has taken a dongle");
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
