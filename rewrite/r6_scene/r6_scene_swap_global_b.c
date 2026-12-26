/* GT PSP EBOOT 0x002d5748 - swap the hook pointer at 0x004dbb38. */
#include "r6_scene.h"

void *r6_scene_swap_global_b(void *value)
{
    void *old = GT_LOAD_P(void, r6_scene_global_004dbb38);

    GT_STORE_P(r6_scene_global_004dbb38 , value);
    return old;
}
