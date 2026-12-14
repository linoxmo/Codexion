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


int ft_atoi0(char *arg){
    
    if (!atoi(arg)) {
        printf("%s\n",arg);
        printf("%d\n",strcmp(arg, "0"));
        /*
        if (!(strcmp(arg, "0"))){
            write(1, "hey\n", 4);
            return (0);
        }
        */
        return 0;
    }
    return (1);
}
