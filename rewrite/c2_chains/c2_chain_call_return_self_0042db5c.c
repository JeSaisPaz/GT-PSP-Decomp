/* GT PSP EBOOT 0x0042db5c - read a big-endian 16-bit word from the facade's target into *out; return self. */
#include "c2_chains.h"

C2Facade *c2_chain_call_return_self_0042db5c(C2Facade *self, u16 *out)
{
    c2_facade_read_u16be_002a53a8(self, out);
    return self;
}
