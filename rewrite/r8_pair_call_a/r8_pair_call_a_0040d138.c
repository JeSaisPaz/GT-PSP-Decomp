/* GT PSP EBOOT 0x0040d138 - pair call A: copies the pair at 0x00489d74 and *source to the frame, calls 0x0040d030 */
#include "r8_pair_call_a.h"

void r8_pair_call_a_0040d138(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_00489d74;
    R8PairCallPair second = *source;
    r8_pca_callee_0040d030(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
    return;
}
