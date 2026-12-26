/* GT PSP EBOOT 0x003fa2e8 - pair call A: copies the pair at 0x004889a8 and *source to the frame, calls 0x003fa1e0 */
#include "r8_pair_call_a.h"

void r8_pair_call_a_003fa2e8(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_004889a8;
    R8PairCallPair second = *source;
    r8_pca_callee_003fa1e0(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
    return;
}
