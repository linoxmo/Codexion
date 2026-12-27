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

void	set_stop(t_shared *sh)
{
	pthread_mutex_lock(&sh->stop_mutex);
	sh->stop = 1;
	pthread_mutex_unlock(&sh->stop_mutex);
}

static void	print_burnout(t_coder *c)
{
	pthread_mutex_lock(&c->sh->showmutex);
	set_stop(c->sh);
	printf("%ld %d burned out\n", timestamp(c->sh), c->id);
	pthread_mutex_unlock(&c->sh->showmutex);
}

static int	check_coder(t_coder *c, t_shared *sh)
{
	long	last;
	int		n;

	pthread_mutex_lock(&c->data_mutex);
	last = c->lst_compile;
	n = c->nb_ofcompile;
	pthread_mutex_unlock(&c->data_mutex);
	if (n >= sh->argument.nb_cmpls_required)
		return (1);
	if (get_time_ms() - last > sh->argument.time_to_burnout)
	{
		print_burnout(c);
		return (-1);
	}
	return (0);
}

static int	scan_coders(t_coder *coders, t_shared *sh)
{
	int	i;
	int	done;
	int	res;

	i = 0;
	done = 0;
	while (i < sh->argument.nb_coders)
	{
		res = check_coder(&coders[i], sh);
		if (res < 0)
			return (-1);
		done += res;
		i++;
	}
	return (done);
}

void	*monitor_routine(void *arg)
{
	t_coder		*coders;
	t_shared	*sh;
	int			done;

	coders = (t_coder *)arg;
	sh = coders[0].sh;
	while (!is_stopped(sh))
	{
		done = scan_coders(coders, sh);
		if (done < 0)
			return (NULL);
		if (done == sh->argument.nb_coders)
		{
			set_stop(sh);
			return (NULL);
		}
		usleep(1000);
	}
	return (NULL);
}
