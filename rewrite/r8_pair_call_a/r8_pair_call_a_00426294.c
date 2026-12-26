/* GT PSP EBOOT 0x00426294 - pair call A: copies the pair at 0x0048b38c and *source to the frame, calls 0x004261d0 */
#include "r8_pair_call_a.h"

u32 r8_pair_call_a_00426294(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_0048b38c;
    R8PairCallPair second = *source;
    return r8_pca_callee_004261d0(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
}
