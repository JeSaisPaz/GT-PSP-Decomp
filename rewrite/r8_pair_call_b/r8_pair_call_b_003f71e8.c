/* GT PSP EBOOT 0x003f71e8 - r8 pair call b 003f71e8 */
#include "r8_pair_call_b.h"

void r8_pair_call_b_003f71e8(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_004887a0;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_003f70c8(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
