/* GT PSP EBOOT 0x003ff33c - r8 pair call d 003ff33c */
#include "r8_pair_call_d.h"

void r8_pair_call_d_003ff33c(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra)
{
    R8PcdPair first = r8_pcd_static_00488dd0;
    R8PcdPair second = *source;
    r8_pcd_callee_003ff234(owner, name, &first, &second,
                                      extra, second.first, second.second, first.second);
    return;
}
