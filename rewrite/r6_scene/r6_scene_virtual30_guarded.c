/* GT PSP EBOOT 0x002d1ed8 - call slot 0x30 of a non-null object, else zero. */
#include "r6_scene.h"

u32 r6_scene_virtual30_guarded(void *unused, R6SceneItem2 *obj, u32 arg)
{
    u32 result;

    (void)unused;
    if (obj == 0)
        return 0;
    result = GT_LOAD_FN(GtFn_R6SceneVtbl2_slot_30, GT_LOAD_P(const R6SceneVtbl2, obj->vtbl)->slot_30)(obj, arg, gt_ptr_from_u32(arg));
    __asm__ volatile("" ::: "memory");
    return result;
}
