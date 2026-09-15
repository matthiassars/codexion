/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 11:03:16 by msars             #+#    #+#             */
/*   Updated: 2026/09/15 10:59:38 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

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

static int	get_dongle_is_available(t_dongle *dongle, t_coder *coder)
{
	return (dongle->queue[0] == coder && dongle->coder == NULL
		&& is_passed(&dongle->cooled_down_time));
}

static void	wait_for_dongle(t_cdxn *cdxn, t_dongle *dongle, t_coder *coder)
{
	pthread_mutex_lock(&dongle->lock);
	while ((!(get_dongle_is_available(dongle, coder)
				&& coder->dongle1 != coder->dongle2) && !get_is_finished(cdxn)))
		pthread_cond_timedwait(&dongle->wakeup_cond,
			&dongle->lock, &dongle->cooled_down_time);
	pthread_mutex_unlock(&dongle->lock);
}

static void	take_dongle(t_cdxn *cdxn, t_dongle *dongle)
{
	if (get_is_finished(cdxn))
		return ;
	dongle->coder = queue_pop(dongle->queue);
	log_message(cdxn, dongle->coder, "has taken a dongle");
}

void	acquire_dongles(t_cdxn *cdxn, t_coder *coder)
{
	int	has_dongles;

	has_dongles = 0;
	while (!has_dongles && !get_is_finished(cdxn))
	{
		wait_for_dongle(cdxn, coder->dongle1, coder);
		wait_for_dongle(cdxn, coder->dongle2, coder);
		if (coder->dongle1 == coder->dongle2)
			return ;
		pthread_mutex_lock(&coder->dongle1->lock);
		pthread_mutex_lock(&coder->dongle2->lock);
		if (get_dongle_is_available(coder->dongle1, coder)
			&& get_dongle_is_available(coder->dongle2, coder))
		{
			take_dongle(cdxn, coder->dongle1);
			take_dongle(cdxn, coder->dongle2);
			has_dongles = 1;
		}
		pthread_mutex_unlock(&coder->dongle1->lock);
		pthread_mutex_unlock(&coder->dongle2->lock);
	}
}

void	release_dongle(t_cdxn *cdxn, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->lock);
	dongle->coder = NULL;
	set_deadline(&dongle->cooled_down_time, cdxn->cooldown_time);
	pthread_cond_broadcast(&dongle->wakeup_cond);
	pthread_mutex_unlock(&dongle->lock);
}
