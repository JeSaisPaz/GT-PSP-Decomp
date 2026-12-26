/* GT PSP EBOOT 0x0038ea3c - shift-insert one (key, tag) pair into a sorted 8-byte-pair array */
#include "p2r9_small_b.h"

void p2r9_small_b_0038ea3c(float *hole, const float *item)
{
    const float key = item[0];
    const float tag_bits = item[1];

    for (;;) {
        const float prev_key = hole[-2];
        const float prev_tag_bits = hole[-1];

        if (prev_key <= key) {
            /* Insert before prev when prev has a strictly smaller key, or on equal keys
             * when the existing tag is not greater than the new tag (signed tag compare). */
            if (prev_key < key ||
                (s32)gt_fpu_bits(prev_tag_bits) <= (s32)gt_fpu_bits(tag_bits)) {
                hole[0] = key;
                hole[1] = tag_bits;
                return;
            }
        }

        /* Shift the previous pair into the current hole and walk back one pair. */
        hole[1] = prev_tag_bits;
        hole[0] = prev_key;
        hole -= 2;
    }
}
