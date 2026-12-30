/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmagoudi <tmagoudi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:59:23 by tmagoudi          #+#    #+#             */
/*   Updated: 2026/12/27 16:23:29 by tmagoudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	cleanup(t_shared *sh, t_coder *coders, t_dongle *dongles)
{
	int	i;

	i = 0;
	while (i < sh->argument.nb_coders)
	{
		pthread_mutex_destroy(&coders[i].data_mutex);
		i++;
	}
	i = 0;
	pthread_mutex_destroy(&sh->stop_mutex);
	pthread_mutex_destroy(&sh->showmutex);
	pthread_mutex_destroy(&sh->table_mutex);
	pthread_cond_destroy(&sh->table_cond);
	free(coders);
	free(dongles);
}

int	setup(t_shared *sh, t_coder **coders, t_dongle **dongles)
{
	if (!init_shared(sh, sh->argument))
		return (1);
	*coders = malloc(sizeof(t_coder) * sh->argument.nb_coders);
	*dongles = malloc(sizeof(t_dongle) * sh->argument.nb_dongles);
	if (!coders || !dongles)
		return (-1);
	memset(*coders, 0, sizeof(t_coder) * sh->argument.nb_coders);
	memset(*dongles, 0, sizeof(dongles) * sh->argument.nb_dongles);
	if (!*coders || !*dongles || !init_dongles(*dongles,
			sh->argument.nb_dongles) || !init_coders(*coders, *dongles, sh))
	{
		free(*coders);
		free(*dongles);
		pthread_mutex_destroy(&sh->stop_mutex);
		pthread_mutex_destroy(&sh->showmutex);
		pthread_mutex_destroy(&sh->table_mutex);
		pthread_cond_destroy(&sh->table_cond);
		return (1);
	}
	return (0);
}

int	codexion(t_shared *sh)
{
	t_coder		*coders;
	t_dongle	*dongles;
	pthread_t	monitor;
	int			i;

	if (setup(sh, &coders, &dongles))
		return (1);
	i = 0;
	pthread_create(&monitor, NULL, monitor_routine, coders);
	while (i < sh->argument.nb_coders)
	{
		if (pthread_create(&coders[i].coder, NULL, routine, &coders[i]) != 0)
		{
			set_stop(sh);
			break ;
		}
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
	t_shared	sh;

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
