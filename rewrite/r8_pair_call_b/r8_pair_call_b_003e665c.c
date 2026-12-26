/* GT PSP EBOOT 0x003e665c - r8 pair call b 003e665c */
#include "r8_pair_call_b.h"

void r8_pair_call_b_003e665c(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_004878a4;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_003e653c(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
