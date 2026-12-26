/* GT PSP EBOOT 0x0040091c - pair call A: copies the pair at 0x004891d8 and *source to the frame, calls 0x00400814 */
#include "r8_pair_call_a.h"

void r8_pair_call_a_0040091c(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_004891d8;
    R8PairCallPair second = *source;
    r8_pca_callee_00400814(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
    return;
}
