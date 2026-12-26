/* GT PSP EBOOT 0x003fc028 - r8 pair call b 003fc028 */
#include "r8_pair_call_b.h"

u32 r8_pair_call_b_003fc028(R8PcbOwner *owner, const char *name, const R8PcbPair *source, const R8PcbPair *extra)
{
    R8PcbPair first = r8_pcb_static_00488b7c;
    R8PcbPair second = *source;
    R8PcbPair third = *extra;
    return r8_pcb_callee_003fbf08(owner, name, &first, &second, &third,
                                      second.first, second.second, first.first);
}
