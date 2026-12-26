/* GT PSP EBOOT 0x0033637c - advance the PRNG state word and return the mixed value. */
#include "r6_scene.h"

u32 r6_scene_rng_step(R6SceneRng *rng)
{
    u32 state = rng->state * 0x11u + 0x11u;
    u32 t = (state >> 1 & 0x55555555u) | ((state & 0x55555555u) << 1);
    u32 u;
    u32 v;

    t = (t >> 2 & 0x33333333u) | ((t & 0x33333333u) << 2);
    t = (t >> 4 & 0x0f0f0f0fu) | ((t & 0x0f0f0f0fu) << 4);
    u = (t >> 8 & 0x00ff00ffu) | ((t & 0x00ff00ffu) << 8);
    t = (t & 0x00ff0000u) | (((u & 0x0000ffffu) | (((t >> 8) & 0xffu) << 16)) >> 8);
    u = ((u >> 16) << 24) | t;
    v = t * 0x100u + u + 0x101u;
    rng->state = state;
    return u ^ ((v >> 16) + v * 0x10000u);
}
