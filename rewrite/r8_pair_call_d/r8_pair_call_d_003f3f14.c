/* GT PSP EBOOT 0x003f3f14 - r8 pair call d 003f3f14 */
#include "r8_pair_call_d.h"

void r8_pair_call_d_003f3f14(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra)
{
    R8PcdPair first = r8_pcd_static_004886cc;
    R8PcdPair second = *source;
    r8_pcd_callee_003f3e0c(owner, name, &first, &second,
                                      extra, second.first, second.second, first.second);
    return;
}
