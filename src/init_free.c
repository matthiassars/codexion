/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_free.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 16:02:09 by msars             #+#    #+#             */
/*   Updated: 2026/09/13 17:30:17 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	assign_dongles(t_cdxn *cdxn, int idx)
{
	t_dongle	*dongle_l;
	t_dongle	*dongle_r;

	dongle_l = cdxn->dongles + idx;
	dongle_r = cdxn->dongles + ((idx + 1) % cdxn->n_coders);
	if (idx % 2 == 0)
	{
		cdxn->coders[idx].dongle1 = dongle_l;
		cdxn->coders[idx].dongle2 = dongle_r;
	}
	else
	{
		cdxn->coders[idx].dongle1 = dongle_r;
		cdxn->coders[idx].dongle2 = dongle_l;
	}
}

static void	init_queue(t_cdxn *cdxn, int idx)
{
	if (idx % 2 == 0)
	{
		cdxn->dongles[idx].queue[0] = cdxn->coders + idx;
		cdxn->dongles[idx].queue[1] = cdxn->coders + ((idx - 1
					+ cdxn->n_coders) % cdxn->n_coders);
	}
	else
	{
		cdxn->dongles[idx].queue[0] = cdxn->coders + ((idx - 1
					) % cdxn->n_coders);
		cdxn->dongles[idx].queue[1] = cdxn->coders + idx;
	}
}

int	init_coders_dongles(t_cdxn *cdxn)
{
	int	i;

	cdxn->coders = malloc(cdxn->n_coders * sizeof(t_coder));
	cdxn->dongles = malloc(cdxn->n_coders * sizeof(t_dongle));
	if (!cdxn->coders || !cdxn->dongles)
		return (1);
	memset(cdxn->coders, 0, cdxn->n_coders * sizeof(t_coder));
	memset(cdxn->dongles, 0, cdxn->n_coders * sizeof(t_dongle));
	cdxn->time0 = get_clock();
	i = 0;
	while (i < cdxn->n_coders)
	{
		cdxn->coders[i].id = i;
		cdxn->dongles[i].id = i;
		cdxn->coders[i].cdxn = cdxn;
		assign_dongles(cdxn, i);
		i++;
	}
	i = 0;
	while (i < cdxn->n_coders)
	{
		init_queue(cdxn, i);
		i++;
	}
	return (0);
}

void	free_coders_dongles(t_cdxn *cdxn)
{
	if (cdxn->coders)
		free(cdxn->coders);
	cdxn->coders = NULL;
	if (cdxn->dongles)
		free(cdxn->dongles);
	cdxn->dongles = NULL;
}
