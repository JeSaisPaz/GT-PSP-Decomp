/* GT PSP EBOOT 0x0042d41c - build a 0x20-byte constant holder and assign it to `self`; return self. */
#include "c2_chains.h"

C2Holder *c2_chain_call_return_self_0042d41c(C2Holder *self, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
    c2_holder_assign_default_0029ecd0(self, value2, value3, value4);
    return self;
}
