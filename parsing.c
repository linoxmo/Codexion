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

int	test2int(char *s1)
{
	int	value_1;

	if (!ft_atoi0(s1))
	{
		printf("The variable %s should be an integer\n", s1);
		return (0);
	}
	if (ft_atoi0(s1) == 2)
	{
		printf("Your int should be < 2147483647\n");
		return (0);
	}
	value_1 = atoi(s1);
	if (value_1 < 0)
	{
		printf("The entered variable should be bigger than 0\n");
		return (0);
	}
	return (1);
}

void	fill_inputs(t_inputs *arguments, char **str_inputs)
{
	arguments->nb_coders = atoi(str_inputs[1]);
	arguments->nb_dongles = arguments->nb_coders;
	arguments->time_to_burnout = atoi(str_inputs[2]);
	arguments->time_to_compile = atoi(str_inputs[3]);
	arguments->time_to_debug = atoi(str_inputs[4]);
	arguments->time_to_refactor = atoi(str_inputs[5]);
	arguments->nb_cmpls_required = atoi(str_inputs[6]);
	arguments->dongle_cooldown = atoi(str_inputs[7]);
	arguments->scheduler = str_inputs[8];
}

int	parsing(t_inputs *arguments, char **str_inputs)
{
	if (!test2int(str_inputs[1]) || !test2int(str_inputs[2]))
		return (0);
	if (!test2int(str_inputs[3]) || !test2int(str_inputs[4]))
		return (0);
	if (!test2int(str_inputs[5]) || !test2int(str_inputs[6]))
		return (0);
	if (!test2int(str_inputs[7]))
		return (0);
	if ((!(strcmp("fifo", str_inputs[8]) == 0)) && (!(strcmp("edf",
					str_inputs[8]) == 0)))
	{
		printf("Scheduler must be fifo or edf\n");
		return (0);
	}
	fill_inputs(arguments, str_inputs);
	return (1);
}
