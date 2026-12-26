/* GT PSP EBOOT 0x0042dc64 - read one byte from the facade's target into *out; return self. */
#include "c2_chains.h"

C2Facade *c2_chain_call_return_self_0042dc64(C2Facade *self, u8 *out)
{
    c2_facade_read_u8_002a54c8(self, out);
    return self;
}
