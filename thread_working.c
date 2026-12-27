/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_working.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmagoudi <tmagoudi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:59:23 by tmagoudi          #+#    #+#             */
/*   Updated: 2026/12/22 20:06:53 by tmagoudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	precise_sleep(t_shared *sh, long ms)
{
	long	start;

	start = get_time_ms();
	while (!is_stopped(sh) && get_time_ms() - start < ms)
		usleep(500);
}

static void	ft_code(t_coder *c)
{
	print_log(c, "is compiling");
	pthread_mutex_lock(&c->data_mutex);
	c->lst_compile = get_time_ms();
	pthread_mutex_unlock(&c->data_mutex);
	precise_sleep(c->sh, c->sh->argument.time_to_compile);
	pthread_mutex_lock(&c->data_mutex);
	c->nb_ofcompile++;
	pthread_mutex_unlock(&c->data_mutex);
}

static void	ft_debugging(t_coder *c)
{
	print_log(c, "is debugging");
	precise_sleep(c->sh, c->sh->argument.time_to_debug);
}

static void	ft_refactoring(t_coder *c)
{
	print_log(c, "is refactoring");
	precise_sleep(c->sh, c->sh->argument.time_to_refactor);
}

void	*routine(void *arg)
{
	t_coder	*c;

	c = (t_coder *)arg;
	while (!is_stopped(c->sh)
		&& compiles_done(c) < c->sh->argument.nb_cmpls_required)
	{
		if (!take_dongles(c))
			break ;
		ft_code(c);
		release_dongles(c);
		ft_debugging(c);
		ft_refactoring(c);
	}
	return (NULL);
}
