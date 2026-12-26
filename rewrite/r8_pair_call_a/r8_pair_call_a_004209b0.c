/* GT PSP EBOOT 0x004209b0 - pair call A: copies the pair at 0x0048ae00 and *source to the frame, calls 0x004208ec */
#include "r8_pair_call_a.h"

u32 r8_pair_call_a_004209b0(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_0048ae00;
    R8PairCallPair second = *source;
    return r8_pca_callee_004208ec(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
}
