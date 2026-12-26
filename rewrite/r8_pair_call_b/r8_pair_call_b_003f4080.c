/* GT PSP EBOOT 0x003f4080 - r8 pair call b 003f4080 */
#include "r8_pair_call_b.h"

void r8_pair_call_b_003f4080(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_004886d4;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_003f3f60(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
