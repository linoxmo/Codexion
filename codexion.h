/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmagoudi <tmagoudi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:29:07 by tmagoudi          #+#    #+#             */
/*   Updated: 2026/12/09 15:52:10 by tmagoudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <pthread.h>
# include <time.h>
# include <string.h>

typedef struct inputs_struct{
    int nb_coders;
    int nb_dongles;
    int time_to_burnout;
    int time_to_compile;
    int time_to_debug;
    int time_to_refactor;
    int nb_cmpls_required;
    int dongle_cooldown;
    char * scheduler;
} inputs;

int parsing(inputs* arguments, char** str_inputs);
int test2int(inputs* arguments, char* s1, char *s2, int i, int j);
int ft_atoi0(char *arg);

#endif
