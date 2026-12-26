/* Host fibers for guest threads (native x64 build, note 65 G2). One host thread runs every guest
 * thread: each guest thread is a fiber whose stack lives in the guest arena (so pointers to its
 * locals are guest addresses), and the HLE scheduler decides which fiber runs next.
 * Implementation: fiber_x64.c. */
#ifndef GT_FIBER_H
#define GT_FIBER_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct gt_fiber gt_fiber;
typedef void (*gt_fiber_fn)(void *arg);

/* The calling host thread as a fiber (converted on first use). */
gt_fiber *gt_fiber_main(void);
/* The fiber running now (gt_fiber_main() until the first switch). */
gt_fiber *gt_fiber_current(void);
/* A fiber that runs fn(arg) on [stack, stack + size): stack 16-byte aligned, size a multiple of 16
 * and at least 4 KiB. fn must never return; it switches away instead. NULL on bad arguments. */
gt_fiber *gt_fiber_create(void *stack, size_t size, gt_fiber_fn fn, void *arg);
/* Saves the current fiber and continues `to` where it last switched away (or at fn). */
void gt_fiber_switch(gt_fiber *to);
/* Frees a fiber that is not running (its stack memory belongs to the caller). */
void gt_fiber_destroy(gt_fiber *fiber);

#ifdef __cplusplus
}
#endif

#endif
