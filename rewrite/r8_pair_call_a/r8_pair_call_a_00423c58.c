/* GT PSP EBOOT 0x00423c58 - pair call A: copies the pair at 0x0048b0ac and *source to the frame, calls 0x00423b50 */
#include "r8_pair_call_a.h"

void r8_pair_call_a_00423c58(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_0048b0ac;
    R8PairCallPair second = *source;
    r8_pca_callee_00423b50(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
    return;
}
