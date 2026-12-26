/* GT PSP EBOOT 0x0042dbe0 - read one byte from the facade's target into *out; return self. */
#include "c2_chains.h"

C2Facade *c2_chain_call_return_self_0042dbe0(C2Facade *self, u8 *out)
{
    c2_facade_read_u8_002a5438(self, out);
    return self;
}
