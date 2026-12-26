/* GT PSP EBOOT 0x0031c68c - ring buffer cursor clamp/advance with wrap-mode flag byte */
#include "p2r9_overlap_b.h"

/* Returns nonzero iff the cursor moved (old ^ new != 0).  lo==hi means empty/full, no move.
 * mode byte at +0xc selects clamp (0) vs modular wrap (!=0); wrap result is written to +0xd.
 * All comparisons against lo/hi are signed; cursor/period arithmetic is u32 wrap (addu/subu). */
u32 p2r9_overlap_b_0031c68c(struct RingView_0031c68c *r, s32 delta)
{
    u32 old_cursor;
    u32 cur;
    u32 lo;
    u32 hi;
    u32 period;
    u32 moved;

    lo = r->lo;
    hi = r->hi;
    if (lo == hi) {
        return 0;
    }

    old_cursor = r->cursor;
    cur = old_cursor + (u32)delta;
    r->cursor = cur; /* initial advance store (delay slot of the mode branch) */

    if (r->flags.byte.mode == 0) {
        /* clamp mode */
        if ((s32)cur < (s32)lo) {
            r->cursor = lo;
            cur = lo;
        }
        if ((s32)cur < (s32)hi) {
            return (old_cursor ^ cur) != 0u;
        }
        cur = hi - 1u;
        r->cursor = cur;
    } else {
        /* wrap mode: +0xd flag says whether the new position is outside [lo, hi) */
        if (((s32)cur < (s32)lo) || ((s32)hi <= (s32)cur)) {
            r->flags.byte.wrapped = 1;
        } else {
            r->flags.byte.wrapped = 0;
        }

        if ((s32)cur < (s32)lo) {
            period = hi - lo;
            do {
                cur = cur + period;
                r->cursor = cur;
            } while ((s32)cur < (s32)lo);
        }

        moved = old_cursor ^ cur;
        if ((s32)cur < (s32)hi) {
            return moved != 0u;
        }

        period = hi - lo;
        for (cur = cur - period; (s32)hi <= (s32)cur; cur = cur - period) {
            /* pull back by whole periods until cur < hi */
        }
        r->cursor = cur;
    }

    moved = old_cursor ^ cur;
    return moved != 0u;
}
