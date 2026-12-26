/* GT PSP EBOOT 0x003049bc - forward the boxed object and source to 0x3048f0. */
#include "r6_scene.h"

void r6_scene_tail_copy_blocks(GT_PTR32(R6SceneCopyObj) *box, R6SceneCopyBlock *src)
{
    if (src == 0)
        return;
    r6_scene_fn_003048f0(GT_LOAD_P(R6SceneCopyObj, *box), src);
}
