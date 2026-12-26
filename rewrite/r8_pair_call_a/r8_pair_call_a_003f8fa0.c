/* GT PSP EBOOT 0x003f8fa0 - pair call A: copies the pair at 0x004887f0 and *source to the frame, calls 0x003f8e98 */
#include "r8_pair_call_a.h"

void r8_pair_call_a_003f8fa0(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_004887f0;
    R8PairCallPair second = *source;
    r8_pca_callee_003f8e98(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
    return;
}
