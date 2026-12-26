/* GT PSP EBOOT 0x003f3c08 - convert the held object `source` into `self`; return self. */
#include "c2_chains.h"

C2Holder *c2_chain_call_return_self_003f3c08(C2Holder *self, const C2Holder *source)
{
    c2_holder_convert_0020bd80(self, source);
    return self;
}
