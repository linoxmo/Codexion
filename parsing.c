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

int	test2int(inputs *arguments, char *s1)
{
	int value_1;

	if (ft_atoi0(s1))
	{
		printf("The variable %s should be an integer", s1);
		return (0);
	}
	value_1 = atoi(s1);
	if (value_1 < 0)
	{
		printf("The entered variable should be bigger than 0");
		return (0);
	}
	return (1);
}

void fill_inputs(inputs *arguments, char **str_inputs)
{
	arguments->nb_coders = atoi(str_inputs[0]);
	arguments->nb_dongles = atoi(str_inputs[0]);
	arguments->time_to_burnout = atoi(str_inputs[1]);
	arguments->time_to_compile = atoi(str_inputs[2]);
	arguments->time_to_debug = atoi(str_inputs[3]);
	arguments->time_to_refactor = atoi(str_inputs[4]);
	arguments->nb_cmpls_required = atoi(str_inputs[5]);
	arguments->dongle_cooldown = atoi(str_inputs[6]);
	arguments->scheduler = str_inputs[7];
}

int	parsing(inputs *arguments, char **str_inputs)
{
	if (test2int(arguments, str_inputs[0]) || test2int(arguments, str_inputs[1]))
		return (0);
	if (test2int(arguments, str_inputs[2]) || test2int(arguments, str_inputs[3]))
		return (0);
	if (test2int(arguments, str_inputs[4]) || test2int(arguments, str_inputs[5]))
		return (0);
	if (test2int(arguments, str_inputs[6]))
		return (0);
	if ((!(strcmp("fifo", str_inputs[7]))) || !(strcmp("edf", str_inputs[7])))
	{
		printf("Scheduler must be fifo or edf");
		return (0);
	}
	fill_inputs(arguments, str_inputs);
	return (1);
}