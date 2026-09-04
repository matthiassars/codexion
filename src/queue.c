/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 16:11:39 by msars             #+#    #+#             */
/*   Updated: 2026/09/03 17:46:13 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	enqueue(t_coder **queue, t_coder *coder)
{
	t_cdxn	cdxn;

	if (queue[0])
	{
		if (cmp_coders(queue[0], coder))
			queue[1] = coder;
		else
		{
			queue[1] = queue[0];
			queue[0] = coder;
		}
	}
	else
		queue[0] = coder;
}

t_coder	*pop(t_coder **queue)
{
	t_coder	*coder;

	coder = queue[0];
	queue[0] = queue[1];
	queue[1] = NULL;
	return (coder);
}
