/* GT PSP EBOOT 0x00311a6c - initialise the object's +0x54 block and label pointers. */
#include "r6_scene.h"

void r6_scene_sub54_init_labels(R6SceneSub54Obj *self)
{
    GT_STORE_P(self->field_54 , &self->field_f8);
    GT_STORE_P(self->field_6c , (const void *)r6_scene_lab_0030c588);
    GT_STORE_P(self->field_74 , (const void *)r6_scene_lab_0030c590);
    self->field_78 = 0;
    self->field_70 = 0;
}
