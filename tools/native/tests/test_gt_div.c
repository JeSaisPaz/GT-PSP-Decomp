/* Self-check for gt_div.h: run directly (no framework needed).
 * gcc -std=gnu89 -Irewrite/include tools/native/tests/test_gt_div.c -o /tmp/test_gt_div && /tmp/test_gt_div */
#include <assert.h>
#include <stdio.h>
#include "gt_div.h"

int main(void)
{
    /* signed div: zero divisor and INT_MIN / -1 keep the Allegrex LO value */
    assert(gt_sdiv(7, 2) == 3);
    assert(gt_sdiv(-7, 2) == -3);
    assert(gt_sdiv(7, 0) == -1);
    assert(gt_sdiv(0, 0) == -1);
    assert(gt_sdiv(-7, 0) == 1);
    assert(gt_sdiv((s32)0x80000000u, -1) == (s32)0x80000000u);
    assert(gt_sdiv(5, -1) == -5);

    /* signed rem: HI keeps the dividend for zero, 0 for -1 */
    assert(gt_srem(7, 2) == 1);
    assert(gt_srem(-7, 2) == -1);
    assert(gt_srem(7, 0) == 7);
    assert(gt_srem(-7, 0) == -7);
    assert(gt_srem((s32)0x80000000u, -1) == 0);
    assert(gt_srem(7, -1) == 0);

    /* unsigned div: hardware LO for a zero divisor is 0xFFFF up to dividend 0xFFFF */
    assert(gt_udiv(7u, 2u) == 3u);
    assert(gt_udiv(0u, 0u) == 0xFFFFu);
    assert(gt_udiv(0xFFFFu, 0u) == 0xFFFFu);
    assert(gt_udiv(0x10000u, 0u) == 0xFFFFFFFFu);
    assert(gt_udiv(0xFFFFFFFFu, 0u) == 0xFFFFFFFFu);

    /* unsigned rem: HI keeps the dividend for zero */
    assert(gt_urem(7u, 2u) == 1u);
    assert(gt_urem(0u, 0u) == 0u);
    assert(gt_urem(0xFFFFu, 0u) == 0xFFFFu);
    assert(gt_urem(0xFFFFFFFFu, 0u) == 0xFFFFFFFFu);

    puts("gt_div ok");
    return 0;
}
