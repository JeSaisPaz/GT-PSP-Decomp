/* GT PSP EBOOT 0x001632c8 - optional byte outputs from getters 0x00162434 and 0x00162370. */
#include "r3_leaves.h"

void leaf_001632c8_two_bytes_outputs_b(R3LeafAllowed *self, u8 *out1, u8 *out2)
{
    if (out1 != 0)
        *out1 = (u8)r3_fn_00162434(self);
    if (out2 != 0)
        *out2 = (u8)r3_fn_00162370(self);
}
