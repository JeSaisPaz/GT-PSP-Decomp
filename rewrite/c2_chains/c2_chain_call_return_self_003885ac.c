/* GT PSP EBOOT 0x003885ac - build a 0x18-byte holder from float `value` and assign it to `self`; return self. */
#include "c2_chains.h"

C2Holder *c2_chain_call_return_self_003885ac(C2Holder *self, float value)
{
    c2_holder_assign_float_0029ec90(self, value);
    return self;
}
