/* GT PSP EBOOT 0x001b396c - return flag byte, or forward to regenerated object. */
#include "c2r3_leaf.h"
void r3leaf_001b396c_check_and_forward(R3H171FlagObj *obj, u32 value2)
{
    u32 flag = obj->enabled_158;
    if (flag != 0u)
        return;
    fn_001b3574(obj, value2);
    return;
}
