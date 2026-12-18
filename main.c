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

void codexion(inputs arguments){

	int *coders = malloc(sizeof(int) * arguments.nb_coders);
	int *dongles = malloc(sizeof(int) * arguments.nb_dongles);
	
}

int	main(int ac, char **argv)
{
	inputs *arguments;

	arguments = malloc(sizeof(inputs));
	if (ac != 9)
	{
		printf("Your input must have a.out + 7 arguments\
wich are in order: ' number_of_coders time_to_burnout time_to_compile time_to_debug\
time_to_refactor number_of_compiles_required dongle_cooldown scheduler '\n");
		return (-1);
	}
	if (parsing(arguments, argv) == 0)
	{
		return (-1);
	}
	printf("parsing good, scheduler is %s\n", arguments->scheduler);
	long t1 = get_time_ms();
	usleep(100000);
	long t2 = get_time_ms();
	printf("écart : %ld ms\n", t2 - t1);
	return (0);
}