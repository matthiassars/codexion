/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clock_util.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:02:52 by msars             #+#    #+#             */
/*   Updated: 2026/09/13 12:37:32 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

time_t	get_clock(void)
{
	t_timespec	ts;

	clock_gettime(CLOCK_REALTIME, &ts);
	return (ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}

time_t	get_time(t_cdxn *cdxn)
{
	return (get_clock() - cdxn->time0);
}

void	get_deadline_ts(struct timespec *ts, int duration)
{
	clock_gettime(CLOCK_REALTIME, ts);
	ts->tv_sec += duration / 1000;
	ts->tv_nsec += (duration % 1000) * 1000000L;
	if (ts->tv_nsec >= 1000000000L)
	{
		ts->tv_sec++;
		ts->tv_nsec -= 1000000000L;
	}
}
