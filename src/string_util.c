/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_util.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:03:01 by msars             #+#    #+#             */
/*   Updated: 2026/10/01 17:08:54 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	str_is_numeric(char *str)
{
	if (strlen(str) >= 9)
		return (0);
	while (*str)
	{
		if (*str < '0' || *str > '9')
			return (0);
		str++;
	}
	return (1);
}

int	strings_are_numeric(int n, char **strings)
{
	int	i;

	i = 0;
	while (i < n)
	{
		if (!str_is_numeric(strings[i]))
			return (0);
		i++;
	}
	return (1);
}
