/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:03:05 by msars             #+#    #+#             */
/*   Updated: 2026/09/03 10:50:22 by msars            ###   ########.fr       */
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

typedef struct s_dongle
{
	int				id;
	void			*coder;
	time_t			last_compile_finish;
	pthread_mutex_t	lock;
}	t_dongle;

typedef struct s_coder
{
	int			id;
	pthread_t	thread;
	t_dongle	*dongle_l;
	t_dongle	*dongle_r;
	time_t		last_compile_start;
	int			n_compiles;
	void		*cdxn;
}	t_coder;

typedef struct s_cdxn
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
	int					is_finished;
	pthread_t			monitor_tread;
	pthread_mutex_t		monitor_lock;
	pthread_mutex_t		log_lock;
}	t_cdxn;

// string_util:
int		strings_are_numeric(int n, char **strings);

// clock_util:
time_t	get_clock(void);
time_t	get_time(t_cdxn *cdxn);

// threads:
void	create_threads(t_cdxn *cdxn);
void	join_threads(t_cdxn *cdxn);

// coder:
void	log_coder(t_coder *coder, char *str, t_cdxn *cdxn);
void	*coder_routine(void *arg);

// dongle:
void	acquire_dongles(t_coder *coder, t_cdxn *cdxn);
void	release_dongle(t_dongle *dongle, t_cdxn *cdxn);

// monitor:
void	*monitor_routine(void *arg);

#endif
