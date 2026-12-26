/* GT PSP EBOOT 0x00434f6c - pair call A: copies the pair at 0x0048c32c and *source to the frame, calls 0x00434e64 */
#include "r8_pair_call_a.h"

void r8_pair_call_a_00434f6c(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_0048c32c;
    R8PairCallPair second = *source;
    r8_pca_callee_00434e64(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
    return;
}
