/* GT PSP EBOOT 0x00304aa0 - forward the first word plus 0x10 to 0x305658. */
#include "r6_scene.h"

u32 r6_scene_tail_00305658(R6SceneBox10 *box)
{
    return r6_scene_fn_00305658(&GT_LOAD_P(R6SceneObj10, box->ptr)->field_10);
}
