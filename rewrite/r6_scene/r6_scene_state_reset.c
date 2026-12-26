/* GT PSP EBOOT 0x002eec0c - reset the state object, optionally inheriting a source pair. */
#include "r6_scene.h"

void r6_scene_state_reset(R6SceneStateSlot *slot, R6SceneStateSrc *src, u32 value)
{
    R6SceneStateInner *in = GT_LOAD_P(R6SceneStateInner, slot->inner);

    if (src != 0) {
        in->field_00 = src->field_08;
        in->field_04 = src->field_0c;
    } else {
        in->field_00 = 0;
        in->field_04 = 0;
    }
    GT_STORE_P(in->field_08 , src);
    in->field_0c = value;
    in->field_10 = 0;
    in->field_14 = 0;
    in->field_18 = 0.5f;
    in->field_1c = 0;
    in->field_20 = 0;
    in->field_24 = 0;
    in->field_34 = 0;
    in->field_38 = 0;
    in->field_3c = 0;
    in->field_4c = 1;
    in->field_55 = 1;
    in->field_58 = 1.0f;
    in->field_5c = 1.0f;
    in->field_60 = 2000.0f;
    in->field_a4 = 0;
}
