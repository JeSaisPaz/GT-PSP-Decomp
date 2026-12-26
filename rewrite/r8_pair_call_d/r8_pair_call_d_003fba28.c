/* GT PSP EBOOT 0x003fba28 - r8 pair call d 003fba28 */
#include "r8_pair_call_d.h"

void r8_pair_call_d_003fba28(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra)
{
    R8PcdPair first = r8_pcd_static_00488aa0;
    R8PcdPair second = *source;
    r8_pcd_callee_003fb920(owner, name, &first, &second,
                                      extra, second.first, second.second, first.second);
    return;
}
