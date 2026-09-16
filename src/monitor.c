/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/31 20:41:17 by msars             #+#    #+#             */
/*   Updated: 2026/09/16 11:39:02 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	check_if_finished(t_cdxn *cdxn)
{
	int	i;
	int	finished;

	finished = 1;
	i = 0;
	while (i < cdxn->n_coders)
	{
		pthread_mutex_lock(&cdxn->coders[i].lock);
		if (cdxn->coders[i].data.burnout_deadline < get_time(cdxn))
		{
			pthread_mutex_unlock(&cdxn->coders[i].lock);
			log_message(cdxn, cdxn->coders + i, "is burned out");
			return (1);
		}
		if (cdxn->coders[i].data.n_compilations < cdxn->n_compilations_req)
			finished = 0;
		pthread_mutex_unlock(&cdxn->coders[i].lock);
		i++;
	}
	return (finished);
}

static void	broadcast_coders_dongles(t_cdxn *cdxn)
{
	int	i;

	i = 0;
	while (i < cdxn->n_coders)
	{
		pthread_mutex_lock(&cdxn->coders[i].lock);
		pthread_cond_broadcast(&cdxn->coders[i].wakeup_cond);
		pthread_mutex_unlock(&cdxn->coders[i].lock);
		pthread_mutex_lock(&cdxn->dongles[i].lock);
		pthread_cond_broadcast(&cdxn->dongles[i].wakeup_cond);
		pthread_mutex_unlock(&cdxn->dongles[i].lock);
		i++;
	}
}

int	get_is_finished(t_cdxn *cdxn)
{
	int	is_finished;

	pthread_mutex_lock(&cdxn->finished_lock);
	is_finished = cdxn->is_finished;
	pthread_mutex_unlock(&cdxn->finished_lock);
	return (is_finished);
}

void	*monitor_routine(void *arg)
{
	t_cdxn	*cdxn;

	cdxn = arg;
	while (1)
	{
		if (check_if_finished(cdxn))
		{
			pthread_mutex_lock(&cdxn->finished_lock);
			cdxn->is_finished = 1;
			pthread_mutex_unlock(&cdxn->finished_lock);
			broadcast_coders_dongles(cdxn);
			return (NULL);
		}
		usleep(1000);
	}
}
