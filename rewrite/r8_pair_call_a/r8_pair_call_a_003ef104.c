/* GT PSP EBOOT 0x003ef104 - pair call A: copies the pair at 0x00488268 and *source to the frame, calls 0x003eeffc */
#include "r8_pair_call_a.h"

void r8_pair_call_a_003ef104(R8PairCallOwner *owner, const char *name, const R8PairCallPair *source,
                           u32, u32, u32, u32, u32 callee_arg)
{
    R8PairCallPair first = r8_pca_static_00488268;
    R8PairCallPair second = *source;
    r8_pca_callee_003eeffc(owner, name, &first, &second,
                                     second.first, second.second, first.second, callee_arg);
    return;
}
