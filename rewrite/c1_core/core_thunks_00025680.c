/* GT PSP EBOOT 0x00025680 - jump thunk to 0x00226218 */
#include "c1_core.h"

extern u32 ext_00226218(void *, void *);

u32 core_thunks_00025680(void *object1, void *object2)
{
    return ext_00226218(object1, object2);
}
