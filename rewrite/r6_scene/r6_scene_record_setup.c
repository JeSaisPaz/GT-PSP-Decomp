/* GT PSP EBOOT 0x002f2fe0 - initialise the record flags and the negative-float flag. */
#include "r6_scene.h"

u32 r6_scene_record_setup(R6SceneRecordSetup *self)
{
    u32 negative = (*GT_LOAD_P(const float, self->source) < 0.0f) ? 1u : 0u;

    self->field_0e = (self->field_04 < 2u) ? 0 : 1;
    self->field_17 = 1;
    self->field_0c = 0;
    self->field_10 = 0;
    self->field_16 = 1;
    self->field_14 = (u16)negative;
    return negative;
}
