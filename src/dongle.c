/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 11:03:16 by msars             #+#    #+#             */
/*   Updated: 2026/09/03 16:17:46 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	acquire_dongle(t_cdxn *cdxn, t_coder *coder, t_dongle *dongle)
{
	while (dongle->coder != coder)
	{
		if (!dongle->coder)
		{
			dongle->coder = coder;
			log_coder(cdxn, coder, "has taken a dongle");
		}
	}
}

void	acquire_dongles(t_cdxn *cdxn, t_coder *coder)
{
	if (coder->id % 2 == 0)
	{
		acquire_dongle(cdxn, coder, coder->dongle_l);
		acquire_dongle(cdxn, coder, coder->dongle_r);
	}
	else
	{
		acquire_dongle(cdxn, coder, coder->dongle_r);
		acquire_dongle(cdxn, coder, coder->dongle_l);
	}
}

void	release_dongle(t_cdxn *cdxn, t_dongle *dongle)
{
	dongle->coder = NULL;
	dongle->last_compile_finish = get_time(cdxn);
}
