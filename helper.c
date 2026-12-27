/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmagoudi <tmagoudi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:59:23 by tmagoudi          #+#    #+#             */
/*   Updated: 2026/12/09 18:59:45 by tmagoudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	parse_int(const char *s)
{
	long	res;
	int		i;

	i = 0;
	res = 0;
	if (s[i] == '+')
		i++;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		res = res * 10 + (s[i] - '0');
		if (res > 2147483647)
			return (0);
		i++;
	}
	return ((int)res);
}

int	ft_atoi0(char *arg)
{
	if (!parse_int(arg))
	{
		if (!(strcmp(arg, "0")))
		{
			return (1);
		}
		if (atoi(arg) > 0)
		{
			return (2);
		}
		return (0);
	}
	return (1);
}

int	is_stopped(t_shared *sh)
{
	int	val;

	pthread_mutex_lock(&sh->stop_mutex);
	val = sh->stop;
	pthread_mutex_unlock(&sh->stop_mutex);
	return (val);
}

long	get_time_ms(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) == -1)
		return (-1);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}
