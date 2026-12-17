/*
** ============================================================================
**  LEARNING FILE - trial and error playground (NOT part of codexion)
** ============================================================================
**  Topic : FIRST DRAFT of taking / releasing a dongle
**
**  !! This file does NOT compile on its own !!
**  It uses types (t_dongle, t_coder) and helpers that did not exist yet.
**  It is kept only to remember how the idea started.
**  The final version lives in: src/sim/dongle.c
**
**  Idea of the draft:
**      take_dongle:
**        1. lock the dongle mutex
**        2. put myself in the dongle's waiting queue (heap)
**        3. loop until the simulation is over:
**             - dongle free AND I am first in the queue?
**                 - cooldown finished?  -> take it, stop looping
**                 - cooldown not done?  -> sleep until cooldown ends (timedwait)
**             - otherwise -> sleep until someone broadcasts (cond_wait)
**        4. unlock
**
**      release_dongle:
**        mark free, start cooldown, wake up everyone waiting (broadcast)
**
**  What changed in the final version (lessons learned):
**      - heap stores a small node (id, arrival_order, deadline), not a coder pointer
**      - both dongles are enqueued BEFORE trying to take the first one,
**        so EDF priority is not lost on the second dongle
**      - even coders start 1 ms later to break the initial deadline tie
**      - the monitor broadcasts all dongles when the simulation stops,
**        otherwise threads sleeping in cond_wait never wake up
** ============================================================================
*/

#if 0 /* draft code, kept for reference only */

void	take_dongle(t_dongle *dongle, t_coder *coder)
{
	struct timespec	ts;

	pthread_mutex_lock(&dongle->mutex);
	heap_push(&dongle->wait_queue, coder);                 /* join the queue */
	while (!is_simulation_over(coder->sim))
	{
		if (!dongle->is_taken && heap_peek(&dongle->wait_queue) == coder)
		{
			if (get_time_ms() >= dongle->available_at_ms)  /* cooldown over */
			{
				heap_pop(&dongle->wait_queue);
				dongle->is_taken = 1;
				break ;
			}
			/* my turn, but cooldown still running -> sleep until it ends */
			ms_to_abs_timespec(dongle->available_at_ms, &ts);
			pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &ts);
		}
		else
			pthread_cond_wait(&dongle->cond, &dongle->mutex); /* not my turn */
	}
	pthread_mutex_unlock(&dongle->mutex);
}

void	release_dongle(t_dongle *dongle, long cooldown_ms)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->is_taken = 0;
	dongle->available_at_ms = get_time_ms() + cooldown_ms; /* start cooldown */
	pthread_cond_broadcast(&dongle->cond);                 /* wake everyone  */
	pthread_mutex_unlock(&dongle->mutex);
}

#endif
