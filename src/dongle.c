/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 11:03:16 by msars             #+#    #+#             */
/*   Updated: 2026/09/08 22:38:44 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	enqueue_for_dongle(t_cdxn *cdxn, t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->lock);
	if (cdxn->scheduler_type == FIFO)
		queue_push(dongle->queue, coder);
	else
		queue_push_priority(dongle->queue, coder, cmp_coders);
	pthread_cond_broadcast(&dongle->wakeup_cond);
	pthread_mutex_unlock(&dongle->lock);
}

void	wait_for_dongle(t_cdxn *cdxn, t_dongle *dongle, t_coder *coder)
{
	time_t	remaining;

	pthread_mutex_lock(&dongle->lock);
	while ((dongle->queue[0] != coder || dongle->in_use)
		&& !is_finished(cdxn))
		pthread_cond_wait(&dongle->wakeup_cond, &dongle->lock);
	remaining = dongle->cooled_down_time - get_time(cdxn);
	pthread_mutex_unlock(&dongle->lock);
	if (remaining > 0 && !is_finished(cdxn))
		usleep(remaining * 1000);
}

void	take_dongle(t_cdxn *cdxn, t_dongle *dongle, t_coder *coder)
{
	pthread_mutex_lock(&dongle->lock);
	dongle->in_use = 1;
	pthread_mutex_unlock(&dongle->lock);
	log_coder(cdxn, coder, "has taken a dongle");
}

void	release_dongle(t_cdxn *cdxn, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->lock);
	queue_pop(dongle->queue);
	dongle->in_use = 0;
	dongle->cooled_down_time = get_time(cdxn) + cdxn->cooldown_time;
	pthread_cond_broadcast(&dongle->wakeup_cond);
	pthread_mutex_unlock(&dongle->lock);
}
