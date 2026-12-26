/* GT PSP EBOOT 0x00044db8 - core_holder_new_00044db8. */
#include "r1_core.h"

void core_holder_new_00044db8(GtObjectPrefix *out, u32 argument)
{
    u8 *object = core_alloc_00257c20(0x1cu, 4u);
    core_ctor_00044d00(object, argument);
    core_insert_00272ab4(out, &object);
}
