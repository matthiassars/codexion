/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 12:11:14 by msars             #+#    #+#             */
/*   Updated: 2026/09/15 10:39:13 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_message(t_cdxn *cdxn, t_coder *coder, char *str)
{
	if (get_is_finished(cdxn))
		return ;
	pthread_mutex_lock(&cdxn->log_lock);
	printf("%ld %d %s\n", get_time(cdxn), coder->id + 1, str);
	pthread_mutex_unlock(&cdxn->log_lock);
}
