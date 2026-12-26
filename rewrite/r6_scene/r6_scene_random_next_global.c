/* GT PSP EBOOT 0x002d5e2c - advance the global random state at 0x4dbb48. */
#include "r6_scene.h"

extern u32 r6_scene_state_004dbb48;

u32 r6_scene_random_next_global(void);

u32 r6_scene_random_next_global(void)
{
    return r6_scene_next_random(&r6_scene_state_004dbb48);
}
