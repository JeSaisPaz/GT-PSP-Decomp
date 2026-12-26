/* GT PSP EBOOT 0x00152DC8 - run the ordered per-frame car update stages. */
#include "r3_leaves.h"

void leaf_00152dc8_update_all(R3CarHolder *self)
{
    u8 frame[0x20];
    R3CarPhysics *object;

    r3_fn_00138f04(self);
    r3_fn_001399ac(self);
    r3_fn_0013a0fc(self);
    r3_fn_00138bcc(self);
    r3_fn_00138804(self);
    r3_fn_00137e1c(self, frame);
    r3_fn_00137b3c(self);
    r3_fn_00137494(self);
    r3_fn_00150870(self);
    object = GT_LOAD_P(R3CarPhysics, self->car);
    r3_fn_001383e4(&object->value_1C, &object->value_28, &object->values_34[0],
                   &object->value_6FC, &object->value_700, &object->value_704);
    r3_fn_00141f6c(self, 0u);
    r3_fn_00142130(self);
    r3_fn_00152b20(self);
}
