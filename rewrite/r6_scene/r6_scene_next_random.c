/* GT PSP EBOOT 0x002d5e08 - advance the 32-bit LCG state and return bits 12..26. */
#include "r6_scene.h"

u32 r6_scene_next_random(u32 *state)
{
    u32 next = *state * 0x0019660du + 1u;

    *state = next;
    return (next >> 12) & 0x7fffu;
}
