/* GT PSP EBOOT 0x0042b7ac - pair call A: copies the pair at 0x0048ba34 and *source to the frame, calls 0x0042b6a4 */
#include "r8_pair_call_a.h"

void r8_pair_call_a_0042b7ac(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_0048ba34;
    R8PairCallPair second = *source;
    r8_pca_callee_0042b6a4(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
    return;
}
