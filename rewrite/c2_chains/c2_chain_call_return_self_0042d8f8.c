/* GT PSP EBOOT 0x0042d8f8 - write the 64-bit value big-endian through the facade's target object; return self. */
#include "c2_chains.h"

C2Facade *c2_chain_call_return_self_0042d8f8(C2Facade *self, u64 value)
{
    c2_facade_write_u64_002a5100(self, 0, (u32) value, (u32) (value >> 32));
    return self;
}
