/* GT PSP EBOOT 0x003ebe08 - read the four floats of `source` into `out` and mark its mask; return out. */
#include "c2_chains.h"

C2ColorState *c2_chain_call_return_self_003ebe08(C2ColorState *out, const C2Holder *source)
{
    c2_color_state_from_001ffed8(out, source);
    return out;
}
