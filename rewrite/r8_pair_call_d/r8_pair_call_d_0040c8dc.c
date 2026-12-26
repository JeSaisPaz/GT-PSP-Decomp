/* GT PSP EBOOT 0x0040c8dc - r8 pair call d 0040c8dc */
#include "r8_pair_call_d.h"

void r8_pair_call_d_0040c8dc(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra)
{
    R8PcdPair first = r8_pcd_static_00489c98;
    R8PcdPair second = *source;
    r8_pcd_callee_0040c7d4(owner, name, &first, &second,
                                      extra, second.first, second.second, first.second);
    return;
}
