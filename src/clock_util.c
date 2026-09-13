/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clock_util.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:02:52 by msars             #+#    #+#             */
/*   Updated: 2026/09/13 15:25:11 by msars            ###   ########.fr       */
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

void	ts_set_deadline(t_timespec *ts, int duration)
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

int	is_passed(t_timespec *ts)
{
	t_timespec	now;

	clock_gettime(CLOCK_REALTIME, &now);
	return (ts->tv_sec < now.tv_sec
		|| (ts->tv_sec == now.tv_sec && ts->tv_nsec < now.tv_nsec));
}
