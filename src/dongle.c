/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 11:03:16 by msars             #+#    #+#             */
/*   Updated: 2026/09/03 10:59:29 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	acquire_dongle(t_coder *coder, t_dongle *dongle, t_cdxn *cdxn)
{
	pthread_mutex_lock(&dongle->lock);
	while (dongle->coder != coder && !cdxn->is_finished)
	{
		if (!dongle->coder)
		{
			dongle->coder = coder;
			log_coder(coder, "has taken a dongle", cdxn);
		}
	}
	pthread_mutex_unlock(&dongle->lock);
}

void	acquire_dongles(t_coder *coder, t_cdxn *cdxn)
{
	if (coder->id % 2 == 0)
	{
		acquire_dongle(coder, coder->dongle_l, cdxn);
		acquire_dongle(coder, coder->dongle_r, cdxn);
	}
	else
	{
		acquire_dongle(coder, coder->dongle_r, cdxn);
		acquire_dongle(coder, coder->dongle_l, cdxn);
	}
}

void	release_dongle(t_dongle *dongle, t_cdxn *cdxn)
{
	dongle->coder = NULL;
	dongle->last_compile_finish = get_time(cdxn);
}
