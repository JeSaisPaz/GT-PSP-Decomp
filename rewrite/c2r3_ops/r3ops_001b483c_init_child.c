/* GT PSP EBOOT 0x001b483c - initialise child object fields and link it into its owner. */
#include "c2r3_ops.h"
void r3ops_001b483c_init_child(R3CtorObj *obj, void *owner)
{
    GT_STORE_P(obj->vtable , r3_vtable_004caf10);
    GT_STORE_P(obj->owner , owner);
    obj->cleared_words[0] = 0u;
    obj->cleared_words[1] = 0u;
    obj->cleared_words[2] = 0u;
    obj->cleared_words[3] = 0u;
    obj->cleared_words[4] = 0u;
    fn_001b66b0(owner, obj, owner);
    return;
}
