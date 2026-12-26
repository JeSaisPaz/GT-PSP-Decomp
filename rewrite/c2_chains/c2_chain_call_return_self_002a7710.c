/* GT PSP EBOOT 0x002a7710 - append the held byte string `source` to `self`; return self. */
#include "c2_chains.h"

C2Holder *c2_chain_call_return_self_002a7710(C2Holder *self, const C2Holder *source)
{
    c2_holder_append_00385054(self, source);
    return self;
}
