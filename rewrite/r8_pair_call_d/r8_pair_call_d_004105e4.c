/* GT PSP EBOOT 0x004105e4 - r8 pair call d 004105e4 */
#include "r8_pair_call_d.h"

void r8_pair_call_d_004105e4(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra)
{
    R8PcdPair first = r8_pcd_static_00489f6c;
    R8PcdPair second = *source;
    r8_pcd_callee_004104dc(owner, name, &first, &second,
                                      extra, second.first, second.second, first.second);
    return;
}
