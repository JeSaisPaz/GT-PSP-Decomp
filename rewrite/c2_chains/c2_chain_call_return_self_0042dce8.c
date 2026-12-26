/* GT PSP EBOOT 0x0042dce8 - read one boolean byte from the facade's target into *out; return self. */
#include "c2_chains.h"

C2Facade *c2_chain_call_return_self_0042dce8(C2Facade *self, u8 *out)
{
    c2_facade_read_bool_002a5558(self, out);
    return self;
}
