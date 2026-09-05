/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:34:42 by msars             #+#    #+#             */
/*   Updated: 2026/09/05 18:54:41 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_coder(t_cdxn *cdxn, t_coder *coder, char *str)
{
	pthread_mutex_lock(&cdxn->log_lock);
	if (!cdxn->is_finished)
		printf("%ld %d %s\n", get_time(cdxn), coder->id + 1, str);
	pthread_mutex_unlock(&cdxn->log_lock);
}

time_t	burnout_deadline(t_coder *coder)
{
	t_cdxn	*cdxn;

	cdxn = coder->cdxn;
	return (coder->last_compile_start + cdxn->burnout_time);
}

int	cmp_coders(void *data1, void *data2)
{
	t_coder	*coder1;
	t_coder	*coder2;

	coder1 = data1;
	coder2 = data2;
	if (burnout_deadline(coder1) == burnout_deadline(coder2))
		return (coder1->id % 2);
	return (burnout_deadline(coder1) < burnout_deadline(coder2));
}

void	*coder_routine(void *arg)
{
	t_coder		*coder;
	t_cdxn		*cdxn;

	coder = arg;
	cdxn = coder->cdxn;
	while (!cdxn->is_finished)
	{
		coder->is_working = 0;
		acquire_dongles(cdxn, coder);
		coder->is_working = 1;
		coder->last_compile_start = get_time(cdxn);
		log_coder(cdxn, coder, "is compiling");
		usleep(cdxn->compile_time * 1000);
		coder->n_compiles++;
		release_dongle(cdxn, coder, coder->dongle_l);
		release_dongle(cdxn, coder, coder->dongle_r);
		log_coder(cdxn, coder, "is debugging");
		usleep(cdxn->refactor_time * 1000);
		log_coder(cdxn, coder, "is refactoring");
		usleep(cdxn->debug_time * 1000);
	}
	return (NULL);
}
