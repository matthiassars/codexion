/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:34:42 by msars             #+#    #+#             */
/*   Updated: 2026/09/15 19:19:25 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	reset_burnout_deadline(t_cdxn *cdxn, t_coder *coder)
{
	pthread_mutex_lock(&coder->lock);
	coder->data.burnout_deadline = get_time(cdxn) + cdxn->burnout_time;
	pthread_mutex_unlock(&coder->lock);
}

static void	incr_n_compilations(t_coder *coder)
{
	pthread_mutex_lock(&coder->lock);
	coder->data.n_compilations++;
	pthread_mutex_unlock(&coder->lock);
}

static void	do_thing(t_cdxn *cdxn, t_coder *coder, char *thing, time_t duration)
{
	t_timespec	time_done;
	int			is_done;

	if (get_is_finished(cdxn))
		return ;
	set_deadline(&time_done, duration);
	log_message(cdxn, coder, thing);
	pthread_mutex_lock(&coder->lock);
	is_done = 0;
	while (!is_done && !get_is_finished(cdxn))
		is_done = pthread_cond_timedwait(
				&coder->wakeup_cond, &coder->lock, &time_done);
	pthread_mutex_unlock(&coder->lock);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	t_cdxn	*cdxn;

	coder = arg;
	cdxn = coder->cdxn;
	while (!get_is_finished(cdxn))
	{
		acquire_dongles(cdxn, coder);
		reset_burnout_deadline(cdxn, coder);
		do_thing(cdxn, coder, "is compiling", cdxn->compile_time);
		incr_n_compilations(coder);
		release_dongle(cdxn, coder->dongle1);
		release_dongle(cdxn, coder->dongle2);
		do_thing(cdxn, coder, "is debugging", cdxn->debug_time);
		do_thing(cdxn, coder, "is refactoring", cdxn->refactor_time);
		enqueue_dongle(cdxn, coder, coder->dongle1);
		enqueue_dongle(cdxn, coder, coder->dongle2);
	}
	return (NULL);
}
