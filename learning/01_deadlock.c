/*
** ============================================================================
**  LEARNING FILE - trial and error playground (NOT part of codexion)
** ============================================================================
**  Topic : Deadlock
**  Build : cc -Wall -Wextra -pthread 01_deadlock.c -o deadlock && ./deadlock
**
**  Goal  : See a deadlock happen with my own eyes.
**
**  Idea  : Two threads, two mutexes, locked in OPPOSITE order.
**          - Thread 1 locks mutex1, then wants mutex2.
**          - Thread 2 locks mutex2, then wants mutex1.
**          Each one holds what the other one needs -> both wait forever.
**
**  Expected result: the program prints the "locked" lines and then FREEZES.
**  Press Ctrl+C to stop it.
**
**  Lesson: always lock mutexes in the SAME order in every thread.
**          (In codexion I lock dongles by smallest id first for this reason.)
** ============================================================================
*/

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

/* Global mutexes only to keep the test short. (Globals are forbidden in codexion!) */
pthread_mutex_t	mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t	mutex2 = PTHREAD_MUTEX_INITIALIZER;

void	*worker_thread1(void *arg)
{
	(void)arg;
	printf("Thread1 [Mutex1] will make lock\n");
	pthread_mutex_lock(&mutex1);
	printf("Thread1 [Mutex1] locked\n");

	/* Small sleep: gives thread 2 time to lock mutex2 -> deadlock is guaranteed */
	usleep(1000);

	pthread_mutex_lock(&mutex2); /* <-- stuck here: thread 2 holds mutex2 */

	pthread_mutex_unlock(&mutex2);
	pthread_mutex_unlock(&mutex1);
	return (NULL);
}

void	*worker_thread2(void *arg)
{
	(void)arg;
	printf("Thread2 [Mutex2] will make lock\n");
	pthread_mutex_lock(&mutex2);
	printf("Thread2 [Mutex2] locked\n");

	usleep(1000);

	pthread_mutex_lock(&mutex1); /* <-- stuck here: thread 1 holds mutex1 */

	pthread_mutex_unlock(&mutex1);
	pthread_mutex_unlock(&mutex2);
	return (NULL);
}

int	main(void)
{
	pthread_t	thread1;
	pthread_t	thread2;

	pthread_create(&thread1, NULL, worker_thread1, NULL);
	pthread_create(&thread2, NULL, worker_thread2, NULL);

	/* main waits for both threads... but they never finish */
	pthread_join(thread1, NULL);
	pthread_join(thread2, NULL);

	pthread_mutex_destroy(&mutex1);
	pthread_mutex_destroy(&mutex2);
	return (0);
}

/*
** TRY THIS:
**   Change worker_thread2 to lock mutex1 first, then mutex2 (same order as
**   thread 1). Run again -> no more deadlock, the program exits normally.
*/
