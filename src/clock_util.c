/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clock_util.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:02:52 by msars             #+#    #+#             */
/*   Updated: 2026/09/01 11:54:15 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// return the system clock time in milliseconds
time_t	get_clock(void)
{
	t_timespec	ts;

	if (clock_gettime(CLOCK, &ts) != 0)
		return (-1);
	return (ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}

// return the time since simulation
time_t	get_time(t_cdxn *cdxn)
{
	return (get_clock() - cdxn->time0);
}
