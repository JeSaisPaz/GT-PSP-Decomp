/* GT PSP EBOOT 0x003fb0cc - r8 pair call b 003fb0cc */
#include "r8_pair_call_b.h"

void r8_pair_call_b_003fb0cc(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_00488a90;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_003fafac(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
