/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:34:42 by msars             #+#    #+#             */
/*   Updated: 2026/08/31 15:56:36 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// void	take_dongle(t_coder *coder, t_dongle *dongle, t_cdxn *cdxn)
// {
// 	dongle->coder = coder;
// 	printf("%ld Coder %d has taken a dongle.\n", get_time(cdxn), coder->id);
// }

// void	try_to_take_dongle(t_coder *coder, t_cdxn *cdxn)
// {
// 	t_dongle	*dongle_l;
// 	t_dongle	*dongle_r;

// 	if (coder->id == 0)
// 		dongle_l = cdxn->dongles + cdxn->n_coders - 1;
// 	else
// 		dongle_l = cdxn->dongles + coder->id - 1;
// 	dongle_r = cdxn->dongles + coder->id;
// 	if (!dongle_l->coder)
// 		take_dongle(coder, dongle_l, cdxn);
// 	if (!dongle_r->coder)
// 		take_dongle(coder, dongle_r, cdxn);
// 	if (dongle_l->coder == coder && dongle_r->coder == coder)
// 	{
// 		dongle_l->time = get_time(cdxn);
// 		dongle_r->time = get_time(cdxn);
// 		coder->time = get_time(cdxn);
// 		coder->activity = COMPILE;
// 		printf("%ld Coder %d is compiling.\n", get_time(cdxn), coder->id);
// 	}
// }

void	*coder_routine(void *arg)
{
	t_coder		*coder;
	t_cdxn		*cdxn;

	coder = (t_coder *)arg;
	cdxn = (t_cdxn *)coder->cdxn;
	while (!cdxn->is_finished)
	{
		// try_to_take_dongle(coder, coder->cdxn);
		printf("%ld %d has taken a dongle.\n", get_time(cdxn), coder->id);
		printf("%ld %d has taken a dongle.\n", get_time(cdxn), coder->id);
		coder->time = get_time(cdxn);
		printf("%ld %d is compiling.\n", coder->time, coder->id);
		usleep(cdxn->compile_time);
		coder->n_compiles++;
		// release dongles and set dongle times (for cooldown)
		printf("%ld %d is debugging.\n", coder->time, coder->id);
		usleep(cdxn->refactor_time);
		printf("%ld %d is refactoring.\n", coder->time, coder->id);
	}
	return (NULL);
}
