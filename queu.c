/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queu.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmagoudi <tmagoudi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:59:23 by tmagoudi          #+#    #+#             */
/*   Updated: 2026/12/30 19:36:53 by tmagoudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static long	request_key(t_coder *c, t_dongle *d)
{
	long	k;

	if (strcmp(c->sh->argument.scheduler, "edf") == 0)
	{
		pthread_mutex_lock(&c->data_mutex);
		k = c->lst_compile + c->sh->argument.time_to_burnout;
		pthread_mutex_unlock(&c->data_mutex);
		return (k);
	}
	return (d->ticket++);
}

void	enqueue(t_dongle *d, t_coder *c)
{
	d->queue[d->nb_waiting] = c;
	d->key[d->nb_waiting] = request_key(c, d);
	d->nb_waiting++;
}

void	dequeue(t_dongle *d, t_coder *c)
{
	int	i;

	i = 0;
	while (i < d->nb_waiting && d->queue[i] != c)
		i++;
	if (i == d->nb_waiting)
		return ;
	d->nb_waiting--;
	while (i < d->nb_waiting)
	{
		d->queue[i] = d->queue[i + 1];
		d->key[i] = d->key[i + 1];
		i++;
	}
}

int	is_head(t_dongle *d, t_coder *c)
{
	int	i;
	int	best;

	best = 0;
	i = 1;
	while (i < d->nb_waiting)
	{
		if (d->key[i] < d->key[best])
			best = i;
		i++;
	}
	return (d->queue[best] == c);
}
