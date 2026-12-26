/* GT PSP EBOOT 0x0004b674 - allocate a 0x1c-byte object, construct it and insert it into the owner. */
#include "r1_core.h"

void wrap_sysmemuserforus_caller_b674(GtObjectPrefix *owner, u32 argument)
{
    u8 *object = core_alloc_00257c20(0x1cu, 4u);
    core_ctor_0004b5bc(object, argument);
    core_insert_00272ab4(owner, &object);
}
