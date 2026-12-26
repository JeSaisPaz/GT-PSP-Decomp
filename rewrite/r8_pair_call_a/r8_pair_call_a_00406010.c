/* GT PSP EBOOT 0x00406010 - pair call A: copies the pair at 0x004896c0 and *source to the frame, calls 0x00405f08 */
#include "r8_pair_call_a.h"

void r8_pair_call_a_00406010(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_004896c0;
    R8PairCallPair second = *source;
    r8_pca_callee_00405f08(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
    return;
}
