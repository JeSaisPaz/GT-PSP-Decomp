/* GT PSP EBOOT 0x003f41fc - r8 pair call b 003f41fc */
#include "r8_pair_call_b.h"

void r8_pair_call_b_003f41fc(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_004886dc;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_003f40dc(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
