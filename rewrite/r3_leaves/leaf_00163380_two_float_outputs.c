/* GT PSP EBOOT 0x00163380 - optional float outputs from getters 0x001631FC and 0x00163234. */
#include "r3_leaves.h"

void leaf_00163380_two_float_outputs(R3LeafAllowed *self, float *out1, float *out2)
{
    if (out1 != 0)
        *out1 = r3_fn_001631fc(self);
    if (out2 != 0)
        *out2 = r3_fn_00163234(self);
}
