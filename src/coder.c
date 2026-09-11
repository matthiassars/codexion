/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:34:42 by msars             #+#    #+#             */
/*   Updated: 2026/09/11 17:08:40 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	acquire_dongles(t_cdxn *cdxn, t_coder *coder)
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
	dongle_to_coder(cdxn, coder->dongle1, coder);
	dongle_to_coder(cdxn, coder->dongle2, coder);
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

static void	release_dongle(t_cdxn *cdxn, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->lock);
	dongle->coder = NULL;
	dongle->cooling_down = 1;
	dongle->cooled_down_time = get_time(cdxn) + cdxn->cooldown_time;
	pthread_cond_broadcast(&dongle->wakeup_cond);
	pthread_mutex_unlock(&dongle->lock);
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
