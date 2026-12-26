/* GT PSP EBOOT 0x00436d68 - pair call A: copies the pair at 0x0048c408 and *source to the frame, calls 0x00436c60 */
#include "r8_pair_call_a.h"

void r8_pair_call_a_00436d68(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_0048c408;
    R8PairCallPair second = *source;
    r8_pca_callee_00436c60(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
    return;
}
