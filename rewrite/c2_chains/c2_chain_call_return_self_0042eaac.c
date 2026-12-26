/* GT PSP EBOOT 0x0042eaac - read the current name string from the facade's target into `out`; return self. */
#include "c2_chains.h"

C2Facade *c2_chain_call_return_self_0042eaac(C2Facade *self, C2Holder *out)
{
    c2_facade_read_string_002a59dc(self, out);
    return self;
}
