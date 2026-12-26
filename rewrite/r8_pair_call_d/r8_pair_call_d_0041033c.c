/* GT PSP EBOOT 0x0041033c - r8 pair call d 0041033c */
#include "r8_pair_call_d.h"

void r8_pair_call_d_0041033c(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra)
{
    R8PcdPair first = r8_pcd_static_00489f5c;
    R8PcdPair second = *source;
    r8_pcd_callee_00410234(owner, name, &first, &second,
                                      extra, second.first, second.second, first.second);
    return;
}
