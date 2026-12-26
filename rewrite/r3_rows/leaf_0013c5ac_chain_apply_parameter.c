/* GT PSP EBOOT 0x0013C5AC - apply a parameter through the shift-light, event and record stages. */
#include "r3_rows.h"

void leaf_0013c5ac_chain_apply_parameter(R3CarHolder *self, const void *arg, u32 third)
{
    r3_fn_0013c52c(self, arg);
    r3_fn_0013c328(self, arg, third);
    r3_fn_0013c290(self, arg);
    r3_fn_0013c218(self, arg, 1u);
}
