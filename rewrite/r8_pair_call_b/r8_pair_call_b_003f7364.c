/* GT PSP EBOOT 0x003f7364 - r8 pair call b 003f7364 */
#include "r8_pair_call_b.h"

void r8_pair_call_b_003f7364(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_004887a8;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_003f7244(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
