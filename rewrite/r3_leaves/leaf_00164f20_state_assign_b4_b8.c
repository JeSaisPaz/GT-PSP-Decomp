/* GT PSP EBOOT 0x00164f20 - copy v[0] to self+0xB4, v[4] to self+0xB8 and set flag bit 20. */
#include "r3_leaves.h"

void leaf_00164f20_state_assign_b4_b8(R3SceneNode *self, const R3FloatPair *v)
{
    self->vec_b4 = v->x_00;
    self->flags_e0 = self->flags_e0 | 0x100000u;
    self->vec_b8 = v->y_04;
}
