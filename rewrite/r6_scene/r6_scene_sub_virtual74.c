/* GT PSP EBOOT 0x00309d50 - call slot 0x74 of the object at +0x38 with four arguments. */
#include "r6_scene.h"

u32 r6_scene_sub_virtual74(R6SceneDispatchObj *self, u32 a, u32 b)
{
    R6SceneItem4 *object = GT_LOAD_P(R6SceneItem4, self->object);

    return GT_LOAD_FN(GtFn_R6SceneVtbl4_slot_74, GT_LOAD_P(const R6SceneVtbl4, object->vtbl)->slot_74)(object, self, a, b, a);
}
