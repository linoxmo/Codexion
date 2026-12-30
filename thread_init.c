/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_init.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmagoudi <tmagoudi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:59:23 by tmagoudi          #+#    #+#             */
/*   Updated: 2026/12/22 20:05:50 by tmagoudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_mutexes(t_shared *sh)
{
	if (pthread_mutex_init(&sh->stop_mutex, NULL))
		return (0);
	if (pthread_mutex_init(&sh->showmutex, NULL))
	{
		pthread_mutex_destroy(&sh->stop_mutex);
		return (0);
	}
	if (pthread_mutex_init(&sh->table_mutex, NULL))
	{
		pthread_mutex_destroy(&sh->stop_mutex);
		pthread_mutex_destroy(&sh->showmutex);
		return (0);
	}
	return (1);
}

int	init_shared(t_shared *sh, t_inputs arguments)
{
	sh->argument = arguments;
	sh->init_time = get_time_ms();
	sh->stop = 0;
	if (!init_mutexes(sh))
		return (0);
	if (pthread_cond_init(&sh->table_cond, NULL))
	{
		pthread_mutex_destroy(&sh->stop_mutex);
		pthread_mutex_destroy(&sh->showmutex);
		pthread_mutex_destroy(&sh->table_mutex);
		return (0);
	}
	return (1);
}

int	init_dongles(t_dongle *dongles, int nb)
{
	int	i;

	i = 0;
	while (i < nb)
	{
		dongles[i].in_use = 0;
		dongles[i].available_at = 0;
		dongles[i].ticket = 0;
		dongles[i].nb_waiting = 0;
		i++;
	}
	return (1);
}

int	init_coders(t_coder *coders, t_dongle *dongles, t_shared *sh)
{
	int	i;
	int	nb;

	nb = sh->argument.nb_coders;
	i = 0;
	while (i < nb)
	{
		coders[i].id = i + 1;
		coders[i].lst_compile = sh->init_time;
		coders[i].nb_ofcompile = 0;
		coders[i].left = &dongles[i];
		coders[i].right = &dongles[(i + 1) % nb];
		coders[i].sh = sh;
		if (pthread_mutex_init(&coders[i].data_mutex, NULL) != 0)
			return (0);
		i++;
	}
	return (1);
}
