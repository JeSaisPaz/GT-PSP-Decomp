/* GT PSP EBOOT 0x00334c78 - initialise a reference-counted object from two sources. */
#include "r6_scene.h"

void r6_scene_refobj_init_pair(R6SceneVtblObj40 *self, u16 a, R6SceneRefSource *src1,
                               R6SceneRefSource *src2)
{
    R6SceneRefObject *obj1 = GT_LOAD_P(R6SceneRefObject, src1->object);
    R6SceneRefObject *obj2 = GT_LOAD_P(R6SceneRefObject, src2->object);

    GT_STORE_P(self->vtbl_00 , (const void *)r6_scene_vtable_004d6928);
    self->field_08 = a;
    self->field_04 = 0;
    GT_STORE_P(self->field_10 , 0);
    GT_STORE_P(self->field_0c , (const void *)r6_scene_vtable_004d68e8);
    GT_STORE_P(self->field_14 , (const void *)r6_scene_vtable_004d6908);
    GT_STORE_P(self->field_18 , obj1);
    if (obj1 != 0)
        obj1->refcount += 1;
    GT_STORE_P(self->field_1c , (const void *)r6_scene_vtable_004d6908);
    GT_STORE_P(self->field_20 , obj2);
    if (obj2 != 0)
        obj2->refcount += 1;
}
