/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:34:42 by msars             #+#    #+#             */
/*   Updated: 2026/09/01 11:52:10 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_coder(t_coder *coder, char *str, t_cdxn *cdxn)
{
	printf("%ld %d %s\n", get_time(cdxn), coder->id + 1, str);
}

void	*coder_routine(void *arg)
{
	t_coder		*coder;
	t_cdxn		*cdxn;

	coder = arg;
	cdxn = coder->cdxn;
	while (!cdxn->is_finished)
	{
		acquire_dongles(coder, cdxn);
		coder->last_compile_start = get_time(cdxn);
		log_coder(coder, "is compiling", cdxn);
		usleep(cdxn->compile_time * 1000);
		coder->n_compiles++;
		release_dongle(coder->dongle_l, cdxn);
		release_dongle(coder->dongle_r, cdxn);
		log_coder(coder, "is debugging", cdxn);
		usleep(cdxn->refactor_time * 1000);
		log_coder(coder, "is refactoring", cdxn);
		usleep(cdxn->debug_time * 1000);
	}
	return (NULL);
}
