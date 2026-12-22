/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmagoudi <tmagoudi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:59:23 by tmagoudi          #+#    #+#             */
/*   Updated: 2026/12/22 20:02:22 by tmagoudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	set_stop(shared *sh)
{
	pthread_mutex_lock(&sh->stop_mutex);
	sh->stop = 1;
	pthread_mutex_unlock(&sh->stop_mutex);
}

void	print_burnout(coder *c)
{
	pthread_mutex_lock(&c->sh->showmutex);
	set_stop(c->sh);
	printf("%ld %d burned out\n", timestamp(c->sh), c->id);
	pthread_mutex_unlock(&c->sh->showmutex);
}

void	*monitor_routine(void *arg)
{
	int	i;
	int	done;
	long	last;
	int	n;
	coder	*coders;
	shared	*sh;

	coders = (coder *)arg;
	sh = coders[0].sh;
	while (1)
	{
		i = 0;
		done = 0;
		while (i < sh->argument.nb_coders)
		{
			pthread_mutex_lock(&coders[i].data_mutex);
			last = coders[i].lst_compile;
			n = coders[i].nb_ofcompile;
			pthread_mutex_unlock(&coders[i].data_mutex);
			if (n >= sh->argument.nb_cmpls_required)
				done++;
			else if (get_time_ms() - last > sh->argument.time_to_burnout)
			{
				print_burnout(&coders[i]);
				return (NULL);
			}
			i++;
		}
		if (done == sh->argument.nb_coders)
			return (set_stop(sh), NULL);
		usleep(1000);
	}
}
