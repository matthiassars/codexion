/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:03:05 by msars             #+#    #+#             */
/*   Updated: 2026/09/06 21:38:24 by msars            ###   ########.fr       */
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
	void			*coder;
	time_t			cooled_down_time;
	pthread_mutex_t	lock;
	pthread_cond_t	queue_changed;
}	t_dongle;

typedef struct s_coder_data
{
	time_t			burnout_deadline;
	int				is_working;
	int				n_compiles;	
}	t_coder_data;

typedef struct s_coder
{
	int				id;
	t_coder_data	data;
	t_dongle		*dongle_l;
	t_dongle		*dongle_r;
	void			*cdxn;
	pthread_t		thread;
	pthread_mutex_t	lock;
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
	pthread_mutex_t		log_lock;
	pthread_mutex_t		finished_lock;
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
void	log_coder(t_cdxn *cdxn, t_coder *coder, char *str);
int		cmp_coders(void *coder1, void *coder2);
void	*coder_routine(void *arg);

// queue
void	queue_push(void **queue, void *value);
void	queue_push_priority(void **queue, void *value,
			int (*cmp)(void *, void *));
void	*queue_pop(void **queue);

// dongle
void	enqueue_for_dongle(t_cdxn *cdxn, t_coder *coder, t_dongle *dongle);
void	wait_for_dongle(t_cdxn *cdxn, t_dongle *dongle, t_coder *coder);
void	acquire_dongles(t_cdxn *cdxn, t_coder *coder);
void	release_dongle(t_cdxn *cdxn, t_dongle *dongle);

// monitor
int		is_finished(t_cdxn *cdxn);
void	set_finished(t_cdxn *cdxn);
void	*monitor_routine(void *arg);

#endif
