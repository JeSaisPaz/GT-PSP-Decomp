/* GT PSP EBOOT 0x00304d30 - forward the boxed object and source to 0x304b60. */
#include "r6_scene.h"

void r6_scene_tail_00304b60(GT_PTR32(void) *box, void *src)
{
    if (src == 0)
        return;
    r6_scene_fn_00304b60(GT_LOAD_P(void, *box), src);
}
