/* SPDX-License-Identifier: GPL-3.0-or-later */
/* pp-scrape: the pace of requests (ss_sched.h). */
#include "ss_sched.h"

uint64_t ss_pace_take(struct ss_pace *p, uint64_t *worker_next, int lookup, uint64_t now)
{
	uint64_t at = p->next_any;
	if (lookup && *worker_next > at) at = *worker_next;
	if (now < at) return at - now;
	p->next_any = now + (p->per_min > 0 ? (uint64_t)(60000 / p->per_min) : 0);
	if (lookup) *worker_next = now + (uint64_t)p->lookup_gap_ms;
	return 0;
}
