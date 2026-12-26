/* GT PSP EBOOT 0x00164ed8 - copy v[0] to self+0xA4, v[4] to self+0xA8 and set flag bit 20. */
#include "r3_leaves.h"

void leaf_00164ed8_state_assign_a4_a8(R3SceneNode *self, const R3FloatPair *v)
{
    self->vec_a4 = v->x_00;
    self->flags_e0 = self->flags_e0 | 0x100000u;
    self->vec_a8 = v->y_04;
}
