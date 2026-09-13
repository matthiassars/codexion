/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/31 20:41:17 by msars             #+#    #+#             */
/*   Updated: 2026/09/13 12:18:27 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	check_dongles_cooling_down(t_cdxn *cdxn)
{
	int	i;
	int	cooling_down;

	i = 0;
	while (i < cdxn->n_coders)
	{
		pthread_mutex_lock(&cdxn->dongles[i].lock);
		cooling_down = cdxn->dongles[i].cooled_down_time > get_time(cdxn);
		if (cooling_down != cdxn->dongles[i].cooling_down)
			pthread_cond_broadcast(&cdxn->dongles[i].wakeup_cond);
		cdxn->dongles[i].cooling_down = cooling_down;
		pthread_mutex_unlock(&cdxn->dongles[i].lock);
		i++;
	}
}

static int	check_if_finished(t_cdxn *cdxn)
{
	int				i;
	int				finished;
	t_coder			*coder;
	t_coder_data	coder_d;

	finished = 1;
	i = 0;
	while (i < cdxn->n_coders)
	{
		coder = cdxn->coders + i;
		pthread_mutex_lock(&coder->lock);
		coder_d = coder->data;
		pthread_mutex_unlock(&coder->lock);
		if (coder_d.burnout_deadline <= get_time(cdxn))
		{
			log_message(cdxn, cdxn->coders + i, "is burned out");
			return (1);
		}
		if (coder_d.n_compiles < cdxn->n_compiles_req)
			finished = 0;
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

int	get_if_finished(t_cdxn *cdxn)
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
		check_dongles_cooling_down(cdxn);
		usleep(1000);
	}
}
