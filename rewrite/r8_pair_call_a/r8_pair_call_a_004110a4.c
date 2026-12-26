/* GT PSP EBOOT 0x004110a4 - pair call A: copies the pair at 0x0048a170 and *source to the frame, calls 0x00410f9c */
#include "r8_pair_call_a.h"

void r8_pair_call_a_004110a4(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_0048a170;
    R8PairCallPair second = *source;
    r8_pca_callee_00410f9c(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
    return;
}
