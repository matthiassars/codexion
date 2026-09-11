/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 11:03:16 by msars             #+#    #+#             */
/*   Updated: 2026/09/11 17:13:42 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	dongle_available(t_dongle *dongle, t_coder *coder)
{
	return (dongle->queue[0] == coder && dongle->coder == NULL
		&& !dongle->cooling_down);
}

int	dongles_available(t_coder *coder)
{
	int	dongle1_available;
	int	dongle2_available;

	pthread_mutex_lock(&coder->dongle1->lock);
	dongle1_available = dongle_available(coder->dongle1, coder);
	pthread_mutex_unlock(&coder->dongle1->lock);
	pthread_mutex_lock(&coder->dongle2->lock);
	dongle2_available = dongle_available(coder->dongle2, coder);
	pthread_mutex_unlock(&coder->dongle2->lock);
	return (dongle1_available && dongle2_available);
}

void	enqueue_for_dongle(t_cdxn *cdxn, t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->lock);
	if (cdxn->scheduler_type == FIFO)
		queue_push_fifo(dongle->queue, coder);
	else
		queue_push_edf(dongle->queue, coder);
	pthread_cond_broadcast(&dongle->wakeup_cond);
	pthread_mutex_unlock(&dongle->lock);
}

void	wait_for_dongle(t_cdxn *cdxn, t_dongle *dongle, t_coder *coder)
{
	pthread_mutex_lock(&dongle->lock);
	while (!dongle_available(dongle, coder) && !is_finished(cdxn))
		pthread_cond_wait(&dongle->wakeup_cond, &dongle->lock);
	pthread_mutex_unlock(&dongle->lock);
}

void	dongle_to_coder(t_cdxn *cdxn, t_dongle *dongle, t_coder *coder)
{
	pthread_mutex_lock(&dongle->lock);
	while (!dongle_available(dongle, coder) && !is_finished(cdxn))
		pthread_cond_wait(&dongle->wakeup_cond, &dongle->lock);
	if (!is_finished(cdxn))
	{
		dongle->coder = queue_pop(dongle->queue);
		log_coder(cdxn, dongle->coder, "has taken a dongle");
	}
	pthread_mutex_unlock(&dongle->lock);
}
