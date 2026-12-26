/* GT PSP EBOOT 0x004269e8 - pair call A: copies the pair at 0x0048b640 and *source to the frame, calls 0x00426924 */
#include "r8_pair_call_a.h"

u32 r8_pair_call_a_004269e8(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_0048b640;
    R8PairCallPair second = *source;
    return r8_pca_callee_00426924(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
}
