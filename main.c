/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmagoudi <tmagoudi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:59:23 by tmagoudi          #+#    #+#             */
/*   Updated: 2026/12/09 18:59:45 by tmagoudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	cleanup(shared *sh, coder *coders, dongle *dongles)
{
	int	i;

	i = 0;
	while (i < sh->argument.nb_coders)
	{
		pthread_mutex_destroy(&coders[i].data_mutex);
		i++;
	}
	i = 0;
	while (i < sh->argument.nb_dongles)
	{
		pthread_mutex_destroy(&dongles[i].dongle);
		i++;
	}
	pthread_mutex_destroy(&sh->stop_mutex);
	pthread_mutex_destroy(&sh->showmutex);
	free(coders);
	free(dongles);
}

int	codexion(shared *sh)
{
	coder		*coders;
	dongle		*dongles;
	pthread_t	monitor;
	int			i;

	if (!init_shared(sh, sh->argument))
		return (1);
	coders = malloc(sizeof(coder) * sh->argument.nb_coders);
	dongles = malloc(sizeof(dongle) * sh->argument.nb_dongles);
	if (!coders || !dongles)
	{
		free(coders);
		free(dongles);
		return (1);
	}
	if (!init_dongles(dongles, sh->argument.nb_dongles) || !init_coders(coders,
			dongles, sh))
	{
		free(coders);
		free(dongles);
		return (1);
	}
	i = 0;
	pthread_create(&monitor, NULL, monitor_routine, coders);
	while (i < sh->argument.nb_coders)
	{
		if (pthread_create(&coders[i].coder, NULL, routine, &coders[i]) != 0)
			break ;
		i++;
	}
	while (--i >= 0)
		pthread_join(coders[i].coder, NULL);
	pthread_join(monitor, NULL);
	cleanup(sh, coders, dongles);
	return (0);
}

int	main(int ac, char **argv)
{
	shared sh;

	if (ac != 9)
	{
		printf("Usage: ./codexion number_of_coders time_to_burnout "
				"time_to_compile time_to_debug time_to_refactor "
				"number_of_compiles_required dongle_cooldown scheduler\n");
		return (1);
	}
	if (!parsing(&sh.argument, argv))
		return (1);
	if (sh.argument.nb_coders == 0)
	{
		printf("There is 0 coders \n");
		return (0);
	}
	return (codexion(&sh));
}