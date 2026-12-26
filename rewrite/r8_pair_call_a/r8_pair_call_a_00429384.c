/* GT PSP EBOOT 0x00429384 - pair call A: copies the pair at 0x0048b7bc and *source to the frame, calls 0x0042927c */
#include "r8_pair_call_a.h"

void r8_pair_call_a_00429384(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_0048b7bc;
    R8PairCallPair second = *source;
    r8_pca_callee_0042927c(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
    return;
}
