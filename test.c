/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmagoudi <tmagoudi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:29:24 by tmagoudi          #+#    #+#             */
/*   Updated: 2026/12/09 15:29:34 by tmagoudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "codexion.h"

int mails = 0;
pthread_mutex_t mutex;

void* routine(void *arg)
{   
    (void)arg;
    for (int i = 0; i < 100000000; i++)
    {  
        pthread_mutex_lock(&mutex);
        mails ++;
        pthread_mutex_unlock(&mutex);
    }

    // read mails
    // add 1
    // verify that 1 < 10000000
    //write back to memories
    return 0;
}

void *roll_dice(void *arg)
{   
    (void)arg;
    int value;
    int *result;
    pthread_mutex_lock(&mutex);
    result = malloc(sizeof(int));
    value = (random() % 6) + 1;
    *result = value;
    pthread_mutex_unlock(&mutex);
    return (void*)result;
}


int	main(void)
{
    int *result;
    srandom(time(NULL));
	pthread_t th[8];
    int i;
    pthread_mutex_init(&mutex, NULL);
    
    for (i = 0; i < 8; i++)
    {
	    if(pthread_create(&th[i], NULL, &roll_dice, NULL))
            return i;
        printf("Pthread %d has started\n", i);
    }
    for (i=0; i<8; i++){
        if (pthread_join(th[i], (void**)&result))
            return i;
        printf("Pthread %d has finished execution\n", i);
        printf("Pthread %d rolled %d as a result\n", i , *result);
        free(result);
    }
    /*
    if(pthread_create(&th[0], NULL, &roll_dice, NULL))
            return 0;

    if (pthread_join(th[0], (void**)&result))
            return 0;
    printf("Result is : %d\n", *result);
    free(result);
    */
	return (0);
}