/* GT PSP EBOOT 0x0040e794 - r8 pair call b 0040e794 */
#include "r8_pair_call_b.h"

void r8_pair_call_b_0040e794(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_00489e80;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_0040e674(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
