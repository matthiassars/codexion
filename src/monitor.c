/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/31 20:41:17 by msars             #+#    #+#             */
/*   Updated: 2026/09/05 22:30:31 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	is_finished(t_cdxn *cdxn)
{
	int				i;
	t_coder			*coder;
	t_coder_data	data;

	i = 0;
	while (i < cdxn->n_coders)
	{
		coder = cdxn->coders + i;
		pthread_mutex_lock(&coder->lock);
		data = coder->data;
		pthread_mutex_unlock(&coder->lock);
		if (!data.is_working && data.burnout_deadline <= get_time(cdxn))
		{
			log_coder(cdxn, cdxn->coders + i, "is burned out");
			return (1);
		}
		if (data.n_compiles < cdxn->n_compiles_req)
			return (0);
		i++;
	}
	return (1);
}

static void	broadcast_dongles(t_cdxn *cdxn)
{
	int	i;

	i = 0;
	while (i < cdxn->n_coders)
	{
		pthread_mutex_lock(&cdxn->dongles[i].lock);
		pthread_cond_broadcast(&cdxn->dongles[i].queue_changed);
		pthread_mutex_unlock(&cdxn->dongles[i].lock);
		i++;
	}
}

void	*monitor_routine(void *arg)
{
	t_cdxn	*cdxn;

	cdxn = arg;
	while (1)
	{
		pthread_mutex_lock(&cdxn->monitor_lock);
		if (is_finished(cdxn))
		{
			cdxn->is_finished = 1;
			pthread_mutex_unlock(&cdxn->monitor_lock);
			broadcast_dongles(cdxn);
			return (NULL);
		}
		pthread_mutex_unlock(&cdxn->monitor_lock);
		usleep(1000);
	}
}
