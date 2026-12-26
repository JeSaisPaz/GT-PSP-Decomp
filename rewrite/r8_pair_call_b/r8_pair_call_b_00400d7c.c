/* GT PSP EBOOT 0x00400d7c - r8 pair call b 00400d7c */
#include "r8_pair_call_b.h"

void r8_pair_call_b_00400d7c(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_004891f0;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_00400c5c(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
