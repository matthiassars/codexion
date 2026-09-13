/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 11:23:22 by msars             #+#    #+#             */
/*   Updated: 2026/09/13 12:07:15 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	init_mutex_cond(t_cdxn *cdxn)
{
	int	i;

	i = 0;
	while (i < cdxn->n_coders)
	{
		pthread_mutex_init(&cdxn->coders[i].lock, NULL);
		pthread_mutex_init(&cdxn->dongles[i].lock, NULL);
		pthread_cond_init(&cdxn->coders[i].wakeup_cond, NULL);
		pthread_cond_init(&cdxn->dongles[i].wakeup_cond, NULL);
		i++;
	}
	pthread_mutex_init(&cdxn->log_lock, NULL);
	pthread_mutex_init(&cdxn->finished_lock, NULL);
}

void	create_threads(t_cdxn *cdxn)
{
	int	i;

	i = 0;
	while (i < cdxn->n_coders)
	{
		cdxn->coders[i].data.burnout_deadline
			= get_time(cdxn) + cdxn->burnout_time;
		pthread_create(&cdxn->coders[i].thread, NULL,
			coder_routine, cdxn->coders + i);
		i++;
	}
	pthread_create(&cdxn->monitor_tread, NULL, monitor_routine, cdxn);
}

void	join_threads(t_cdxn *cdxn)
{
	int	i;

	i = 0;
	while (i < cdxn->n_coders)
	{
		pthread_join(cdxn->coders[i].thread, NULL);
		i++;
	}
	pthread_join(cdxn->monitor_tread, NULL);
}

void	destroy_mutex_cond(t_cdxn *cdxn)
{
	int	i;

	i = 0;
	while (i < cdxn->n_coders)
	{
		pthread_mutex_destroy(&cdxn->coders[i].lock);
		pthread_mutex_destroy(&cdxn->dongles[i].lock);
		pthread_cond_destroy(&cdxn->coders[i].wakeup_cond);
		pthread_cond_destroy(&cdxn->dongles[i].wakeup_cond);
		i++;
	}
	pthread_mutex_destroy(&cdxn->log_lock);
	pthread_mutex_destroy(&cdxn->finished_lock);
}
