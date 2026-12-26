/* GT PSP EBOOT 0x0042041c - pair call A: copies the pair at 0x0048ad8c and *source to the frame, calls 0x00420358 */
#include "r8_pair_call_a.h"

void r8_pair_call_a_0042041c(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_0048ad8c;
    R8PairCallPair second = *source;
    r8_pca_callee_00420358(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
    return;
}
