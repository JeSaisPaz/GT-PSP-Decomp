/* GT PSP EBOOT 0x00335548 - initialise a reference-counted object with two halfwords. */
#include "r6_scene.h"

void r6_scene_refobj_init_two(R6SceneVtblObj40 *self, u16 a, u16 b, R6SceneRefSource *src)
{
    R6SceneRefObject *obj = GT_LOAD_P(R6SceneRefObject, src->object);

    GT_STORE_P(self->vtbl_00 , (const void *)r6_scene_vtable_004d6928);
    self->field_08 = a;
    self->field_0a = b;
    self->field_04 = 0;
    GT_STORE_P(self->field_10 , 0);
    GT_STORE_P(self->field_0c , (const void *)r6_scene_vtable_004d68e8);
    GT_STORE_P(self->field_14 , (const void *)r6_scene_vtable_004d6908);
    GT_STORE_P(self->field_18 , obj);
    if (obj != 0)
        obj->refcount += 1;
    GT_STORE_P(self->field_1c , (const void *)r6_scene_vtable_004d6908);
    GT_STORE_P(self->field_20 , 0);
}
