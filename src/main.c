/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:02:57 by msars             #+#    #+#             */
/*   Updated: 2026/09/05 23:57:18 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	parse_input(int argc, char **argv, t_cdxn *cdxn)
{
	memset(cdxn, 0, sizeof(t_cdxn));
	if (argc != 9 || !strings_are_numeric(7, argv + 1))
		return (1);
	cdxn->n_coders = atoi(argv[1]);
	if (cdxn->n_coders < 2)
		return (1);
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

static void	print_syntax_error(char *program_name)
{
	fprintf(stderr, "Invalid syntax. Usage:\n"
		"%s <number_of_coders> <time_to_burnout> <time_to_compile> "
		"<time_to_debug> <time_to_refactor> <number_of_compiles_required> "
		"<dongle_cooldown> {fifo | edf}\n"
		"The first 7 arguments must be integers >= 0, "
		"<number_of_coders> must be >= 2. "
		"Times are in milliseconds.\n",
		program_name);
}

static int	init_coders_dongles(t_cdxn *cdxn)
{
	int		i;

	cdxn->coders = malloc(cdxn->n_coders * sizeof(t_coder));
	cdxn->dongles = malloc(cdxn->n_coders * sizeof(t_dongle));
	if (!cdxn->coders || !cdxn->dongles)
		return (1);
	memset(cdxn->coders, 0, cdxn->n_coders * sizeof(t_coder));
	memset(cdxn->dongles, 0, cdxn->n_coders * sizeof(t_dongle));
	cdxn->time0 = get_clock();
	i = 0;
	while (i < cdxn->n_coders)
	{
		cdxn->coders[i].id = i;
		cdxn->dongles[i].id = i;
		cdxn->coders[i].data.burnout_deadline = cdxn->burnout_time;
		cdxn->coders[i].dongle_l = cdxn->dongles + i;
		cdxn->coders[i].dongle_r = cdxn->dongles + ((i + 1) % cdxn->n_coders);
		cdxn->coders[i].cdxn = cdxn;
		i++;
	}
	return (0);
}

static void	free_coders_dongles(t_cdxn *cdxn)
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

	if (parse_input(argc, argv, &cdxn) != 0)
	{
		print_syntax_error(argv[0]);
		return (1);
	}
	if (init_coders_dongles(&cdxn) != 0)
	{
		fprintf(stderr, "Error\n");
		free_coders_dongles(&cdxn);
		return (1);
	}
	init_mutex_cond(&cdxn);
	create_threads(&cdxn);
	join_threads(&cdxn);
	destroy_mutex_cond(&cdxn);
	free_coders_dongles(&cdxn);
	return (0);
}
