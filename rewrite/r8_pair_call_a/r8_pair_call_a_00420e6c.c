/* GT PSP EBOOT 0x00420e6c - pair call A: copies the pair at 0x0048aebc and *source to the frame, calls 0x00420da8 */
#include "r8_pair_call_a.h"

u32 r8_pair_call_a_00420e6c(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_0048aebc;
    R8PairCallPair second = *source;
    return r8_pca_callee_00420da8(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
}
