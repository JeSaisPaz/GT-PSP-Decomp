/* GT PSP EBOOT 0x003f04d0 - r8 pair call b 003f04d0 */
#include "r8_pair_call_b.h"

void r8_pair_call_b_003f04d0(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_004884cc;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_003f03b0(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
