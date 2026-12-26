/* GT PSP EBOOT 0x00426004 - r8 pair call b 00426004 */
#include "r8_pair_call_b.h"

u32 r8_pair_call_b_00426004(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_0048b344;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    return r8_pcb_callee_00425ee4(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
}
