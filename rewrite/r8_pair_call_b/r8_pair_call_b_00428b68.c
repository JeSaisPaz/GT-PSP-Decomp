/* GT PSP EBOOT 0x00428b68 - r8 pair call b 00428b68 */
#include "r8_pair_call_b.h"

void r8_pair_call_b_00428b68(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_0048b7ac;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_00428a48(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
