/* GT PSP EBOOT 0x003e5040 - build a 0x18-byte holder around word `value` and assign it to `self`; return self. */
#include "c2_chains.h"

C2Holder *c2_chain_call_return_self_003e5040(C2Holder *self, u32 value)
{
    c2_holder_assign_word_0029e0f4(self, value);
    return self;
}
