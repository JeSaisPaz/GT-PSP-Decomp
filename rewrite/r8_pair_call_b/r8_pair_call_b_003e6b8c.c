/* GT PSP EBOOT 0x003e6b8c - r8 pair call b 003e6b8c */
#include "r8_pair_call_b.h"

void r8_pair_call_b_003e6b8c(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_004878bc;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_003e6a6c(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
