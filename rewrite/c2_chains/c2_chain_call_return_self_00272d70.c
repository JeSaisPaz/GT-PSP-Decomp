/* GT PSP EBOOT 0x00272d70 - initialize the managed holder with the static class reference; return it. */
#include "c2_chains.h"

C2Holder *c2_chain_call_return_self_00272d70(C2Holder *self)
{
    c2_holder_init_00272aa0(self);
    return self;
}
