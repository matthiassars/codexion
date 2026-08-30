/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:03:05 by msars             #+#    #+#             */
/*   Updated: 2026/08/30 10:07:22 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <time.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>

# define CLOCK CLOCK_MONOTONIC

typedef struct timespec	t_timespec;

typedef enum e_scheduler
{
	FIFO,
	EDF
}	t_scheduler;

typedef enum e_activity
{
	BE_BORED,
	COMPILE,
	DEBUG,
	REFACTOR
}	t_activity;

typedef enum e_status
{
	READY,
	PLUGGED,
	COOLDOWN
}	t_status;

typedef struct s_coder
{
	t_activity	activity;
	int			time;
	int			n_compiles;
}	t_coder;

typedef struct s_dongle
{
	t_status	status;
	int			time;
}	t_dongle;

typedef struct s_codexion
{
	time_t		time0;
	int			n_coders;
	int			burnout_time;
	int			compile_time;
	int			debug_time;
	int			refactor_time;
	int			n_compiles_req;
	int			cooldown_time;
	t_scheduler	scheduler;
	t_coder		*coders;
	t_dongle	*dongles;
}	t_codexion;

int		strings_are_numeric(int n, char **strings);
time_t	get_time(void);

#endif
