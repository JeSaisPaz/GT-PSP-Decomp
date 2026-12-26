/* GT PSP EBOOT 0x00404434 - r8 pair call b 00404434 */
#include "r8_pair_call_b.h"

void r8_pair_call_b_00404434(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_00489530;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_00404314(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
