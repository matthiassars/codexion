/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:03:05 by msars             #+#    #+#             */
/*   Updated: 2026/09/05 19:43:10 by msars            ###   ########.fr       */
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
	void			*queue[2];
	time_t			last_compile_finish;
	pthread_mutex_t	lock;
	pthread_cond_t	queue_changed;
}	t_dongle;

typedef struct s_coder
{
	int			id;
	pthread_t	thread;
	t_dongle	*dongle_l;
	t_dongle	*dongle_r;
	time_t		last_compile_start;
	int			is_working;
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

// string_util
int		strings_are_numeric(int n, char **strings);

// clock_util
time_t	get_clock(void);
time_t	get_time(t_cdxn *cdxn);

// threads
void	init_mutex_cond(t_cdxn *cdxn);
void	create_threads(t_cdxn *cdxn);
void	join_threads(t_cdxn *cdxn);
void	destroy_mutex_cond(t_cdxn *cdxn);

// coder
void	log_coder( t_cdxn *cdxn, t_coder *coder, char *str);
time_t	burnout_deadline(t_coder *coder);
int		cmp_coders(void *coder1, void *coder2);
void	*coder_routine(void *arg);

// queue
void	enqueue(void **queue, void *data);
void	enqueue_priority(void **queue, void *data, int (*cmp)(void *, void *));
void	pop(void **queue);

// dongle
void	acquire_dongles(t_cdxn *cdxn, t_coder *coder);
void	release_dongle(t_cdxn *cdxn, t_coder *coder, t_dongle *dongle);
// monitor
void	*monitor_routine(void *arg);

#endif
