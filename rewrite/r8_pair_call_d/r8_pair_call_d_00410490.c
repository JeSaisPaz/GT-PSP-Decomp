/* GT PSP EBOOT 0x00410490 - r8 pair call d 00410490 */
#include "r8_pair_call_d.h"

void r8_pair_call_d_00410490(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra)
{
    R8PcdPair first = r8_pcd_static_00489f64;
    R8PcdPair second = *source;
    r8_pcd_callee_00410388(owner, name, &first, &second,
                                      extra, second.first, second.second, first.second);
    return;
}
