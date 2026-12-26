/* GT PSP EBOOT 0x0019e74c - jump thunk to 0x00209868 */
#include "c1_core.h"

extern u32 ext_00209868(void *, void *);

u32 core_thunks_0019e74c(void *object1, void *object2)
{
    return ext_00209868(object1, object2);
}
