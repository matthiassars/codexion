/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/31 20:41:17 by msars             #+#    #+#             */
/*   Updated: 2026/09/03 10:56:08 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	is_burned_out(int id, t_cdxn *cdxn)
{
	return (get_time(cdxn) - cdxn->coders[id].last_compile_start
		>= cdxn->burnout_time);
}

// add pthread_mutex_lock pthread_mutex_unlock
void	*monitor_routine(void *arg)
{
	t_cdxn	*cdxn;
	int		is_finished;
	int		i;

	cdxn = arg;
	while (1)
	{
		pthread_mutex_lock(&cdxn->monitor_lock);
		is_finished = 1;
		i = 0;
		while (i < cdxn->n_coders)
		{
			if (is_burned_out(i, cdxn))
			{
				log_coder(cdxn->coders + i, "is burned out", cdxn);
				break ;
			}
			if (cdxn->coders[i].n_compiles < cdxn->n_compiles_req)
			{
				is_finished = 0;
				break ;
			}
			i++;
		}
		if (is_finished)
		{
			cdxn->is_finished = 1;
			pthread_mutex_unlock(&cdxn->monitor_lock);
			return (NULL);
		}
		pthread_mutex_unlock(&cdxn->monitor_lock);
		usleep(1000);
	}
}
