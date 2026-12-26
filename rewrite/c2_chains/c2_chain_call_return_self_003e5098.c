/* GT PSP EBOOT 0x003e5098 - read the two floats of `source` into `out`; return out. */
#include "c2_chains.h"

C2FloatPair *c2_chain_call_return_self_003e5098(C2FloatPair *out, const C2Holder *source)
{
    c2_float_pair_from_001721dc(out, source);
    return out;
}
