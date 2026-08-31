/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:02:57 by msars             #+#    #+#             */
/*   Updated: 2026/08/31 15:55:20 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	parse_inputs(int argc, char **argv, t_cdxn *cdxn)
{
	memset(cdxn, 0, sizeof(t_cdxn));
	if (argc != 9 || !strings_are_numeric(7, argv + 1))
		return (1);
	cdxn->n_coders = atoi(argv[1]);
	cdxn->burnout_time = atoi(argv[2]);
	cdxn->compile_time = atoi(argv[3]);
	cdxn->debug_time = atoi(argv[4]);
	cdxn->refactor_time = atoi(argv[5]);
	cdxn->n_compiles_req = atoi(argv[6]);
	cdxn->cooldown_time = atoi(argv[7]);
	if (strcmp(argv[8], "fifo") == 0)
		cdxn->scheduler_type = FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		cdxn->scheduler_type = EDF;
	else
		return (1);
	return (0);
}

int	init_coders_dongles(t_cdxn *cdxn)
{
	int		i;

	cdxn->coders = malloc(cdxn->n_coders * sizeof(t_coder));
	cdxn->dongles = malloc(cdxn->n_coders * sizeof(t_dongle));
	if (!cdxn->coders || !cdxn->dongles)
		return (1);
	memset(cdxn->coders, 0, cdxn->n_coders * sizeof(t_coder));
	memset(cdxn->dongles, 0, cdxn->n_coders * sizeof(t_dongle));
	cdxn->time0 = get_clock();
	if (cdxn->time0 < 0)
		return (1);
	i = 0;
	while (i < cdxn->n_coders)
	{
		cdxn->coders[i].id = i;
		cdxn->dongles[i].id = i;
		cdxn->coders[i].time = cdxn->time0;
		cdxn->dongles[i].time = cdxn->time0;
		cdxn->coders[i].cdxn = cdxn;
		i++;
	}
	return (0);
}

void	create_threads(t_cdxn *cdxn)
{
	int	i;

	i = 0;
	while (i < cdxn->n_coders)
	{
		pthread_create(&cdxn->coders[i].thread, NULL, coder_routine,
			cdxn->coders + i);
		i++;
	}
}

void	join_threads(t_cdxn *cdxn)
{
	int	i;

	i = 0;
	while (i < cdxn->n_coders)
	{
		pthread_join(cdxn->coders[0].thread, NULL);
		i++;
	}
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

int	main(int argc, char **argv)
{
	t_cdxn	cdxn;

	if (parse_inputs(argc, argv, &cdxn) != 0
		|| init_coders_dongles(&cdxn) != 0)
	{
		fprintf(stderr, "Error\n");
		free_coders_dongles(&cdxn);
		return (1);
	}
	create_threads(&cdxn);
	join_threads(&cdxn);
	free_coders_dongles(&cdxn);
	return (0);
}
