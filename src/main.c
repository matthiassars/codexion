/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msars <msars@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/30 10:02:57 by msars             #+#    #+#             */
/*   Updated: 2026/08/30 17:53:32 by msars            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	parse_inputs(int argc, char **argv, t_codexion *codexion)
{
	if (argc != 9 || !strings_are_numeric(7, argv + 1))
		return (1);
	memset(codexion, 0, sizeof(t_codexion));
	codexion->n_coders = atoi(argv[1]);
	codexion->burnout_time = atoi(argv[2]);
	codexion->compile_time = atoi(argv[3]);
	codexion->debug_time = atoi(argv[4]);
	codexion->refactor_time = atoi(argv[5]);
	codexion->n_compiles_req = atoi(argv[6]);
	codexion->cooldown_time = atoi(argv[7]);
	if (strcmp(argv[8], "fifo") == 0)
		codexion->scheduler_type = FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		codexion->scheduler_type = EDF;
	else
		return (1);
	return (0);
}

int	init_coders_dongles(t_codexion *codexion)
{
	int		i;

	codexion->coders = malloc(codexion->n_coders * sizeof(t_coder));
	codexion->dongles = malloc(codexion->n_coders * sizeof(t_dongle));
	if (!codexion->coders || !codexion->dongles)
		return (1);
	memset(codexion->coders, 0, codexion->n_coders * sizeof(t_coder));
	memset(codexion->dongles, 0, codexion->n_coders * sizeof(t_dongle));
	codexion->time0 = get_clock_time();
	if (codexion->time0 < 0)
		return (1);
	i = 0;
	while (i < codexion->n_coders)
	{
		codexion->coders[i].id = i;
		codexion->dongles[i].id = i;
		codexion->coders[i].time = codexion->time0;
		codexion->dongles[i].time = codexion->time0;
		codexion->coders[i].codexion = codexion;
		i++;
	}
	return (0);
}

void	free_coders_dongles(t_codexion *codexion)
{
	if (codexion->coders)
		free(codexion->coders);
	codexion->coders = NULL;
	if (codexion->dongles)
		free(codexion->dongles);
	codexion->dongles = NULL;
}

int	main(int argc, char **argv)
{
	t_codexion	codexion;

	if (parse_inputs(argc, argv, &codexion) != 0
		|| init_coders_dongles(&codexion) != 0)
	{
		fprintf(stderr, "Error\n");
		free_coders_dongles(&codexion);
		return (1);
	}
	pthread_create(&codexion.coders[0].thread, NULL, coder_thread, &codexion);
	pthread_join(codexion.coders[0].thread, NULL);
	free_coders_dongles(&codexion);
	return (0);
}
