/* GT PSP EBOOT 0x004077dc - r8 pair call b 004077dc */
#include "r8_pair_call_b.h"

void r8_pair_call_b_004077dc(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_004899ec;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_004076bc(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
