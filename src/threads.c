/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 11:23:22 by msars             #+#    #+#             */
/*   Updated: 2026/09/01 11:24:46 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	create_threads(t_cdxn *cdxn)
{
	int	i;

	i = 0;
	while (i < cdxn->n_coders)
	{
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
