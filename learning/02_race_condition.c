/*
** ============================================================================
**  LEARNING FILE - trial and error playground (NOT part of codexion)
** ============================================================================
**  Topic : Race condition
**  Build : cc -Wall -Wextra -pthread 02_race_condition.c -o race && ./race
**
**  Goal  : See what happens when two threads change the same variable
**          WITHOUT a mutex.
**
**  Idea  : Both threads do "read -> wait -> add 1 -> write".
**          Both read 0, both write 1. One increment is LOST.
**
**  Expected result:
**      Thread 1 read: 0
**      Thread 2 read: 0
**      Thread 1 wrote: 1
**      Thread 2 wrote: 1
**      Final number: 1        <-- should be 2!
**
**  Lesson: shared data must be protected by a mutex.
** ============================================================================
*/

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

/* Shared variable (global only for this test) */
int	number = 0;

void	*thread1_routine(void *arg)
{
	int	temp;

	(void)arg;
	temp = number;                 /* 1. read */
	printf("Thread 1 read: %d\n", temp);

	usleep(100000);                /* 2. wait 100 ms -> other thread reads the OLD value */

	temp++;                        /* 3. change */
	number = temp;                 /* 4. write back */
	printf("Thread 1 wrote: %d\n", number);
	return (NULL);
}

void	*thread2_routine(void *arg)
{
	int	temp;

	(void)arg;
	temp = number;
	printf("Thread 2 read: %d\n", temp);

	usleep(100000);

	temp++;
	number = temp;
	printf("Thread 2 wrote: %d\n", number);
	return (NULL);
}

int	main(void)
{
	pthread_t	thread1;
	pthread_t	thread2;

	pthread_create(&thread1, NULL, thread1_routine, NULL);
	pthread_create(&thread2, NULL, thread2_routine, NULL);

	pthread_join(thread1, NULL);
	pthread_join(thread2, NULL);

	printf("Final number: %d\n", number);
	return (0);
}

/*
** TRY THIS:
**   Add a mutex, lock it before "read" and unlock it after "write".
**   The final number becomes 2.
**   Also try: valgrind --tool=helgrind ./race  -> it reports the data race.
*/
