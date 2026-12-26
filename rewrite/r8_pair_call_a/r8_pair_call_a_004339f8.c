/* GT PSP EBOOT 0x004339f8 - pair call A: copies the pair at 0x0048c164 and *source to the frame, calls 0x00433934 */
#include "r8_pair_call_a.h"

u32 r8_pair_call_a_004339f8(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_0048c164;
    R8PairCallPair second = *source;
    return r8_pca_callee_00433934(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
}
