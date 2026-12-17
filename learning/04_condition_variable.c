/*
** ============================================================================
**  LEARNING FILE - trial and error playground (NOT part of codexion)
** ============================================================================
**  Topic : Condition variable (pthread_cond_wait / pthread_cond_signal)
**  Build : cc -Wall -Wextra -pthread 04_condition_variable.c -o cond && ./cond
**
**  Goal  : One thread waits until another thread says "ready".
**          The waiting thread SLEEPS (no busy loop, no CPU usage).
**
**  Story : Thread A prepares a package and rings the bell.
**          Thread B waits for the package.
**
**  Expected result: "Package received!"
**
**  Lesson (used in codexion dongle waiting):
**      - Always check the condition in a WHILE loop, not an IF.
**        (spurious wakeups + broadcast can wake you up too early)
**      - pthread_cond_wait releases the mutex while sleeping and
**        takes it back before returning.
** ============================================================================
*/

#include <stdio.h>
#include <pthread.h>

/* Globals only for this test */
pthread_mutex_t	mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t	cond = PTHREAD_COND_INITIALIZER; /* or: pthread_cond_init(&cond, NULL); */
int				ready = 0;

/* THREAD B - the waiter */
void	*waiting_thread(void *arg)
{
	(void)arg;
	pthread_mutex_lock(&mutex);             /* 1. lock to read the shared flag     */
	while (ready == 0)                      /* 2. condition not true yet?          */
		pthread_cond_wait(&cond, &mutex);   /* 3. release lock and SLEEP           */
	/* here: mutex is locked AGAIN and ready == 1 */
	printf("Package received!\n");
	pthread_mutex_unlock(&mutex);           /* 4. done, release the lock           */
	return (NULL);
}

/* THREAD A - the preparer */
void	*preparing_thread(void *arg)
{
	(void)arg;
	pthread_mutex_lock(&mutex);             /* 1. lock                             */
	ready = 1;                              /* 2. change the state                 */
	pthread_cond_signal(&cond);             /* 3. wake up ONE sleeping thread      */
	pthread_mutex_unlock(&mutex);           /* 4. unlock                           */
	return (NULL);
}

int	main(void)
{
	pthread_t	t_ids[2];

	pthread_create(&t_ids[0], NULL, preparing_thread, NULL); /* Thread A */
	pthread_create(&t_ids[1], NULL, waiting_thread, NULL);   /* Thread B */

	pthread_join(t_ids[0], NULL);
	pthread_join(t_ids[1], NULL);

	pthread_mutex_destroy(&mutex);
	pthread_cond_destroy(&cond);
	return (0);
}

/*
** QUESTION I ASKED MYSELF:
**   "What if thread A signals BEFORE thread B starts waiting?"
**   -> No problem. B checks "ready" first. It is already 1, so B never sleeps.
**      This is why the flag + while loop is needed. A signal alone is not stored.
**
** TRY THIS:
**   Put a breakpoint inside waiting_thread and watch both threads
**   in the VS Code CALL STACK panel.
*/
