/* GT PSP EBOOT 0x003e67c0 - r8 pair call d 003e67c0 */
#include "r8_pair_call_d.h"

void r8_pair_call_d_003e67c0(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra)
{
    R8PcdPair first = r8_pcd_static_004878ac;
    R8PcdPair second = *source;
    r8_pcd_callee_003e66b8(owner, name, &first, &second,
                                      extra, second.first, second.second, first.second);
    return;
}
