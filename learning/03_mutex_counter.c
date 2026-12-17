/*
** ============================================================================
**  LEARNING FILE - trial and error playground (NOT part of codexion)
** ============================================================================
**  Topic : Protecting a shared counter with a mutex
**  Build : cc -Wall -Wextra -pthread 03_mutex_counter.c -o counter && ./counter
**
**  Goal  : Two threads try to increase "c" up to 500.
**          The check (c < 500) and the change (c++) are inside the SAME lock,
**          so the counter never goes above 500.
**
**  Expected result: 500
**
**  Mistake I made in the first version:
**      The mutex was declared but NEVER initialized
**      (pthread_mutex_t lock; without pthread_mutex_init).
**      Using an uninitialized mutex is undefined behavior.
**      Fixed below with pthread_mutex_init / pthread_mutex_destroy.
** ============================================================================
*/

#include <stdio.h>
#include <stdint.h>
#include <pthread.h>
#include <unistd.h>

/* Shared counter (global only for this test) */
int32_t	c = 0;

void	*routine(void *arg)
{
	pthread_mutex_t	*lock;
	int32_t			j;

	lock = (pthread_mutex_t *)arg;   /* the mutex is passed as the thread argument */
	j = 0;
	while (j < 1000)
	{
		pthread_mutex_lock(lock);
		if (c < 500)                 /* check ...                          */
		{
			usleep(100);
			c++;                     /* ... and change under the same lock */
		}
		pthread_mutex_unlock(lock);
		j++;
	}
	return (NULL);
}

int	main(void)
{
	pthread_t		ts[2];
	pthread_mutex_t	lock;

	pthread_mutex_init(&lock, NULL); /* FIX: initialize before use */

	pthread_create(&ts[0], NULL, routine, &lock);
	pthread_create(&ts[1], NULL, routine, &lock);
	pthread_join(ts[0], NULL);
	pthread_join(ts[1], NULL);

	printf("%i\n", c);
	pthread_mutex_destroy(&lock);    /* FIX: destroy when done */
	return (0);
}

/*
** TRY THIS:
**   Remove the lock/unlock lines. Run several times.
**   Sometimes you get 501 or 502: both threads passed "c < 500" at 499.
*/
