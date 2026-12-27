/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_manager.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmagoudi <tmagoudi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:59:23 by tmagoudi          #+#    #+#             */
/*   Updated: 2026/12/22 20:06:37 by tmagoudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	timestamp(t_shared *sh)
{
	return (get_time_ms() - sh->init_time);
}

void	print_log(t_coder *c, char *msg)
{
	pthread_mutex_lock(&c->sh->showmutex);
	if (!is_stopped(c->sh))
		printf("%ld %d %s\n", timestamp(c->sh), c->id, msg);
	pthread_mutex_unlock(&c->sh->showmutex);
}

int	compiles_done(t_coder *c)
{
	int	n;

	pthread_mutex_lock(&c->data_mutex);
	n = c->nb_ofcompile;
	pthread_mutex_unlock(&c->data_mutex);
	return (n);
}
