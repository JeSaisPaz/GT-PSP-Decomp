/* GT PSP EBOOT 0x003effc4 - r8 pair call b 003effc4 */
#include "r8_pair_call_b.h"

u32 r8_pair_call_b_003effc4(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_0048843c;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    return r8_pcb_callee_003efea4(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
}
