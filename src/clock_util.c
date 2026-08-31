/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clock_util.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:02:52 by msars             #+#    #+#             */
/*   Updated: 2026/08/30 17:48:31 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

time_t	get_clock_time(void)
{
	t_timespec	ts;

	if (clock_gettime(CLOCK, &ts) != 0)
		return (-1);
	return (ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}

time_t	get_time(t_codexion *codexion)
{
	return (get_clock_time() - codexion->time0);
}


