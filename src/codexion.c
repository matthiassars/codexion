/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 11:11:17 by msars             #+#    #+#             */
/*   Updated: 2026/08/30 11:18:29 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	is_running(t_codexion *codexion)
{
	int	i;
	int	compiles_done;

	compiles_done = 1;
	i = 0;
	while (i < codexion->n_coders)
	{
		if (codexion->coders[i].activity == BE_BORED
			&& codexion->coders[i].time >= codexion->burnout_time)
			return (0);
		if (codexion->coders[i].n_compiles >= codexion->n_compiles_req)
			compiles_done = 0;
	}
	return (compiles_done);
}