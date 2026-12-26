/* GT PSP EBOOT 0x003ea500 - pair call A: copies the pair at 0x00487de8 and *source to the frame, calls 0x003ea3f8 */
#include "r8_pair_call_a.h"

void r8_pair_call_a_003ea500(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_00487de8;
    R8PairCallPair second = *source;
    r8_pca_callee_003ea3f8(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
    return;
}
