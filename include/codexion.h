/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:03:05 by msars             #+#    #+#             */
/*   Updated: 2026/08/30 17:49:26 by msars            ###   ########.fr       */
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

typedef enum e_scheduler_type
{
	FIFO,
	EDF
}	t_scheduler_type;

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
	int			id;
	pthread_t	thread;
	t_activity	activity;
	int			time;
	int			n_compiles;
	void		*codexion;
}	t_coder;

typedef struct s_dongle
{
	int			id;
	pthread_t	thread;
	t_status	status;
	int			time;
}	t_dongle;

typedef struct s_codexion
{
	time_t				time0;
	int					n_coders;
	int					burnout_time;
	int					compile_time;
	int					debug_time;
	int					refactor_time;
	int					n_compiles_req;
	int					cooldown_time;
	t_scheduler_type	scheduler_type;
	t_coder				*coders;
	t_dongle			*dongles;
}	t_codexion;

int		strings_are_numeric(int n, char **strings);
time_t	get_clock_time(void);
time_t	get_time(t_codexion *codexion);
void	*coder_thread(void *arg);

#endif
