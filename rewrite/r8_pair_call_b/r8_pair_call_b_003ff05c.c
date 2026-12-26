/* GT PSP EBOOT 0x003ff05c - r8 pair call b 003ff05c */
#include "r8_pair_call_b.h"

void r8_pair_call_b_003ff05c(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_00488dc0;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_003fef3c(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
