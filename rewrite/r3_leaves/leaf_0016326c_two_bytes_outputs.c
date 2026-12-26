/* GT PSP EBOOT 0x0016326c - optional byte outputs from getters 0x001630DC and 0x00163124. */
#include "r3_leaves.h"

void leaf_0016326c_two_bytes_outputs(R3LeafAllowed *self, u8 *out1, u8 *out2)
{
    if (out1 != 0)
        *out1 = (u8)r3_fn_001630dc(self);
    if (out2 != 0)
        *out2 = (u8)r3_fn_00163124(self);
}
