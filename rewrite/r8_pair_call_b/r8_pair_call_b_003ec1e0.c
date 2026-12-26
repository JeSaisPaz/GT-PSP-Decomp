/* GT PSP EBOOT 0x003ec1e0 - r8 pair call b 003ec1e0 */
#include "r8_pair_call_b.h"

void r8_pair_call_b_003ec1e0(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_00488120;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    r8_pcb_callee_003ec0c0(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
    return;
}
