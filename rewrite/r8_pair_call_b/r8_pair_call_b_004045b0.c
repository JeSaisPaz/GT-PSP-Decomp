/* GT PSP EBOOT 0x004045b0 - r8 pair call b 004045b0 */
#include "r8_pair_call_b.h"

void r8_pair_call_b_004045b0(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_00489538;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_00404490(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
