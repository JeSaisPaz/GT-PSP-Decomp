/* GT PSP EBOOT 0x00405c00 - r8 pair call b 00405c00 */
#include "r8_pair_call_b.h"

void r8_pair_call_b_00405c00(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_004896a8;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_00405ae0(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
