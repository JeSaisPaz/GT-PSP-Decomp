/* GT PSP EBOOT 0x002d5738 - swap the hook pointer at 0x004dbb34. */
#include "r6_scene.h"

void *r6_scene_swap_global_a(void *value)
{
    void *old = GT_LOAD_P(void, r6_scene_global_004dbb34);

    GT_STORE_P(r6_scene_global_004dbb34 , value);
    return old;
}
