/* GT PSP EBOOT 0x00402d5c - r8 pair call b 00402d5c */
#include "r8_pair_call_b.h"

void r8_pair_call_b_00402d5c(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_0048938c;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_00402c3c(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
