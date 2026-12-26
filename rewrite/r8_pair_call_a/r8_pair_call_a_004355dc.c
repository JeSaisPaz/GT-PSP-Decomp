/* GT PSP EBOOT 0x004355dc - pair call A: copies the pair at 0x0048c34c and *source to the frame, calls 0x004354d4 */
#include "r8_pair_call_a.h"

void r8_pair_call_a_004355dc(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_0048c34c;
    R8PairCallPair second = *source;
    r8_pca_callee_004354d4(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
    return;
}
