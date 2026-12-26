/* GT PSP EBOOT 0x00323f4c - bind the object's five pointers to regions of base. */
#include "r6_scene.h"

void r6_scene_region_bind(R6SceneRegionObj *self, const u8 *base)
{
    GT_STORE_P(self->field_50 , base + 0x2abc);
    GT_STORE_P(self->field_34 , base + 0x200);
    GT_STORE_P(self->field_40 , base + 0x33c);
    GT_STORE_P(self->field_48 , base + 0x26fc);
    GT_STORE_P(self->field_14 , base);
}
