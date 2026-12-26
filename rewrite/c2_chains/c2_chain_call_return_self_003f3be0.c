/* GT PSP EBOOT 0x003f3be0 - take a reference to the held value of `source` into `out`; return out. */
#include "c2_chains.h"

C2Holder *c2_chain_call_return_self_003f3be0(C2Holder *out, const C2Holder *source)
{
    c2_holder_copy_00272abc(out, source);
    return out;
}
