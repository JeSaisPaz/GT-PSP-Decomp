/* GT PSP EBOOT 0x002f58c0 - swap the two arguments and forward to 0x43dafc. */
#include "r6_scene.h"

void r6_scene_tail_0043dafc_c(void *a, void *b)
{
    r6_scene_fn_p_0043dafc(b, a);
}
