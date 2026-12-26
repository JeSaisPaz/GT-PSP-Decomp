/* GT PSP EBOOT 0x001bd5f4 - jump thunk to 0x00257ab8 */
#include "c1_core.h"

extern u32 ext_00257ab8(void *, void *);

u32 core_thunks_001bd5f4(void *object1, void *object2)
{
    return ext_00257ab8(object1, object2);
}
