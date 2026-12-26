/* GT PSP EBOOT 0x00085bb4 - set retained value at target +0x10 */
#include "r1b_leaves.h"

R1bTarget10 *r1b_target10_set_00085bb4(R1bTarget10Ref *self, void *value)
{
    R1bTarget10 *target = GT_LOAD_P(R1bTarget10, self->target);
    GT_STORE_P(target->value , value);
    return target;
}
