/* GT PSP EBOOT 0x0042da58 - read a big-endian 32-bit word from the facade's target into *out; return self. */
#include "c2_chains.h"

C2Facade *c2_chain_call_return_self_0042da58(C2Facade *self, u32 *out)
{
    c2_facade_read_u32be_002a5288(self, out);
    return self;
}
