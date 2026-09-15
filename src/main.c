/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:02:57 by msars             #+#    #+#             */
/*   Updated: 2026/09/15 19:19:25 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	parse_input(int argc, char **argv, t_cdxn *cdxn)
{
	if (argc != 9 || !strings_are_numeric(7, argv + 1))
		return (1);
	cdxn->n_coders = atoi(argv[1]);
	cdxn->burnout_time = atoi(argv[2]);
	cdxn->compile_time = atoi(argv[3]);
	cdxn->debug_time = atoi(argv[4]);
	cdxn->refactor_time = atoi(argv[5]);
	cdxn->n_compilations_req = atoi(argv[6]);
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
		"<time_to_debug> <time_to_refactor> <number_of_compilations_required> "
		"<dongle_cooldown_time> {fifo | edf}\n"
		"The first 7 arguments must be integers >= 0 (<= 9 digits). "
		"Times are in milliseconds.\n", program_name);
}

int	main(int argc, char **argv)
{
	t_cdxn	cdxn;

	memset(&cdxn, 0, sizeof(t_cdxn));
	if (parse_input(argc, argv, &cdxn) != 0)
	{
		print_syntax_error(argv[0]);
		return (1);
	}
	if (init_coders_dongles(&cdxn) != 0)
	{
		fprintf(stderr, "Memory allocation error\n");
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
