/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 11:03:16 by msars             #+#    #+#             */
/*   Updated: 2026/09/09 14:50:46 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	dongles_available(t_coder *coder)
{
	int	dongle1_available;
	int	dongle2_available;

	pthread_mutex_lock(&coder->dongle1->lock);
	dongle1_available = coder->dongle1->queue[0] == coder && coder->dongle1->coder == NULL && coder->dongle1->cooled_down;
	pthread_mutex_unlock(&coder->dongle1->lock);
	pthread_mutex_lock(&coder->dongle2->lock);
	dongle2_available = coder->dongle2->queue[0] == coder && coder->dongle2->coder == NULL && coder->dongle2->cooled_down;
	pthread_mutex_unlock(&coder->dongle2->lock);
	return (dongle1_available && dongle1_available);
}

void	check_dongles_cooled_down(t_cdxn *cdxn)
{
	int	i;
	int	cooled_down;

	i = 0;
	while (i < cdxn->n_coders)
	{
		pthread_mutex_lock(&cdxn->dongles[i].lock);
		cooled_down = cdxn->dongles[i].cooled_down_time <= get_time(cdxn);
		if (cooled_down != cdxn->dongles[i].cooled_down)
			pthread_cond_broadcast(&cdxn->dongles[i].wakeup_cond);
		cdxn->dongles[i].cooled_down = cooled_down;
		pthread_mutex_unlock(&cdxn->dongles[i].lock);
		i++;
	}
}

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
	pthread_mutex_lock(&dongle->lock);
	while ((dongle->queue[0] != coder || dongle->coder
			|| !dongle->cooled_down)
		&& !is_finished(cdxn))
		pthread_cond_wait(&dongle->wakeup_cond, &dongle->lock);
	pthread_mutex_unlock(&dongle->lock);
}

void	dongle_to_coder(t_cdxn *cdxn, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->lock);
	while (dongle->queue[0] == dongle->coder && !is_finished(cdxn))
		pthread_cond_wait(&dongle->wakeup_cond, &dongle->lock);
	dongle->coder = queue_pop(dongle->queue);
	pthread_mutex_unlock(&dongle->lock);
	log_coder(cdxn, dongle->coder, "has taken a dongle");
}

void	release_dongle(t_cdxn *cdxn, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->lock);
	dongle->coder = NULL;
	dongle->cooled_down = 0;
	dongle->cooled_down_time = get_time(cdxn) + cdxn->cooldown_time;
	pthread_cond_broadcast(&dongle->wakeup_cond);
	pthread_mutex_unlock(&dongle->lock);
}
