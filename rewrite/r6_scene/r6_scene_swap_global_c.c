/* GT PSP EBOOT 0x002d5768 - swap the hook pointer at 0x004dbb3c. */
#include "r6_scene.h"

void *r6_scene_swap_global_c(void *value)
{
    void *old = GT_LOAD_P(void, r6_scene_global_004dbb3c);

    GT_STORE_P(r6_scene_global_004dbb3c , value);
    return old;
}
