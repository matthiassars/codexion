/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:34:42 by msars             #+#    #+#             */
/*   Updated: 2026/09/09 14:52:37 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_coder(t_cdxn *cdxn, t_coder *coder, char *str)
{
	if (!is_finished(cdxn))
	{
		pthread_mutex_lock(&cdxn->log_lock);
		printf("%ld %d %s\n", get_time(cdxn), coder->id + 1, str);
		pthread_mutex_unlock(&cdxn->log_lock);
	}
}

int	cmp_coders(t_coder *coder1, t_coder *coder2)
{
	time_t	diff_burnout_deadline;

	if (coder1 == coder2)
		return (1);
	if (coder1->id < coder2->id)
	{
		pthread_mutex_lock(&coder1->lock);
		pthread_mutex_lock(&coder2->lock);
	}
	else
	{
		pthread_mutex_lock(&coder2->lock);
		pthread_mutex_lock(&coder1->lock);
	}
	diff_burnout_deadline
		= coder2->data.burnout_deadline - coder1->data.burnout_deadline;
	pthread_mutex_unlock(&coder1->lock);
	pthread_mutex_unlock(&coder2->lock);
	return (diff_burnout_deadline >= 0);
}

void	acquire_dongles(t_cdxn *cdxn, t_coder *coder)
{
	pthread_mutex_lock(&coder->lock);
	coder->data.is_working = 0;
	pthread_mutex_unlock(&coder->lock);
	enqueue_for_dongle(cdxn, coder, coder->dongle1);
	enqueue_for_dongle(cdxn, coder, coder->dongle2);
	while (!dongles_available(coder) && !is_finished(cdxn))
	{
		wait_for_dongle(cdxn, coder->dongle1, coder);
		wait_for_dongle(cdxn, coder->dongle2, coder);
	}
	dongle_to_coder(cdxn, coder->dongle1);
	dongle_to_coder(cdxn, coder->dongle2);
}

static void	compile(t_cdxn *cdxn, t_coder *coder)
{
	pthread_mutex_lock(&coder->lock);
	coder->data.is_working = 1;
	coder->data.burnout_deadline = get_time(cdxn) + cdxn->burnout_time;
	log_coder(cdxn, coder, "is compiling");
	pthread_mutex_unlock(&coder->lock);
	usleep(cdxn->compile_time * 1000);
	pthread_mutex_lock(&coder->lock);
	coder->data.n_compiles++;
	pthread_mutex_unlock(&coder->lock);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	t_cdxn	*cdxn;

	coder = arg;
	cdxn = coder->cdxn;
	while (!is_finished(cdxn))
	{
		acquire_dongles(cdxn, coder);
		compile(cdxn, coder);
		release_dongle(cdxn, coder->dongle1);
		release_dongle(cdxn, coder->dongle2);
		log_coder(cdxn, coder, "is debugging");
		usleep(cdxn->debug_time * 1000);
		log_coder(cdxn, coder, "is refactoring");
		usleep(cdxn->refactor_time * 1000);
	}
	return (NULL);
}
